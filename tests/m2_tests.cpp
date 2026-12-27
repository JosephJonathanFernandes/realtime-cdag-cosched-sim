#include <gtest/gtest.h>

#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

#include "sim/cpu_scheduler.hpp"
#include "sim/dag.hpp"
#include "sim/edf_scheduler.hpp"
#include "sim/simulation_engine.hpp"

namespace {

using sim::DAG;
using sim::FIFOScheduler;
using sim::GlobalEDFScheduler;
using sim::SimulationEngine;
using sim::SimulationResult;
using sim::TaskState;
using sim::TimeUs;

void VerifyAllCompletedAndPrecedence(const DAG& dag, const SimulationResult& res) {
    for (const auto& t : dag.tasks()) {
        const auto& rec = res.task_records.at({dag.job_id(), t.id});
        EXPECT_EQ(rec.state, TaskState::Completed);
        EXPECT_GE(rec.start_us, dag.release_time_us());
        EXPECT_EQ(rec.finish_us - rec.start_us, t.exec_time_us);
    }
    for (const auto& e : dag.edges()) {
        const auto& src = res.task_records.at({dag.job_id(), e.src});
        const auto& dst = res.task_records.at({dag.job_id(), e.dst});
        EXPECT_LE(src.finish_us, dst.start_us);
    }
}

// ============================================================================
// Deadline Validation Tests
// ============================================================================

TEST(DeadlineValidationTest, RejectsZeroAndNegativeRelativeDeadline) {
    DAG zero_dl(1, 0, 0);
    zero_dl.add_task(1, 10);
    EXPECT_FALSE(zero_dl.validate().ok);
    EXPECT_THROW(zero_dl.absolute_deadline_us(), std::invalid_argument);

    DAG neg_dl(2, 0, -50);
    neg_dl.add_task(1, 10);
    EXPECT_FALSE(neg_dl.validate().ok);
    EXPECT_THROW(neg_dl.absolute_deadline_us(), std::invalid_argument);

    GlobalEDFScheduler sched;
    SimulationEngine engine(1, sched);
    EXPECT_THROW(engine.add_dag(zero_dl), std::invalid_argument);
    EXPECT_THROW(engine.add_dag(neg_dl), std::invalid_argument);
}

TEST(DeadlineValidationTest, RejectsAbsoluteDeadlineOverflowAndAllowsExactMax) {
    constexpr TimeUs kMax = std::numeric_limits<TimeUs>::max();

    DAG overflow_dag(1, kMax - 10, 11);
    overflow_dag.add_task(1, 5);
    EXPECT_FALSE(overflow_dag.validate().ok);
    EXPECT_THROW(overflow_dag.absolute_deadline_us(), std::overflow_error);

    GlobalEDFScheduler sched;
    SimulationEngine bad_engine(1, sched);
    EXPECT_THROW(bad_engine.add_dag(overflow_dag), std::invalid_argument);

    DAG max_dag(2, kMax - 10, 10);
    max_dag.add_task(1, 5);
    EXPECT_TRUE(max_dag.validate().ok);
    EXPECT_EQ(max_dag.absolute_deadline_us(), kMax);

    SimulationEngine ok_engine(1, sched);
    ok_engine.add_dag(max_dag);
    const SimulationResult res = ok_engine.run();
    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_FALSE(res.job_records.at(2).missed_deadline);
    EXPECT_EQ(res.job_records.at(2).tardiness_us, 0);
}

// ============================================================================
// Deadline Boundary & Continue-On-Miss Accounting Tests
// ============================================================================

TEST(DeadlineAccountingTest, CompletingBeforeDeadlineIsOnTime) {
    // R = 10, D = 100 -> d = 110; task completes at 60 (50 us early)
    DAG dag(1, 10, 100);
    dag.add_task(1, 50);

    GlobalEDFScheduler sched;
    SimulationEngine engine(1, sched);
    engine.add_dag(dag);
    const SimulationResult res = engine.run();

    const auto& j = res.job_records.at(1);
    EXPECT_TRUE(j.completed);
    EXPECT_EQ(j.completion_time_us, 60);
    EXPECT_EQ(j.absolute_deadline_us, 110);
    EXPECT_FALSE(j.missed_deadline);
    EXPECT_EQ(j.tardiness_us, 0);

    EXPECT_EQ(res.metrics.total_jobs, 1u);
    EXPECT_EQ(res.metrics.completed_jobs, 1u);
    EXPECT_EQ(res.metrics.deadline_misses, 0u);
    EXPECT_DOUBLE_EQ(res.metrics.deadline_miss_ratio, 0.0);
    EXPECT_DOUBLE_EQ(res.metrics.mean_tardiness_us, 0.0);
    EXPECT_EQ(res.metrics.max_observed_tardiness_us, 0);
}

TEST(DeadlineAccountingTest, CompletingExactlyAtDeadlineIsOnTime) {
    // R = 10, D = 50 -> d = 60; F_1 = 60 == d_1 -> on time, tardiness = 0
    DAG dag(1, 10, 50);
    dag.add_task(1, 30);
    dag.add_task(2, 20);
    dag.add_edge(1, 2);

    GlobalEDFScheduler sched;
    SimulationEngine engine(1, sched);
    engine.add_dag(dag);
    const SimulationResult res = engine.run();

    const auto& j = res.job_records.at(1);
    EXPECT_TRUE(j.completed);
    EXPECT_EQ(j.completion_time_us, 60);
    EXPECT_EQ(j.absolute_deadline_us, 60);
    EXPECT_FALSE(j.missed_deadline);
    EXPECT_EQ(j.tardiness_us, 0);
    EXPECT_EQ(res.metrics.deadline_misses, 0u);
    EXPECT_DOUBLE_EQ(res.metrics.deadline_miss_ratio, 0.0);
}

TEST(DeadlineAccountingTest, CompletingOneMicrosecondLateIsMiss) {
    // R = 10, D = 49 -> d = 59; F_1 = 60 -> miss, tardiness = 1 us
    DAG dag(1, 10, 49);
    dag.add_task(1, 30);
    dag.add_task(2, 20);
    dag.add_edge(1, 2);

    GlobalEDFScheduler sched;
    SimulationEngine engine(1, sched);
    engine.add_dag(dag);
    const SimulationResult res = engine.run();

    const auto& j = res.job_records.at(1);
    EXPECT_TRUE(j.completed);
    EXPECT_EQ(j.completion_time_us, 60);
    EXPECT_EQ(j.absolute_deadline_us, 59);
    EXPECT_TRUE(j.missed_deadline);
    EXPECT_EQ(j.tardiness_us, 1);

    EXPECT_EQ(res.metrics.deadline_misses, 1u);
    EXPECT_DOUBLE_EQ(res.metrics.deadline_miss_ratio, 1.0);
    EXPECT_DOUBLE_EQ(res.metrics.mean_tardiness_us, 1.0);
    EXPECT_EQ(res.metrics.max_observed_tardiness_us, 1);
}

TEST(DeadlineAccountingTest, MissedJobContinuesToCompletion) {
    // Chain: T1(40) -> T2(30) -> T3(20), R = 0, D = 25 (d = 25).
    // Even T1 alone finishes after d = 25, yet all 3 tasks must execute to completion.
    DAG dag(1, 0, 25);
    dag.add_task(1, 40);
    dag.add_task(2, 30);
    dag.add_task(3, 20);
    dag.add_edge(1, 2);
    dag.add_edge(2, 3);

    GlobalEDFScheduler sched;
    SimulationEngine engine(1, sched);
    engine.add_dag(dag);
    const SimulationResult res = engine.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);
    VerifyAllCompletedAndPrecedence(dag, res);

    const auto& j = res.job_records.at(1);
    EXPECT_TRUE(j.completed);
    EXPECT_EQ(j.completion_time_us, 90);
    EXPECT_TRUE(j.missed_deadline);
    EXPECT_EQ(j.tardiness_us, 65);
}

// ============================================================================
// Global EDF Policy & Deterministic Tie-Breaking Tests
// ============================================================================

TEST(GlobalEDFTest, PrioritizesEarlierAbsoluteDeadlineOverFIFO) {
    // Both jobs release at t = 0 on 1 core:
    //   Job 1: exec = 50, D = 200 (d = 200)
    //   Job 2: exec = 40, D = 60  (d = 60)
    // FIFO dispatches Job 1 first -> Job 2 finishes at 90 (misses d=60, tardiness=30).
    // Global EDF dispatches Job 2 first -> Job 2 finishes at 40, Job 1 at 90 (0 misses!).
    DAG j1(1, 0, 200);
    j1.add_task(1, 50);

    DAG j2(2, 0, 60);
    j2.add_task(1, 40);

    FIFOScheduler fifo;
    SimulationEngine fifo_engine(1, fifo);
    fifo_engine.add_dag(j1);
    fifo_engine.add_dag(j2);
    const SimulationResult fifo_res = fifo_engine.run();

    EXPECT_EQ(fifo_res.task_records.at({1, 1}).start_us, 0);
    EXPECT_EQ(fifo_res.task_records.at({2, 1}).start_us, 50);
    EXPECT_EQ(fifo_res.metrics.deadline_misses, 1u);
    EXPECT_EQ(fifo_res.job_records.at(2).tardiness_us, 30);

    GlobalEDFScheduler edf;
    SimulationEngine edf_engine(1, edf);
    edf_engine.add_dag(j1);
    edf_engine.add_dag(j2);
    const SimulationResult edf_res = edf_engine.run();

    EXPECT_EQ(edf_res.task_records.at({2, 1}).start_us, 0);
    EXPECT_EQ(edf_res.task_records.at({2, 1}).finish_us, 40);
    EXPECT_EQ(edf_res.task_records.at({1, 1}).start_us, 40);
    EXPECT_EQ(edf_res.task_records.at({1, 1}).finish_us, 90);
    EXPECT_EQ(edf_res.metrics.deadline_misses, 0u);
    EXPECT_DOUBLE_EQ(edf_res.metrics.deadline_miss_ratio, 0.0);
    EXPECT_DOUBLE_EQ(edf_res.metrics.mean_tardiness_us, 0.0);
    EXPECT_EQ(edf_res.metrics.max_observed_tardiness_us, 0);
}

TEST(GlobalEDFTest, EqualDeadlineDeterministicTieBreaking) {
    // Direct unit check on GlobalEDFScheduler tie-breaking order:
    //   1. absolute deadline  2. ready_time_us  3. job_id  4. task_id  5. enqueue_seq
    GlobalEDFScheduler sched;
    sched.on_task_ready(sim::ReadyTaskRef{2, 1, 100, 10, 0});  // later ready time
    sched.on_task_ready(sim::ReadyTaskRef{3, 1, 100, 5, 1});   // higher job_id
    sched.on_task_ready(sim::ReadyTaskRef{1, 5, 100, 5, 2});   // higher task_id
    sched.on_task_ready(sim::ReadyTaskRef{1, 2, 100, 5, 4});   // same as next, higher seq
    sched.on_task_ready(sim::ReadyTaskRef{1, 2, 100, 5, 3});   // should be picked first

    const auto p1 = sched.select_next_task(10);
    const auto p2 = sched.select_next_task(10);
    const auto p3 = sched.select_next_task(10);
    const auto p4 = sched.select_next_task(10);
    const auto p5 = sched.select_next_task(10);

    ASSERT_TRUE(p1 && p2 && p3 && p4 && p5);
    EXPECT_EQ(p1->job_id, 1u);
    EXPECT_EQ(p1->task_id, 2u);
    EXPECT_EQ(p1->enqueue_seq, 3u);

    EXPECT_EQ(p2->job_id, 1u);
    EXPECT_EQ(p2->task_id, 2u);
    EXPECT_EQ(p2->enqueue_seq, 4u);

    EXPECT_EQ(p3->job_id, 1u);
    EXPECT_EQ(p3->task_id, 5u);

    EXPECT_EQ(p4->job_id, 3u);
    EXPECT_EQ(p4->task_id, 1u);

    EXPECT_EQ(p5->job_id, 2u);
    EXPECT_EQ(p5->task_id, 1u);
    EXPECT_FALSE(sched.has_ready_tasks());
}

TEST(GlobalEDFTest, MultipleDAGsIndependentDeadlineAccountingAndMetrics) {
    // 1 core, 3 competing jobs released at t = 0:
    //   Job 2: T1(30) -> T2(20), d = 50   (EDF 1st -> runs [0, 30], [30, 50] -> F=50, T=0 on-time)
    //   Job 3: T1(40),           d = 80   (EDF 2nd -> runs [50, 90] -> F=90, T=10 miss)
    //   Job 1: T1(20) -> T2(10), d = 100  (EDF 3rd -> runs [90, 110], [110, 120] -> F=120, T=20 miss)
    // Total jobs = 3, misses = 2, DMR = 2/3, mean tardiness = 30/3 = 10, max observed = 20.
    DAG j1(1, 0, 100);
    j1.add_task(1, 20);
    j1.add_task(2, 10);
    j1.add_edge(1, 2);

    DAG j2(2, 0, 50);
    j2.add_task(1, 30);
    j2.add_task(2, 20);
    j2.add_edge(1, 2);

    DAG j3(3, 0, 80);
    j3.add_task(1, 40);

    GlobalEDFScheduler sched;
    SimulationEngine engine(1, sched);
    engine.add_dag(j1);
    engine.add_dag(j2);
    engine.add_dag(j3);
    const SimulationResult res = engine.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);
    VerifyAllCompletedAndPrecedence(j1, res);
    VerifyAllCompletedAndPrecedence(j2, res);
    VerifyAllCompletedAndPrecedence(j3, res);

    EXPECT_EQ(res.job_records.at(2).completion_time_us, 50);
    EXPECT_FALSE(res.job_records.at(2).missed_deadline);
    EXPECT_EQ(res.job_records.at(2).tardiness_us, 0);

    EXPECT_EQ(res.job_records.at(3).completion_time_us, 90);
    EXPECT_TRUE(res.job_records.at(3).missed_deadline);
    EXPECT_EQ(res.job_records.at(3).tardiness_us, 10);

    EXPECT_EQ(res.job_records.at(1).completion_time_us, 120);
    EXPECT_TRUE(res.job_records.at(1).missed_deadline);
    EXPECT_EQ(res.job_records.at(1).tardiness_us, 20);

    EXPECT_EQ(res.metrics.total_jobs, 3u);
    EXPECT_EQ(res.metrics.completed_jobs, 3u);
    EXPECT_EQ(res.metrics.deadline_misses, 2u);
    EXPECT_NEAR(res.metrics.deadline_miss_ratio, 2.0 / 3.0, 1e-12);
    EXPECT_DOUBLE_EQ(res.metrics.mean_tardiness_us, 10.0);
    EXPECT_EQ(res.metrics.max_observed_tardiness_us, 20);
}

TEST(GlobalEDFTest, DeterministicRepeatedRuns) {
    DAG j1(1, 0, 120);
    j1.add_task(1, 30);
    j1.add_task(2, 40);
    j1.add_task(3, 25);
    j1.add_edge(1, 2);
    j1.add_edge(1, 3);

    DAG j2(2, 10, 80);
    j2.add_task(1, 35);
    j2.add_task(2, 20);
    j2.add_edge(1, 2);

    GlobalEDFScheduler s1;
    SimulationEngine e1(2, s1);
    e1.add_dag(j1);
    e1.add_dag(j2);
    const SimulationResult r1 = e1.run();

    GlobalEDFScheduler s2;
    SimulationEngine e2(2, s2);
    e2.add_dag(j1);
    e2.add_dag(j2);
    const SimulationResult r2 = e2.run();

    EXPECT_EQ(r1.makespan_us, r2.makespan_us);
    EXPECT_EQ(r1.metrics.deadline_misses, r2.metrics.deadline_misses);
    EXPECT_EQ(r1.metrics.max_observed_tardiness_us, r2.metrics.max_observed_tardiness_us);
    ASSERT_EQ(r1.cpu_history.size(), r2.cpu_history.size());
    for (std::size_t i = 0; i < r1.cpu_history.size(); ++i) {
        EXPECT_EQ(r1.cpu_history[i].core_id, r2.cpu_history[i].core_id);
        EXPECT_EQ(r1.cpu_history[i].job_id, r2.cpu_history[i].job_id);
        EXPECT_EQ(r1.cpu_history[i].task_id, r2.cpu_history[i].task_id);
        EXPECT_EQ(r1.cpu_history[i].start_us, r2.cpu_history[i].start_us);
        EXPECT_EQ(r1.cpu_history[i].end_us, r2.cpu_history[i].end_us);
    }
}

}  // namespace
