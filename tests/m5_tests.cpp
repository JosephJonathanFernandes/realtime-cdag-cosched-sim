#include <gtest/gtest.h>

#include <stdexcept>

#include "sim/branch_manager.hpp"
#include "sim/co_schedulers.hpp"
#include "sim/cpu_scheduler.hpp"
#include "sim/dag.hpp"
#include "sim/edf_scheduler.hpp"
#include "sim/network_scheduler.hpp"
#include "sim/simulation_engine.hpp"
#include "sim/urgency.hpp"

namespace {

using sim::BranchAdaptiveCPUScheduler;
using sim::BranchAdaptiveNetworkScheduler;
using sim::BranchAdaptiveSharedState;
using sim::BranchOutcomeMap;
using sim::compute_dag_urgency;
using sim::CriticalPathCPUScheduler;
using sim::CriticalPathNetworkScheduler;
using sim::DAG;
using sim::DAGUrgencyTable;
using sim::EDFNetworkScheduler;
using sim::FIFONetworkScheduler;
using sim::FIFOScheduler;
using sim::GlobalEDFScheduler;
using sim::GuardPredicate;
using sim::HighestLevelCPUScheduler;
using sim::MessageKey;
using sim::NetworkBacklogView;
using sim::QueuedMessageInfo;
using sim::ReadyMessageRef;
using sim::ReadyTaskRef;
using sim::sample_branch_outcomes;
using sim::SimulationEngine;
using sim::SimulationResult;
using sim::StaticCAECPUScheduler;
using sim::StaticCAENetworkScheduler;

GuardPredicate When(sim::TaskId branch_id, sim::BranchOutcome outcome) {
    return GuardPredicate{{{branch_id, outcome}}};
}

constexpr sim::BitsPerSec kOneBitPerUs = 1'000'000;

// ============================================================================
// Worked Example 1: Parallel Fork-Join (Diamond) DAG
// ============================================================================

TEST(WorkedExampleTest, DiamondBackwardPassAndNetworkOrder) {
    // Job G1: R=0, D=500 (d=500), B = 1 bit/us (M in bits = T_ser in us).
    // Tasks: A(1)=50, B(2)=120, C(3)=40, D(4)=60 (AND-join).
    // Edges: (A,B)=80, (A,C)=30, (B,D)=90, (C,D)=20.
    DAG dag(1, 0, 500);
    dag.add_task(1, 50);
    dag.add_task(2, 120);
    dag.add_task(3, 40);
    dag.add_task(4, 60);
    dag.add_edge(1, 2, 80, 0);
    dag.add_edge(1, 3, 30, 0);
    dag.add_edge(2, 4, 90, 0);
    dag.add_edge(3, 4, 20, 0);

    const DAGUrgencyTable u = compute_dag_urgency(dag, kOneBitPerUs);

    // Task D (sink)
    EXPECT_EQ(u.tasks.at(4).w_rem_us, 60);
    EXPECT_EQ(u.tasks.at(4).w_after_us, 0);
    EXPECT_EQ(u.tasks.at(4).lct_us, 500);
    EXPECT_EQ(u.tasks.at(4).lst_us, 440);
    EXPECT_EQ(u.tasks.at(4).hop_level, 0u);

    // Edges (B,D) and (C,D)
    EXPECT_EQ(u.edges.at({2, 4}).w_rem_us, 150);
    EXPECT_EQ(u.edges.at({2, 4}).lmd_us, 440);
    EXPECT_EQ(u.edges.at({2, 4}).lms_us, 350);
    EXPECT_EQ(u.edges.at({3, 4}).w_rem_us, 80);
    EXPECT_EQ(u.edges.at({3, 4}).lmd_us, 440);
    EXPECT_EQ(u.edges.at({3, 4}).lms_us, 420);

    // Tasks B and C
    EXPECT_EQ(u.tasks.at(2).w_rem_us, 270);
    EXPECT_EQ(u.tasks.at(2).w_after_us, 150);
    EXPECT_EQ(u.tasks.at(2).lct_us, 350);
    EXPECT_EQ(u.tasks.at(2).lst_us, 230);
    EXPECT_EQ(u.tasks.at(2).hop_level, 1u);

    EXPECT_EQ(u.tasks.at(3).w_rem_us, 120);
    EXPECT_EQ(u.tasks.at(3).w_after_us, 80);
    EXPECT_EQ(u.tasks.at(3).lct_us, 420);
    EXPECT_EQ(u.tasks.at(3).lst_us, 380);
    EXPECT_EQ(u.tasks.at(3).hop_level, 1u);

    // Edges (A,B) and (A,C)
    EXPECT_EQ(u.edges.at({1, 2}).w_rem_us, 350);
    EXPECT_EQ(u.edges.at({1, 2}).lmd_us, 230);
    EXPECT_EQ(u.edges.at({1, 2}).lms_us, 150);
    EXPECT_EQ(u.edges.at({1, 3}).w_rem_us, 150);
    EXPECT_EQ(u.edges.at({1, 3}).lmd_us, 380);
    EXPECT_EQ(u.edges.at({1, 3}).lms_us, 350);

    // Task A (fork)
    EXPECT_EQ(u.tasks.at(1).w_rem_us, 400);
    EXPECT_EQ(u.tasks.at(1).w_after_us, 350);
    EXPECT_EQ(u.tasks.at(1).lct_us, 150);
    EXPECT_EQ(u.tasks.at(1).lst_us, 100);
    EXPECT_EQ(u.tasks.at(1).hop_level, 2u);

    // Under Static-CAE network scheduler, critical message (A,B) [LMS=150]
    // MUST transmit before (A,C) [LMS=350].
    StaticCAECPUScheduler cpu;
    StaticCAENetworkScheduler net;
    SimulationEngine engine(2, cpu, kOneBitPerUs, net, 1);
    engine.add_dag(dag);
    const SimulationResult res = engine.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_EQ(res.message_records.at(MessageKey{1, 1, 2}).tx_start_us, 50);
    EXPECT_EQ(res.message_records.at(MessageKey{1, 1, 3}).tx_start_us, 130);
    EXPECT_LT(res.message_records.at(MessageKey{1, 1, 2}).tx_start_us,
              res.message_records.at(MessageKey{1, 1, 3}).tx_start_us);
}

// ============================================================================
// Worked Example 2: Conditional DAG (Static Staleness vs. Branch-Adaptive P1)
// ============================================================================

TEST(WorkedExampleTest, ConditionalReprioritizationAndDispatchShift) {
    // Job G1: R=0, d=600, B = 1 bit/us.
    //   A(1)=40 forks to:
    //     C1(2)=30  (via M=0, L=0 edge -> starts at 40, resolves Light=1 at 70)
    //     X(3)=60   (via M=20 edge -> delivered at 60, waits in queue while C1 runs)
    //   X branches on C1:
    //     Heavy (0): X --150--> H(4)=180 --100--> J(6)=40
    //     Light (1): X --20---> L(5)=30  --20---> J(6)=40
    DAG g1(1, 0, 600);
    g1.add_task(1, 40);                       // A
    g1.add_branch_task(2, 30, 2);             // C1
    g1.add_task(3, 60);                       // X
    g1.add_task(4, 180, When(2, 0));          // H
    g1.add_task(5, 30, When(2, 1));           // L
    g1.add_task(6, 40);                       // OR-join J

    g1.add_edge(1, 2, 0, 0);
    g1.add_edge(1, 3, 20, 0);
    g1.add_edge(3, 4, 150, 0, When(2, 0));
    g1.add_edge(3, 5, 20, 0, When(2, 1));
    g1.add_edge(4, 6, 100, 0, When(2, 0), 2);
    g1.add_edge(5, 6, 20, 0, When(2, 1), 2);

    // 1. Verify exact static worst-case urgencies BEFORE branch resolution.
    const DAGUrgencyTable u_static = compute_dag_urgency(g1, kOneBitPerUs);
    EXPECT_EQ(u_static.tasks.at(6).lst_us, 560);
    EXPECT_EQ(u_static.tasks.at(4).lst_us, 280);
    EXPECT_EQ(u_static.edges.at({3, 4}).lms_us, 130);
    EXPECT_EQ(u_static.tasks.at(5).lst_us, 510);
    EXPECT_EQ(u_static.edges.at({3, 5}).lms_us, 490);
    EXPECT_EQ(u_static.tasks.at(3).w_rem_us, 530);    // 60 + 150 + 180 + 100 + 40
    EXPECT_EQ(u_static.tasks.at(3).w_after_us, 470);  // 150 + 180 + 100 + 40
    EXPECT_EQ(u_static.tasks.at(3).lct_us, 130);
    EXPECT_EQ(u_static.tasks.at(3).lst_us, 70);

    // 2. Verify exact dynamic urgencies AFTER pruning Heavy branch (H, (X,H), (H,J)).
    const DAGUrgencyTable u_dyn = compute_dag_urgency(
        g1, kOneBitPerUs, {{3, 4}, {4, 6}}, {4});
    EXPECT_EQ(u_dyn.tasks.at(3).w_rem_us, 170);    // 60 + 20 + 30 + 20 + 40
    EXPECT_EQ(u_dyn.tasks.at(3).w_after_us, 110);  // 20 + 30 + 20 + 40
    EXPECT_EQ(u_dyn.tasks.at(3).lct_us, 490);
    EXPECT_EQ(u_dyn.tasks.at(3).lst_us, 430);

    // 3. Direct scheduler dispatch-order check against competing Job G2 task Y (LST=120):
    //    - Static-CAE (B5) retains LST^static(X)=70 < 120 -> picks X first!
    //    - Branch-Adaptive (P1-Core) updates LST^dyn(X)=430 > 120 -> picks Y first!
    DAG g2(2, 0, 170);
    g2.add_task(1, 50);  // Y: LST = 170 - 50 = 120

    StaticCAECPUScheduler b5;
    b5.on_job_registered(g1, kOneBitPerUs);
    b5.on_job_registered(g2, kOneBitPerUs);
    b5.on_task_ready(ReadyTaskRef{1, 3, 600, 90, 0});  // X
    b5.on_task_ready(ReadyTaskRef{2, 1, 170, 90, 1});  // Y
    b5.on_branch_resolved(1, g1, kOneBitPerUs, {{3, 4}, {4, 6}}, {4});  // ignored by B5
    const auto b5_pick = b5.select_next_task(90);
    ASSERT_TRUE(b5_pick.has_value());
    EXPECT_EQ(b5_pick->job_id, 1u);  // Stale LST(X)=70 beats LST(Y)=120.

    BranchAdaptiveSharedState p1_state;
    BranchAdaptiveCPUScheduler p1(0.0, &p1_state);
    p1.on_job_registered(g1, kOneBitPerUs);
    p1.on_job_registered(g2, kOneBitPerUs);
    p1.on_task_ready(ReadyTaskRef{1, 3, 600, 90, 0});  // X
    p1.on_task_ready(ReadyTaskRef{2, 1, 170, 90, 1});  // Y
    p1.on_branch_resolved(1, g1, kOneBitPerUs, {{3, 4}, {4, 6}}, {4});
    const auto p1_pick = p1.select_next_task(90);
    ASSERT_TRUE(p1_pick.has_value());
    EXPECT_EQ(p1_pick->job_id, 2u);  // Updated LST(X)=430 yields to LST(Y)=120!

    // 4. End-to-end simulation check: on 1 core, C1 runs [40, 70] and resolves
    //    Light=1 at t=70 while X waits in the ready queue (delivered at t=60).
    //    G2 arrives at t=70 with Y(50), D=80 (d=150, LST=100):
    //      - B5 runs X [70,130] before Y [130,180] -> G2 MISSES d=150 (tardiness=30)!
    //      - P1-Core runs Y [70,120] before X [120,180] -> BOTH G1 and G2 meet deadlines!
    DAG g2_late(2, 70, 80);
    g2_late.add_task(1, 50);

    {
        StaticCAECPUScheduler cpu;
        StaticCAENetworkScheduler net;
        SimulationEngine eng(1, cpu, kOneBitPerUs, net, 1);
        eng.add_dag(g1, BranchOutcomeMap{{2, 1}});
        eng.add_dag(g2_late);
        const SimulationResult res = eng.run();
        EXPECT_TRUE(res.all_tasks_completed);
        EXPECT_LT(res.task_records.at({1, 3}).start_us,
                  res.task_records.at({2, 1}).start_us);
        EXPECT_TRUE(res.job_records.at(2).missed_deadline);
    }
    {
        BranchAdaptiveSharedState shared;
        BranchAdaptiveCPUScheduler cpu(0.0, &shared);
        BranchAdaptiveNetworkScheduler net(&shared);
        SimulationEngine eng(1, cpu, kOneBitPerUs, net, 1);
        eng.add_dag(g1, BranchOutcomeMap{{2, 1}});
        eng.add_dag(g2_late);
        const SimulationResult res = eng.run();
        EXPECT_TRUE(res.all_tasks_completed);
        EXPECT_LT(res.task_records.at({2, 1}).start_us,
                  res.task_records.at({1, 3}).start_us);
        EXPECT_FALSE(res.job_records.at(1).missed_deadline);
        EXPECT_FALSE(res.job_records.at(2).missed_deadline);
        EXPECT_EQ(res.metrics.deadline_misses, 0u);
        EXPECT_EQ(res.metrics.branch_recomputes, 1u);
    }
}

// ============================================================================
// Baseline Scheduler Ordering Tests (EDF-Net, CPF, HLF)
// ============================================================================

TEST(BaselineSchedulersTest, CPFAndHLFAndEDFNetOrdering) {
    // Task 1: hop_level=2, W_rem=30 (1->2->3, each 10)
    // Task 4: hop_level=0, W_rem=100 (single heavy task)
    DAG dag(1, 0, 200);
    dag.add_task(1, 10);
    dag.add_task(2, 10);
    dag.add_task(3, 10);
    dag.add_task(4, 100);
    dag.add_edge(1, 2, 0, 0);
    dag.add_edge(2, 3, 0, 0);

    // CPF picks task 4 (W_rem=100 > 30).
    CriticalPathCPUScheduler cpf;
    cpf.on_job_registered(dag, kOneBitPerUs);
    cpf.on_task_ready(ReadyTaskRef{1, 1, 200, 0, 0});
    cpf.on_task_ready(ReadyTaskRef{1, 4, 200, 0, 1});
    EXPECT_EQ(cpf.select_next_task(0)->task_id, 4u);

    // HLF picks task 1 (hop_level=2 > 0).
    HighestLevelCPUScheduler hlf;
    hlf.on_job_registered(dag, kOneBitPerUs);
    hlf.on_task_ready(ReadyTaskRef{1, 4, 200, 0, 0});
    hlf.on_task_ready(ReadyTaskRef{1, 1, 200, 0, 1});
    EXPECT_EQ(hlf.select_next_task(0)->task_id, 1u);

    // EDF-Net picks earlier job_deadline_us.
    EDFNetworkScheduler edf_net;
    edf_net.on_message_ready(ReadyMessageRef{1, 1, 2, 10, 0, 300, 0, 0});
    edf_net.on_message_ready(ReadyMessageRef{2, 1, 2, 10, 0, 100, 0, 1});
    EXPECT_EQ(edf_net.select_next_message(0)->job_id, 2u);
}

// ============================================================================
// P1-Backlog (alpha > 0) Exact Calculation & Regression Test
// ============================================================================

TEST(BacklogExtensionTest, AlphaPositiveBoostsProducerAndCanRegressSink) {
    EXPECT_THROW(BranchAdaptiveCPUScheduler(-0.1), std::invalid_argument);

    // Job 1 (producer): T1(10) --[M=10, L=0]--> T2(10), d=120 -> LST(T1) = 90, LMS(1->2) = 100.
    // Job 2 (sink):     T1(10),                          d=90  -> LST(T1) = 80, Q_net = 0.
    // Job 3 (queued net msg): T1(10) --[M=50, L=0]--> T2(10), d=100 -> LMS = 40 (<= 100!).
    // With channel residual = 20 us and queued msg (50 us) having LMS=40 <= 100:
    //   Q_net(J1:T1) = 20 + 50 = 70 us.
    //   - alpha = 0.0 (P1-Core):    Key(J1:T1) = 90,  Key(J2:T1) = 80 -> picks Sink (J2)!
    //   - alpha = 1.0 (P1-Backlog): Key(J1:T1) = 20,  Key(J2:T1) = 80 -> boosts Producer (J1),
    //                               starving Sink (J2) (intentional regression case)!
    DAG j1(1, 0, 120);
    j1.add_task(1, 10);
    j1.add_task(2, 10);
    j1.add_edge(1, 2, 10, 0);

    DAG j2(2, 0, 90);
    j2.add_task(1, 10);

    DAG j3(3, 0, 100);
    j3.add_task(1, 10);
    j3.add_task(2, 10);
    j3.add_edge(1, 2, 50, 0);

    NetworkBacklogView view;
    view.channel_residual_us = 20;
    view.queued_messages.push_back(QueuedMessageInfo{3, 1, 2, 50});

    BranchAdaptiveCPUScheduler p1_core(0.0);
    BranchAdaptiveCPUScheduler p1_backlog(1.0);
    for (auto* sched : {&p1_core, &p1_backlog}) {
        sched->on_job_registered(j1, kOneBitPerUs);
        sched->on_job_registered(j2, kOneBitPerUs);
        sched->on_job_registered(j3, kOneBitPerUs);
        sched->on_network_state_update(view);
        sched->on_task_ready(ReadyTaskRef{1, 1, 120, 0, 0});
        sched->on_task_ready(ReadyTaskRef{2, 1, 90, 0, 1});
    }

    EXPECT_EQ(p1_backlog.estimated_backlog_us(1, 1), 70);
    EXPECT_EQ(p1_backlog.estimated_backlog_us(1, 2), 0);
    EXPECT_DOUBLE_EQ(p1_backlog.dispatch_key(ReadyTaskRef{1, 1, 120, 0, 0}), 20.0);
    EXPECT_DOUBLE_EQ(p1_backlog.dispatch_key(ReadyTaskRef{2, 1, 90, 0, 1}), 80.0);

    EXPECT_EQ(p1_core.select_next_task(0)->job_id, 2u);     // Protects sink.
    EXPECT_EQ(p1_backlog.select_next_task(0)->job_id, 1u);  // Boosts producer (regresses sink).
}

// ============================================================================
// Paired-Seed Determinism & Invariants Across All Policies (B1-B5, P1)
// ============================================================================

TEST(CoSchedulerDeterminismTest, AllPoliciesDeterministicAndOverlapFree) {
    DAG dag(1, 0, 300);
    dag.add_branch_task(1, 20, 2);
    dag.add_task(2, 80, When(1, 0));
    dag.add_task(3, 25, When(1, 1));
    dag.add_task(4, 15);
    dag.add_edge(1, 2, 40, 10, When(1, 0));
    dag.add_edge(1, 3, 10, 5, When(1, 1));
    dag.add_edge(2, 4, 30, 5, When(1, 0), 1);
    dag.add_edge(3, 4, 10, 0, When(1, 1), 1);

    const BranchOutcomeMap outcomes = sample_branch_outcomes(dag, 1001);

    auto verify = [&](SimulationEngine& eng) {
        eng.add_dag(dag, outcomes);
        const SimulationResult r = eng.run();
        EXPECT_TRUE(r.all_tasks_completed);
        EXPECT_TRUE(r.no_cpu_overlaps);
        EXPECT_TRUE(r.no_network_overlaps);
        EXPECT_GT(r.metrics.cpu_schedule_decisions, 0u);
        return r.makespan_us;
    };

    FIFOScheduler b1_c; FIFONetworkScheduler b1_n;
    SimulationEngine e1(2, b1_c, kOneBitPerUs, b1_n, 1);
    EXPECT_GT(verify(e1), 0);

    GlobalEDFScheduler b2_c; EDFNetworkScheduler b2_n;
    SimulationEngine e2(2, b2_c, kOneBitPerUs, b2_n, 1);
    EXPECT_GT(verify(e2), 0);

    CriticalPathCPUScheduler b3_c; CriticalPathNetworkScheduler b3_n;
    SimulationEngine e3(2, b3_c, kOneBitPerUs, b3_n, 1);
    EXPECT_GT(verify(e3), 0);

    HighestLevelCPUScheduler b4_c; FIFONetworkScheduler b4_n;
    SimulationEngine e4(2, b4_c, kOneBitPerUs, b4_n, 1);
    EXPECT_GT(verify(e4), 0);

    StaticCAECPUScheduler b5_c; StaticCAENetworkScheduler b5_n;
    SimulationEngine e5(2, b5_c, kOneBitPerUs, b5_n, 1);
    EXPECT_GT(verify(e5), 0);

    BranchAdaptiveSharedState s_core, s_bl;
    BranchAdaptiveCPUScheduler p1c_c(0.0, &s_core);
    BranchAdaptiveNetworkScheduler p1c_n(&s_core);
    SimulationEngine e6(2, p1c_c, kOneBitPerUs, p1c_n, 1);
    const sim::TimeUs m_core = verify(e6);

    BranchAdaptiveCPUScheduler p1b_c(0.5, &s_bl);
    BranchAdaptiveNetworkScheduler p1b_n(&s_bl);
    SimulationEngine e7(2, p1b_c, kOneBitPerUs, p1b_n, 1);
    EXPECT_GT(verify(e7), 0);

    // Determinism check on P1-Core.
    BranchAdaptiveSharedState s_core2;
    BranchAdaptiveCPUScheduler p1c_c2(0.0, &s_core2);
    BranchAdaptiveNetworkScheduler p1c_n2(&s_core2);
    SimulationEngine e6_rep(2, p1c_c2, kOneBitPerUs, p1c_n2, 1);
    EXPECT_EQ(verify(e6_rep), m_core);
}

}  // namespace
