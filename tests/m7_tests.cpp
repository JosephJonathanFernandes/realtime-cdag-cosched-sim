#include <gtest/gtest.h>

#include "sim/branch_manager.hpp"
#include "sim/co_schedulers.hpp"
#include "sim/cpu_scheduler.hpp"
#include "sim/dag.hpp"
#include "sim/edf_scheduler.hpp"
#include "sim/network_scheduler.hpp"
#include "sim/simulation_engine.hpp"

namespace {

using sim::BranchAdaptiveCPUScheduler;
using sim::BranchAdaptiveNetworkScheduler;
using sim::BranchAdaptiveSharedState;
using sim::BranchOutcomeMap;
using sim::DAG;
using sim::ExecMode;
using sim::FIFONetworkScheduler;
using sim::FIFOScheduler;
using sim::GlobalEDFScheduler;
using sim::GuardPredicate;
using sim::MessageKey;
using sim::SimulationEngine;
using sim::SimulationResult;
using sim::TimeUs;

GuardPredicate When(sim::TaskId branch_id, sim::BranchOutcome outcome) {
    return GuardPredicate{{{branch_id, outcome}}};
}

constexpr sim::BitsPerSec kOneBitPerUs = 1'000'000;

// ============================================================================
// Preemptive CPU Execution Tests
// ============================================================================

TEST(PreemptionTest, UrgentJobPreemptsRunningJobAndResumes) {
    // 1 core:
    //   Job 1: R=0,  T1(100), D=200 (d=200) -> starts at 0.
    //   Job 2: R=20, T1(30),  D=40  (d=60)  -> preempts J1 at t=20!
    // Expected intervals:
    //   J1:T1 [0, 20)   (20 us done, 80 us remaining)
    //   J2:T1 [20, 50)  (finishes on-time at 50 <= 60)
    //   J1:T1 [50, 130) (resumes and finishes at 130 <= 200)
    DAG j1(1, 0, 200);
    j1.add_task(1, 100);

    DAG j2(2, 20, 40);
    j2.add_task(1, 30);

    GlobalEDFScheduler sched;
    SimulationEngine eng(1, sched);
    eng.set_exec_mode(ExecMode::Preemptive);
    eng.add_dag(j1);
    eng.add_dag(j2);
    const SimulationResult res = eng.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);
    EXPECT_EQ(res.metrics.cpu_preemptions, 1u);
    EXPECT_EQ(res.metrics.deadline_misses, 0u);
    EXPECT_EQ(res.makespan_us, 130);

    ASSERT_EQ(res.cpu_history.size(), 3u);
    EXPECT_EQ(res.cpu_history[0].job_id, 1u);
    EXPECT_EQ(res.cpu_history[0].start_us, 0);
    EXPECT_EQ(res.cpu_history[0].end_us, 20);

    EXPECT_EQ(res.cpu_history[1].job_id, 2u);
    EXPECT_EQ(res.cpu_history[1].start_us, 20);
    EXPECT_EQ(res.cpu_history[1].end_us, 50);

    EXPECT_EQ(res.cpu_history[2].job_id, 1u);
    EXPECT_EQ(res.cpu_history[2].start_us, 50);
    EXPECT_EQ(res.cpu_history[2].end_us, 130);

    EXPECT_EQ(res.job_records.at(1).completion_time_us, 130);
    EXPECT_EQ(res.job_records.at(2).completion_time_us, 50);
}

TEST(PreemptionTest, NonPreemptiveMissesWherePreemptiveMeetsDeadlines) {
    DAG j1(1, 0, 200);
    j1.add_task(1, 100);

    DAG j2(2, 20, 40);
    j2.add_task(1, 30);

    GlobalEDFScheduler s_np;
    SimulationEngine e_np(1, s_np);
    e_np.set_exec_mode(ExecMode::NonPreemptive);
    e_np.add_dag(j1);
    e_np.add_dag(j2);
    const SimulationResult r_np = e_np.run();
    EXPECT_EQ(r_np.metrics.cpu_preemptions, 0u);
    EXPECT_EQ(r_np.metrics.deadline_misses, 1u);
    EXPECT_TRUE(r_np.job_records.at(2).missed_deadline);
    EXPECT_EQ(r_np.job_records.at(2).tardiness_us, 70);  // 130 - 60

    GlobalEDFScheduler s_p;
    SimulationEngine e_p(1, s_p);
    e_p.set_exec_mode(ExecMode::Preemptive);
    e_p.add_dag(j1);
    e_p.add_dag(j2);
    const SimulationResult r_p = e_p.run();
    EXPECT_EQ(r_p.metrics.cpu_preemptions, 1u);
    EXPECT_EQ(r_p.metrics.deadline_misses, 0u);
}

TEST(PreemptionTest, PreemptionWithBranchAdaptiveCoScheduler) {
    // Conditional DAG G1: C1(20) branches to Heavy(100) or Light(30) -> J(10).
    // Urgent job G2 arrives at t=30 while Heavy is running -> preempts Heavy under P1-Core.
    DAG g1(1, 0, 300);
    g1.add_branch_task(1, 20, 2);
    g1.add_task(2, 100, When(1, 0));
    g1.add_task(3, 30, When(1, 1));
    g1.add_task(4, 10);
    g1.add_edge(1, 2, 0, 0, When(1, 0));
    g1.add_edge(1, 3, 0, 0, When(1, 1));
    g1.add_edge(2, 4, 0, 0, When(1, 0), 1);
    g1.add_edge(3, 4, 0, 0, When(1, 1), 1);

    DAG g2(2, 30, 50);  // d=80, LST=50 < Heavy's LST=190
    g2.add_task(1, 30);

    BranchAdaptiveSharedState shared;
    BranchAdaptiveCPUScheduler cpu(0.0, &shared);
    BranchAdaptiveNetworkScheduler net(&shared);
    SimulationEngine eng(1, cpu, kOneBitPerUs, net, 1);
    eng.set_exec_mode(ExecMode::Preemptive);
    eng.add_dag(g1, BranchOutcomeMap{{1, 0}});
    eng.add_dag(g2);
    const SimulationResult res = eng.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);
    EXPECT_TRUE(res.no_network_overlaps);
    EXPECT_EQ(res.metrics.cpu_preemptions, 1u);
    EXPECT_EQ(res.metrics.deadline_misses, 0u);
    EXPECT_EQ(res.job_records.at(2).completion_time_us, 60);
    EXPECT_EQ(res.job_records.at(1).completion_time_us, 160);
}

// ============================================================================
// Multi-Channel Network Tests (q > 1)
// ============================================================================

TEST(MultiChannelTest, TwoChannelsTransmitConcurrentlyZeroWait) {
    // 2 cores, 2 channels, B = 1 bit/us.
    // Job 1 & Job 2 both finish T1 at t=10 and send M=40, L=5 concurrently on ch0 and ch1.
    DAG j1(1, 0, 100);
    j1.add_task(1, 10);
    j1.add_task(2, 10);
    j1.add_edge(1, 2, 40, 5);

    DAG j2(2, 0, 100);
    j2.add_task(1, 10);
    j2.add_task(2, 10);
    j2.add_edge(1, 2, 40, 5);

    FIFOScheduler cpu;
    FIFONetworkScheduler net;
    SimulationEngine eng(2, cpu, kOneBitPerUs, net, 2);
    eng.add_dag(j1);
    eng.add_dag(j2);
    const SimulationResult res = eng.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_network_overlaps);
    EXPECT_EQ(res.message_records.at(MessageKey{1, 1, 2}).tx_start_us, 10);
    EXPECT_EQ(res.message_records.at(MessageKey{2, 1, 2}).tx_start_us, 10);
    EXPECT_EQ(res.message_records.at(MessageKey{1, 1, 2}).queue_wait_us, 0);
    EXPECT_EQ(res.message_records.at(MessageKey{2, 1, 2}).queue_wait_us, 0);
    EXPECT_EQ(res.message_records.at(MessageKey{1, 1, 2}).channel_id, 0u);
    EXPECT_EQ(res.message_records.at(MessageKey{2, 1, 2}).channel_id, 1u);
    EXPECT_EQ(res.makespan_us, 65);  // 10 + 40 + 5 + 10
    EXPECT_DOUBLE_EQ(res.network_metrics.mean_queue_wait_us, 0.0);
}

TEST(MultiChannelTest, ThreeMessagesOnTwoChannelsExactQueueing) {
    // 1 entry forks 3 messages on 2 channels (B = 1 bit/us):
    //   1->2: M=20, L=0 -> ch0 [10, 30)
    //   1->3: M=50, L=0 -> ch1 [10, 60)
    //   1->4: M=15, L=0 -> waits until ch0 frees at 30 -> ch0 [30, 45), wait=20!
    DAG dag(1, 0, 100);
    dag.add_task(1, 10);
    dag.add_task(2, 5);
    dag.add_task(3, 5);
    dag.add_task(4, 5);
    dag.add_edge(1, 2, 20, 0);
    dag.add_edge(1, 3, 50, 0);
    dag.add_edge(1, 4, 15, 0);

    FIFOScheduler cpu;
    FIFONetworkScheduler net;
    SimulationEngine eng(3, cpu, kOneBitPerUs, net, 2);
    eng.add_dag(dag);
    const SimulationResult res = eng.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_network_overlaps);
    EXPECT_EQ(res.message_records.at(MessageKey{1, 1, 2}).tx_start_us, 10);
    EXPECT_EQ(res.message_records.at(MessageKey{1, 1, 3}).tx_start_us, 10);
    EXPECT_EQ(res.message_records.at(MessageKey{1, 1, 4}).tx_start_us, 30);
    EXPECT_EQ(res.message_records.at(MessageKey{1, 1, 4}).queue_wait_us, 20);
    EXPECT_EQ(res.message_records.at(MessageKey{1, 1, 4}).channel_id, 0u);
    EXPECT_EQ(res.makespan_us, 65);
}

}  // namespace
