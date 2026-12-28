#include <gtest/gtest.h>

#include <stdexcept>

#include "sim/co_schedulers.hpp"
#include "sim/dag.hpp"
#include "sim/edf_scheduler.hpp"
#include "sim/network_scheduler.hpp"
#include "sim/simulation_engine.hpp"
#include "sim/workload_generator.hpp"

namespace {

using sim::BranchAdaptiveCPUScheduler;
using sim::BranchAdaptiveNetworkScheduler;
using sim::BranchAdaptiveSharedState;
using sim::DAG;
using sim::ExecMode;
using sim::FIFONetworkScheduler;
using sim::FIFOScheduler;
using sim::generate_random_cdag;
using sim::generate_random_cdag_workload;
using sim::generate_workload;
using sim::GlobalEDFScheduler;
using sim::HybridCongestionCPUScheduler;
using sim::HybridCongestionNetworkScheduler;
using sim::NetworkBacklogView;
using sim::QueuedMessageInfo;
using sim::RandomCDAGConfig;
using sim::ReadyMessageRef;
using sim::ReadyTaskRef;
using sim::SimulationEngine;
using sim::SimulationResult;
using sim::WorkloadConfig;

constexpr sim::BitsPerSec kOneBitPerUs = 1'000'000;

// ============================================================================
// Feature 1: Congestion-Adaptive Hybrid Co-Scheduler (P2-Hybrid)
// ============================================================================

TEST(HybridSchedulerTest, SwitchesBetweenLSTAndJobDeadlineAtThreshold) {
    // Job 1: T1(10) --[M=10]--> T2(10), d=120 -> LST(T1) = 90.
    // Job 2: T1(10) --[M=10]--> T2(10), d=110 -> LST(T1) = 80.
    // Wait: make Job 1 have SMALLER LST (70 < 80) but LARGER d (140 > 110)!
    DAG j1(1, 0, 140);
    j1.add_task(1, 10);
    j1.add_task(2, 50);
    j1.add_edge(1, 2, 10, 0);  // LST(1) = 140 - 70 = 70, d = 140.

    DAG j2(2, 0, 110);
    j2.add_task(1, 10);
    j2.add_task(2, 10);
    j2.add_edge(1, 2, 10, 0);  // LST(1) = 110 - 30 = 80, d = 110.

    BranchAdaptiveSharedState shared;
    HybridCongestionCPUScheduler cpu(2, &shared);
    cpu.on_job_registered(j1, kOneBitPerUs);
    cpu.on_job_registered(j2, kOneBitPerUs);

    // Unsaturated (1 queued msg < threshold 2): picks smaller LST -> Job 1!
    NetworkBacklogView low_q;
    low_q.queued_messages.push_back(QueuedMessageInfo{1, 1, 2, 10});
    cpu.on_network_state_update(low_q);
    EXPECT_FALSE(cpu.is_congested());
    cpu.on_task_ready(ReadyTaskRef{1, 1, 140, 0, 0});
    cpu.on_task_ready(ReadyTaskRef{2, 1, 110, 0, 1});
    EXPECT_EQ(cpu.select_next_task(0)->job_id, 1u);

    // Saturated (2 queued msgs >= threshold 2): switches to job deadline -> Job 2!
    cpu.on_task_ready(ReadyTaskRef{1, 1, 140, 0, 2});
    NetworkBacklogView high_q;
    high_q.queued_messages.push_back(QueuedMessageInfo{1, 1, 2, 10});
    high_q.queued_messages.push_back(QueuedMessageInfo{2, 1, 2, 10});
    cpu.on_network_state_update(high_q);
    EXPECT_TRUE(cpu.is_congested());
    EXPECT_EQ(cpu.select_next_task(0)->job_id, 2u);
}

TEST(HybridSchedulerTest, NetworkSchedulerSwitchesAtThreshold) {
    DAG j1(1, 0, 140);
    j1.add_task(1, 10);
    j1.add_task(2, 50);
    j1.add_edge(1, 2, 10, 0);  // LMS = 140 - 60 = 80, d = 140.

    DAG j2(2, 0, 110);
    j2.add_task(1, 10);
    j2.add_task(2, 10);
    j2.add_edge(1, 2, 10, 0);  // LMS = 110 - 20 = 90, d = 110.

    BranchAdaptiveSharedState shared;
    HybridCongestionNetworkScheduler net(2, &shared);
    net.on_job_registered(j1, kOneBitPerUs);
    net.on_job_registered(j2, kOneBitPerUs);

    // 2 queued >= threshold 2 -> picks smaller d_k (Job 2).
    net.on_message_ready(ReadyMessageRef{1, 1, 2, 10, 0, 140, 0, 0});
    net.on_message_ready(ReadyMessageRef{2, 1, 2, 10, 0, 110, 0, 1});
    EXPECT_TRUE(net.is_congested());
    EXPECT_EQ(net.select_next_message(0)->job_id, 2u);

    // M9 hysteresis: enter=2, exit=max(1, 2/2)=1. After popping 1 message (1 left),
    // queue remains in the hysteresis band [exit, enter) until drained below exit.
    EXPECT_TRUE(net.is_congested());
    EXPECT_EQ(net.select_next_message(0)->job_id, 1u);
    EXPECT_FALSE(net.is_congested());
}

// ============================================================================
// Feature 3: Preemption Context-Switch Overhead
// ============================================================================

TEST(ContextSwitchTest, RejectsNegativeOverheadAndChargesPreemptionCost) {
    GlobalEDFScheduler sched;
    SimulationEngine eng(1, sched);
    EXPECT_THROW(eng.set_context_switch_us(-1), std::invalid_argument);

    // Job 1: R=0, T1(100), d=250. Job 2: R=20, T1(30), d=60.
    // Context switch = 5 us:
    //   J1 [0, 20)
    //   J2 occupies [20, 55) (5 us switch + 30 us work), finishes at 55!
    //   J1 resumes at 55, finishes at 135 (80 us remaining)!
    DAG j1(1, 0, 250);
    j1.add_task(1, 100);
    DAG j2(2, 20, 40);
    j2.add_task(1, 30);

    eng.set_exec_mode(ExecMode::Preemptive);
    eng.set_context_switch_us(5);
    eng.add_dag(j1);
    eng.add_dag(j2);
    const SimulationResult res = eng.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);
    EXPECT_EQ(res.metrics.cpu_preemptions, 1u);
    EXPECT_EQ(res.metrics.total_context_switch_us, 5);
    EXPECT_EQ(res.job_records.at(2).completion_time_us, 55);
    EXPECT_EQ(res.job_records.at(1).completion_time_us, 135);
    EXPECT_EQ(res.makespan_us, 135);
}

// ============================================================================
// Feature 4: Actual Execution Time <= WCET
// ============================================================================

TEST(EarlyExecutionTest, ValidatesBoundsAndReclaimsEarlyCompletionTime) {
    DAG bad_gt(1, 0, 100);
    bad_gt.add_task(1, 50);
    bad_gt.set_task_actual_exec_time(1, 51);  // > WCET
    EXPECT_FALSE(bad_gt.validate().ok);

    DAG bad_zero(2, 0, 100);
    bad_zero.add_task(1, 50);
    bad_zero.set_task_actual_exec_time(1, 0);
    EXPECT_FALSE(bad_zero.validate().ok);

    // Job 1: WCET=100, actual=40 -> completes at 40; Job 2 starts at 40 (not 100)!
    DAG j1(1, 0, 200);
    j1.add_task(1, 100);
    j1.set_task_actual_exec_time(1, 40);

    DAG j2(2, 0, 200);
    j2.add_task(1, 30);

    FIFOScheduler sched;
    SimulationEngine eng(1, sched);
    eng.add_dag(j1);
    eng.add_dag(j2);
    const SimulationResult res = eng.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_EQ(res.task_records.at({1, 1}).finish_us, 40);
    EXPECT_EQ(res.task_records.at({2, 1}).start_us, 40);
    EXPECT_EQ(res.task_records.at({2, 1}).finish_us, 70);
}

// ============================================================================
// Feature 5: Parameterized Random Multi-Way Nested c-DAG Generator
// ============================================================================

TEST(RandomCDAGTest, RejectsInvalidConfigAndGeneratesValidNestedMultiWayDAGs) {
    RandomCDAGConfig bad;
    bad.num_branches = 1;
    EXPECT_THROW(generate_random_cdag(1, 0, bad, 42), std::invalid_argument);
    bad.num_branches = 5;
    EXPECT_THROW(generate_random_cdag(1, 0, bad, 42), std::invalid_argument);

    for (std::uint32_t nb : {2u, 3u, 4u}) {
        RandomCDAGConfig cfg;
        cfg.num_branches = nb;
        cfg.include_nested_branch = true;
        cfg.parallel_width = 2;
        const auto jobs = generate_random_cdag_workload(10, 4, 0.80, cfg, 777 + nb);
        ASSERT_EQ(jobs.size(), 10u);
        for (const auto& j : jobs) {
            EXPECT_TRUE(j.dag.validate().ok);
            EXPECT_GT(j.dag.tasks().size(), 8u);
        }

        BranchAdaptiveSharedState shared;
        BranchAdaptiveCPUScheduler cpu(0.0, &shared);
        BranchAdaptiveNetworkScheduler net(&shared);
        SimulationEngine eng(4, cpu, cfg.bandwidth_bps, net, 2);
        for (const auto& j : jobs) {
            eng.add_dag(j.dag, j.outcomes);
        }
        const SimulationResult res = eng.run();
        EXPECT_TRUE(res.all_tasks_completed);
        EXPECT_TRUE(res.no_cpu_overlaps);
        EXPECT_TRUE(res.no_network_overlaps);
    }
}

// ============================================================================
// Feature 6: O(log N) Versioned Heap Scaling Sanity Check
// ============================================================================

TEST(HeapScalingTest, P1CoreHandles200JobsDeterministically) {
    WorkloadConfig cfg;
    cfg.num_jobs = 200;
    cfg.num_cores = 4;
    cfg.target_utilization = 0.85;
    cfg.target_ccr = 0.5;
    cfg.correlated_topology = true;
    const auto jobs = generate_workload(cfg, 2026);

    BranchAdaptiveSharedState s1, s2;
    BranchAdaptiveCPUScheduler c1(0.0, &s1), c2(0.0, &s2);
    BranchAdaptiveNetworkScheduler n1(&s1), n2(&s2);
    SimulationEngine e1(4, c1, cfg.bandwidth_bps, n1, 2);
    SimulationEngine e2(4, c2, cfg.bandwidth_bps, n2, 2);
    for (const auto& j : jobs) {
        e1.add_dag(j.dag, j.outcomes);
        e2.add_dag(j.dag, j.outcomes);
    }
    const SimulationResult r1 = e1.run();
    const SimulationResult r2 = e2.run();

    EXPECT_TRUE(r1.all_tasks_completed);
    EXPECT_TRUE(r1.no_cpu_overlaps);
    EXPECT_TRUE(r1.no_network_overlaps);
    EXPECT_EQ(r1.makespan_us, r2.makespan_us);
    EXPECT_EQ(r1.metrics.deadline_misses, r2.metrics.deadline_misses);
}

}  // namespace
