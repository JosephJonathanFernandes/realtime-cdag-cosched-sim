#include <gtest/gtest.h>

#include <stdexcept>

#include "sim/branch_manager.hpp"
#include "sim/cpu_scheduler.hpp"
#include "sim/dag.hpp"
#include "sim/edf_scheduler.hpp"
#include "sim/network_scheduler.hpp"
#include "sim/simulation_engine.hpp"

namespace {

using sim::BranchOutcomeMap;
using sim::DAG;
using sim::FIFONetworkScheduler;
using sim::FIFOScheduler;
using sim::GlobalEDFScheduler;
using sim::GuardLiteral;
using sim::GuardPredicate;
using sim::MessageKey;
using sim::sample_branch_outcomes;
using sim::SimulationEngine;
using sim::SimulationResult;
using sim::TaskState;

GuardPredicate When(sim::TaskId branch_id, sim::BranchOutcome outcome) {
    return GuardPredicate{{{branch_id, outcome}}};
}

GuardPredicate WhenBoth(sim::TaskId b1, sim::BranchOutcome o1,
                        sim::TaskId b2, sim::BranchOutcome o2) {
    return GuardPredicate{{{b1, o1}, {b2, o2}}};
}

DAG BuildSimpleIfElse(sim::JobId job_id, sim::TimeUs rel_deadline) {
    // C(10) branches {0: Heavy B0(50), 1: Light B1(15)} -> OR-join J(10).
    // B = 1'000'000 bps (1 bit/us).
    //   C->B0: M=20, L=5 (tx=25)   B0->J: M=30, L=10 (tx=40)
    //   C->B1: M=5,  L=0 (tx=5)    B1->J: M=5,  L=0  (tx=5)
    DAG dag(job_id, 0, rel_deadline);
    dag.add_branch_task(1, 10, 2);
    dag.add_task(2, 50, When(1, 0));
    dag.add_task(3, 15, When(1, 1));
    dag.add_task(4, 10);

    dag.add_edge(1, 2, 20, 5, When(1, 0));
    dag.add_edge(1, 3, 5, 0, When(1, 1));
    dag.add_edge(2, 4, 30, 10, When(1, 0), 1);
    dag.add_edge(3, 4, 5, 0, When(1, 1), 1);
    return dag;
}

// ============================================================================
// Conditional Validation Tests
// ============================================================================

TEST(ConditionalValidationTest, RejectsInvalidBranchCountsAndBadGuards) {
    DAG one_branch(1, 0, 100);
    one_branch.add_branch_task(1, 10, 1);
    EXPECT_FALSE(one_branch.validate().ok);

    DAG unknown_var(2, 0, 100);
    unknown_var.add_task(1, 10, When(99, 0));
    EXPECT_FALSE(unknown_var.validate().ok);

    DAG non_branch_var(3, 0, 100);
    non_branch_var.add_task(1, 10);
    non_branch_var.add_task(2, 10, When(1, 0));
    EXPECT_FALSE(non_branch_var.validate().ok);

    DAG out_of_range(4, 0, 100);
    out_of_range.add_branch_task(1, 10, 2);
    out_of_range.add_task(2, 10, When(1, 2));
    EXPECT_FALSE(out_of_range.validate().ok);

    DAG dup_lit(5, 0, 100);
    dup_lit.add_branch_task(1, 10, 2);
    dup_lit.add_task(2, 10, WhenBoth(1, 0, 1, 1));
    EXPECT_FALSE(dup_lit.validate().ok);
}

TEST(ConditionalValidationTest, RejectsCircularCausalGuard) {
    // Task 1 guarded on its own descendant branch task 2.
    DAG dag(1, 0, 100);
    dag.add_branch_task(2, 10, 2);
    dag.add_task(1, 10, When(2, 0));
    dag.add_edge(1, 2, 0, 0, When(2, 0));
    EXPECT_FALSE(dag.validate().ok);
}

TEST(ConditionalValidationTest, RejectsInvalidOrGroupsAndEndpointMismatch) {
    // Missing exhaustive outcome 1 on OR-group.
    DAG non_exhaustive(1, 0, 100);
    non_exhaustive.add_branch_task(1, 10, 2);
    non_exhaustive.add_task(2, 10, When(1, 0));
    non_exhaustive.add_task(3, 10);
    non_exhaustive.add_edge(1, 2, 0, 0, When(1, 0));
    non_exhaustive.add_edge(2, 3, 0, 0, When(1, 0), 1);
    EXPECT_FALSE(non_exhaustive.validate().ok);

    // Duplicate outcome 0 on OR-group.
    DAG dup_outcome(2, 0, 100);
    dup_outcome.add_branch_task(1, 10, 2);
    dup_outcome.add_task(2, 10, When(1, 0));
    dup_outcome.add_task(3, 10, When(1, 0));
    dup_outcome.add_task(4, 10);
    dup_outcome.add_edge(1, 2, 0, 0, When(1, 0));
    dup_outcome.add_edge(1, 3, 0, 0, When(1, 0));
    dup_outcome.add_edge(2, 4, 0, 0, When(1, 0), 1);
    dup_outcome.add_edge(3, 4, 0, 0, When(1, 0), 1);
    EXPECT_FALSE(dup_outcome.validate().ok);

    // Edge guard fails to imply destination guard.
    DAG mismatch(3, 0, 100);
    mismatch.add_branch_task(1, 10, 2);
    mismatch.add_task(2, 10, When(1, 0));
    mismatch.add_edge(1, 2, 0, 0);  // TRUE does not imply (X_1 == 0).
    EXPECT_FALSE(mismatch.validate().ok);
}

TEST(ConditionalValidationTest, RejectsMissingOrInvalidBranchOutcomes) {
    DAG dag = BuildSimpleIfElse(1, 200);
    FIFOScheduler cpu;
    FIFONetworkScheduler net;
    SimulationEngine engine(2, cpu, 1'000'000, net, 1);

    EXPECT_THROW(engine.add_dag(dag), std::invalid_argument);
    EXPECT_THROW(engine.add_dag(dag, BranchOutcomeMap{}), std::invalid_argument);
    EXPECT_THROW(engine.add_dag(dag, BranchOutcomeMap{{1, 2}}), std::invalid_argument);
    EXPECT_THROW(engine.add_dag(dag, BranchOutcomeMap{{1, 0}, {2, 0}}),
                 std::invalid_argument);
}

// ============================================================================
// Runtime Branching, Pruning & Join Semantics Tests
// ============================================================================

TEST(ConditionalExecutionTest, SimpleIfElseHeavyAndLightBranchesZeroLeakage) {
    // Heavy branch (X_1 = 0):
    //   C: [0, 10], C->B0: [10, 30) del=35, B0: [35, 85], B0->J: [85, 115) del=125,
    //   J: [125, 135]. Makespan = 135. B1 and its edges pruned (0 CPU/net usage).
    {
        DAG dag = BuildSimpleIfElse(1, 100);
        FIFOScheduler cpu;
        FIFONetworkScheduler net;
        SimulationEngine engine(2, cpu, 1'000'000, net, 1);
        engine.add_dag(dag, BranchOutcomeMap{{1, 0}});
        const SimulationResult res = engine.run();

        EXPECT_TRUE(res.all_tasks_completed);
        EXPECT_TRUE(res.no_cpu_overlaps);
        EXPECT_TRUE(res.no_network_overlaps);
        EXPECT_EQ(res.makespan_us, 135);

        EXPECT_EQ(res.task_records.at({1, 2}).state, TaskState::Completed);
        EXPECT_EQ(res.task_records.at({1, 3}).state, TaskState::Pruned);
        EXPECT_EQ(res.task_records.at({1, 4}).start_us, 125);
        EXPECT_EQ(res.task_records.at({1, 4}).finish_us, 135);
        EXPECT_EQ(res.cpu_history.size(), 3u);  // C, B0, J only.
        EXPECT_EQ(res.network_history.size(), 2u);  // C->B0, B0->J only.
        EXPECT_TRUE(res.message_records.at(MessageKey{1, 1, 3}).pruned);
        EXPECT_TRUE(res.message_records.at(MessageKey{1, 3, 4}).pruned);
        EXPECT_EQ(res.network_metrics.pruned_messages, 2u);
        EXPECT_EQ(res.network_metrics.total_transmitted_bits, 50);

        EXPECT_EQ(res.job_records.at(1).active_tasks, 3u);
        EXPECT_EQ(res.job_records.at(1).pruned_tasks, 1u);
        EXPECT_TRUE(res.job_records.at(1).missed_deadline);
        EXPECT_EQ(res.job_records.at(1).tardiness_us, 35);

        ASSERT_EQ(res.branch_resolutions.size(), 1u);
        EXPECT_EQ(res.branch_resolutions[0].outcome, 0u);
        EXPECT_EQ(res.branch_resolutions[0].pruned_tasks, 1u);
        EXPECT_EQ(res.branch_resolutions[0].pruned_edges, 2u);
    }

    // Light branch (X_1 = 1) with SAME deadline D = 100 -> finishes at 45 (on-time!).
    //   C: [0, 10], C->B1: [10, 15) del=15, B1: [15, 30], B1->J: [30, 35) del=35,
    //   J: [35, 45].
    {
        DAG dag = BuildSimpleIfElse(1, 100);
        FIFOScheduler cpu;
        FIFONetworkScheduler net;
        SimulationEngine engine(2, cpu, 1'000'000, net, 1);
        engine.add_dag(dag, BranchOutcomeMap{{1, 1}});
        const SimulationResult res = engine.run();

        EXPECT_TRUE(res.all_tasks_completed);
        EXPECT_EQ(res.makespan_us, 45);
        EXPECT_EQ(res.task_records.at({1, 2}).state, TaskState::Pruned);
        EXPECT_EQ(res.task_records.at({1, 3}).state, TaskState::Completed);
        EXPECT_EQ(res.task_records.at({1, 4}).start_us, 35);
        EXPECT_EQ(res.task_records.at({1, 4}).finish_us, 45);
        EXPECT_EQ(res.cpu_history.size(), 3u);
        EXPECT_EQ(res.network_history.size(), 2u);
        EXPECT_EQ(res.network_metrics.total_transmitted_bits, 10);
        EXPECT_FALSE(res.job_records.at(1).missed_deadline);
        EXPECT_EQ(res.job_records.at(1).tardiness_us, 0);
    }
}

TEST(ConditionalExecutionTest, HybridAndOrJoinWaitsForBothMandatoryAndActiveBranch) {
    // Entry 1 forks to mandatory task M(60) AND branch node C(10).
    // C picks B0(10) or B1(15); J(5) has:
    //   - mandatory AND-edge from M (delivers at 10 + 60 = 70)
    //   - OR-group bound to C from {B0, B1} (delivers at 10+10+10=30 for X_C=0)
    // J must wait until t = 70 for mandatory M even though B0 arrived at 30!
    DAG dag(1, 0, 100);
    dag.add_task(1, 10);
    dag.add_task(2, 60);                       // Mandatory path (M)
    dag.add_branch_task(3, 10, 2);             // Branch node (C)
    dag.add_task(4, 10, When(3, 0));           // B0
    dag.add_task(5, 15, When(3, 1));           // B1
    dag.add_task(6, 5);                        // Hybrid AND + OR join (J)

    dag.add_edge(1, 2, 0, 0);
    dag.add_edge(1, 3, 0, 0);
    dag.add_edge(2, 6, 0, 0);                  // Mandatory AND-edge
    dag.add_edge(3, 4, 0, 0, When(3, 0));
    dag.add_edge(3, 5, 0, 0, When(3, 1));
    dag.add_edge(4, 6, 0, 0, When(3, 0), 3);   // OR-group C
    dag.add_edge(5, 6, 0, 0, When(3, 1), 3);   // OR-group C

    GlobalEDFScheduler cpu;
    FIFONetworkScheduler net;
    SimulationEngine engine(2, cpu, 1'000'000, net, 1);
    engine.add_dag(dag, BranchOutcomeMap{{3, 0}});
    const SimulationResult res = engine.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_EQ(res.task_records.at({1, 4}).finish_us, 30);
    EXPECT_EQ(res.task_records.at({1, 5}).state, TaskState::Pruned);
    EXPECT_EQ(res.task_records.at({1, 2}).finish_us, 70);
    EXPECT_EQ(res.task_records.at({1, 6}).ready_time_us, 70);
    EXPECT_EQ(res.task_records.at({1, 6}).start_us, 70);
    EXPECT_EQ(res.task_records.at({1, 6}).finish_us, 75);
}

TEST(ConditionalExecutionTest, NestedConditionalBranchesOuterPrunesInnerSubgraph) {
    // Outer branch 1 -> {0: inner branch 2 -> {0: task 3, 1: task 4} -> OR-join 5,
    //                    1: task 6} -> outer OR-join 7.
    DAG dag(1, 0, 200);
    dag.add_branch_task(1, 10, 2);
    dag.add_branch_task(2, 10, 2, When(1, 0));
    dag.add_task(3, 20, WhenBoth(1, 0, 2, 0));
    dag.add_task(4, 30, WhenBoth(1, 0, 2, 1));
    dag.add_task(5, 10, When(1, 0));
    dag.add_task(6, 15, When(1, 1));
    dag.add_task(7, 5);

    dag.add_edge(1, 2, 0, 0, When(1, 0));
    dag.add_edge(2, 3, 0, 0, WhenBoth(1, 0, 2, 0));
    dag.add_edge(2, 4, 0, 0, WhenBoth(1, 0, 2, 1));
    dag.add_edge(3, 5, 0, 0, WhenBoth(1, 0, 2, 0), 2);
    dag.add_edge(4, 5, 0, 0, WhenBoth(1, 0, 2, 1), 2);
    dag.add_edge(5, 7, 0, 0, When(1, 0), 1);
    dag.add_edge(1, 6, 0, 0, When(1, 1));
    dag.add_edge(6, 7, 0, 0, When(1, 1), 1);

    // Case A: Outer selects 1 -> inner branch 2 and all of 2,3,4,5 are pruned!
    {
        FIFOScheduler cpu;
        FIFONetworkScheduler net;
        SimulationEngine engine(2, cpu, 1'000'000, net, 1);
        engine.add_dag(dag, BranchOutcomeMap{{1, 1}, {2, 0}});
        const SimulationResult res = engine.run();

        EXPECT_TRUE(res.all_tasks_completed);
        EXPECT_EQ(res.task_records.at({1, 2}).state, TaskState::Pruned);
        EXPECT_EQ(res.task_records.at({1, 3}).state, TaskState::Pruned);
        EXPECT_EQ(res.task_records.at({1, 4}).state, TaskState::Pruned);
        EXPECT_EQ(res.task_records.at({1, 5}).state, TaskState::Pruned);
        EXPECT_EQ(res.task_records.at({1, 6}).state, TaskState::Completed);
        EXPECT_EQ(res.task_records.at({1, 7}).start_us, 25);
        EXPECT_EQ(res.task_records.at({1, 7}).finish_us, 30);
        EXPECT_EQ(res.branch_resolutions.size(), 1u);  // Only branch 1 resolved.
    }

    // Case B: Outer selects 0, inner selects 1 -> tasks 3 and 6 pruned, 1->2->4->5->7 runs.
    {
        FIFOScheduler cpu;
        FIFONetworkScheduler net;
        SimulationEngine engine(2, cpu, 1'000'000, net, 1);
        engine.add_dag(dag, BranchOutcomeMap{{1, 0}, {2, 1}});
        const SimulationResult res = engine.run();

        EXPECT_TRUE(res.all_tasks_completed);
        EXPECT_EQ(res.task_records.at({1, 3}).state, TaskState::Pruned);
        EXPECT_EQ(res.task_records.at({1, 6}).state, TaskState::Pruned);
        EXPECT_EQ(res.task_records.at({1, 4}).state, TaskState::Completed);
        EXPECT_EQ(res.task_records.at({1, 5}).state, TaskState::Completed);
        EXPECT_EQ(res.task_records.at({1, 7}).start_us, 60);
        EXPECT_EQ(res.task_records.at({1, 7}).finish_us, 65);
        EXPECT_EQ(res.branch_resolutions.size(), 2u);
    }
}

TEST(ConditionalExecutionTest, CorrelatedParallelBranchDefersOutgoingEdgesUntilResolved) {
    // Entry A(10) forks to:
    //   X(10)  (finishes at t=20 BEFORE C1 finishes at t=50!)
    //   C1(40) (branch node, resolves X_C1 = 1 [Light] at t=50)
    // X has correlated guarded outgoing edges to H(100) [X_C1=0] and L(20) [X_C1=1],
    // merging at OR-join J(10).
    // When X finishes at t=20, (X,H) and (X,L) must be deferred.
    // When C1 resolves X_C1=1 at t=50: (X,H) and H are pruned; (X,L) emits at t=50!
    DAG dag(1, 0, 200);
    dag.add_task(1, 10);                        // A
    dag.add_task(2, 10);                        // X
    dag.add_branch_task(3, 40, 2);              // C1
    dag.add_task(4, 100, When(3, 0));           // H (heavy)
    dag.add_task(5, 20, When(3, 1));            // L (light)
    dag.add_task(6, 10);                        // OR-join J

    dag.add_edge(1, 2, 0, 0);
    dag.add_edge(1, 3, 0, 0);
    dag.add_edge(2, 4, 50, 0, When(3, 0));      // Deferred at t=20, pruned at t=50.
    dag.add_edge(2, 5, 10, 0, When(3, 1));      // Deferred at t=20, emitted at t=50.
    dag.add_edge(4, 6, 0, 0, When(3, 0), 3);
    dag.add_edge(5, 6, 0, 0, When(3, 1), 3);

    FIFOScheduler cpu;
    FIFONetworkScheduler net;
    SimulationEngine engine(2, cpu, 1'000'000, net, 1);
    engine.add_dag(dag, BranchOutcomeMap{{3, 1}});
    const SimulationResult res = engine.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);
    EXPECT_TRUE(res.no_network_overlaps);

    EXPECT_EQ(res.task_records.at({1, 2}).finish_us, 20);
    EXPECT_EQ(res.task_records.at({1, 3}).finish_us, 50);
    EXPECT_EQ(res.task_records.at({1, 4}).state, TaskState::Pruned);
    EXPECT_TRUE(res.message_records.at(MessageKey{1, 2, 4}).pruned);
    EXPECT_EQ(res.message_records.at(MessageKey{1, 2, 5}).tx_start_us, 50);
    EXPECT_EQ(res.message_records.at(MessageKey{1, 2, 5}).delivery_us, 60);
    EXPECT_EQ(res.task_records.at({1, 5}).start_us, 60);
    EXPECT_EQ(res.task_records.at({1, 5}).finish_us, 80);
    EXPECT_EQ(res.task_records.at({1, 6}).start_us, 80);
    EXPECT_EQ(res.task_records.at({1, 6}).finish_us, 90);
    EXPECT_EQ(res.network_metrics.total_transmitted_bits, 10);
}

TEST(ConditionalExecutionTest, PreSampledOutcomesEnsurePairedSeedFairnessAndDeterminism) {
    DAG dag = BuildSimpleIfElse(1, 200);
    const BranchOutcomeMap outcomes_a = sample_branch_outcomes(dag, 42);
    const BranchOutcomeMap outcomes_b = sample_branch_outcomes(dag, 42);
    ASSERT_EQ(outcomes_a, outcomes_b);

    FIFOScheduler fifo;
    GlobalEDFScheduler edf;
    FIFONetworkScheduler net_a, net_b;
    SimulationEngine eng_fifo(2, fifo, 1'000'000, net_a, 1);
    SimulationEngine eng_edf(2, edf, 1'000'000, net_b, 1);
    eng_fifo.add_dag(dag, outcomes_a);
    eng_edf.add_dag(dag, outcomes_b);

    const SimulationResult r_fifo = eng_fifo.run();
    const SimulationResult r_edf = eng_edf.run();

    ASSERT_EQ(r_fifo.branch_resolutions.size(), 1u);
    ASSERT_EQ(r_edf.branch_resolutions.size(), 1u);
    EXPECT_EQ(r_fifo.branch_resolutions[0].outcome, r_edf.branch_resolutions[0].outcome);
    EXPECT_EQ(r_fifo.makespan_us, r_edf.makespan_us);
    EXPECT_EQ(r_fifo.job_records.at(1).pruned_tasks, r_edf.job_records.at(1).pruned_tasks);
}

}  // namespace
