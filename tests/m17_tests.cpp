#include <gtest/gtest.h>

#include "sim/co_schedulers.hpp"
#include "sim/cpu_scheduler.hpp"
#include "sim/dag.hpp"
#include "sim/network_scheduler.hpp"
#include "sim/simulation_engine.hpp"

namespace sim {
namespace {

TEST(M17Tests, ExactDeadlineCompletionNotAborted) {
    DAG d(1, 0, 50);
    d.add_task(1, 50);

    FIFOScheduler cpu;
    SimulationEngine eng(1, cpu);
    eng.set_deadline_policy(DeadlinePolicy::AbortOnMiss);
    eng.add_dag(d);

    const SimulationResult res = eng.run();
    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_EQ(res.metrics.aborted_jobs, 0u);
    EXPECT_EQ(res.metrics.deadline_misses, 0u);
    EXPECT_FALSE(res.job_records.at(1).aborted);
    EXPECT_FALSE(res.job_records.at(1).missed_deadline);
    EXPECT_EQ(res.job_records.at(1).completion_time_us, 50);
}

TEST(M17Tests, AbortOnMissFreesCoreForNextJob) {
    // 1 core:
    // Job 1: R=0, C=100, D=50 (misses at t=50, aborted in AbortOnMiss).
    // Job 2: R=50, C=40, D=40 (d=90).
    // Under ContinueOnMiss: Job 1 holds core until t=100 -> Job 2 finishes at 140 -> MISS.
    // Under AbortOnMiss: Job 1 aborted at t=50 -> Job 2 runs [50, 90) -> ON TIME!
    DAG j1(1, 0, 50);
    j1.add_task(1, 100);
    DAG j2(2, 50, 40);
    j2.add_task(1, 40);

    FIFOScheduler cpu;
    SimulationEngine e_cont(1, cpu);
    e_cont.add_dag(j1);
    e_cont.add_dag(j2);
    const SimulationResult r_cont = e_cont.run();
    EXPECT_EQ(r_cont.metrics.deadline_misses, 2u);

    SimulationEngine e_abort(1, cpu);
    e_abort.set_deadline_policy(DeadlinePolicy::AbortOnMiss);
    e_abort.add_dag(j1);
    e_abort.add_dag(j2);
    const SimulationResult r_abort = e_abort.run();
    EXPECT_TRUE(r_abort.all_tasks_completed);
    EXPECT_TRUE(r_abort.no_cpu_overlaps);
    EXPECT_EQ(r_abort.metrics.aborted_jobs, 1u);
    EXPECT_EQ(r_abort.metrics.deadline_misses, 1u);
    EXPECT_TRUE(r_abort.job_records.at(1).aborted);
    EXPECT_FALSE(r_abort.job_records.at(2).missed_deadline);
    EXPECT_EQ(r_abort.job_records.at(2).completion_time_us, 90);
}

TEST(M17Tests, AbortOnMissMetricsAndNoOverlapsWithNetwork) {
    DAG j1(1, 0, 30);
    j1.add_task(1, 20);
    j1.add_task(2, 30);
    j1.add_edge(1, 2, 20, 5);

    DAG j2(2, 30, 100);
    j2.add_task(1, 20);
    j2.add_task(2, 20);
    j2.add_edge(1, 2, 10, 5);

    BranchAdaptiveSharedState shared;
    BranchAdaptiveCPUScheduler cpu(0.0, &shared);
    BranchAdaptiveNetworkScheduler net(&shared);
    SimulationEngine eng(1, cpu, 1'000'000, net, 1);
    eng.set_deadline_policy(DeadlinePolicy::AbortOnMiss);
    eng.add_dag(j1);
    eng.add_dag(j2);

    const SimulationResult res = eng.run();
    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);
    EXPECT_TRUE(res.no_network_overlaps);
    EXPECT_EQ(res.metrics.aborted_jobs, 1u);
    EXPECT_FALSE(res.job_records.at(2).aborted);
    EXPECT_FALSE(res.job_records.at(2).missed_deadline);
}

}  // namespace
}  // namespace sim
