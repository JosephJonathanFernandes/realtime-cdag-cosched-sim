#include <gtest/gtest.h>

#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

#include "sim/cpu_manager.hpp"
#include "sim/cpu_scheduler.hpp"
#include "sim/dag.hpp"
#include "sim/simulation_engine.hpp"

namespace {

using sim::CPUResourceManager;
using sim::DAG;
using sim::EventType;
using sim::FIFOScheduler;
using sim::SimulationEngine;
using sim::SimulationResult;
using sim::TaskState;

void VerifyPrecedenceAndCompletion(const DAG& dag, const SimulationResult& res) {
    for (const auto& t : dag.tasks()) {
        const auto key = std::make_pair(dag.job_id(), t.id);
        const auto it = res.task_records.find(key);
        ASSERT_NE(it, res.task_records.end());
        EXPECT_EQ(it->second.state, TaskState::Completed);
        EXPECT_GE(it->second.start_us, dag.release_time_us());
        EXPECT_EQ(it->second.finish_us - it->second.start_us, t.exec_time_us);
    }
    for (const auto& e : dag.edges()) {
        const auto& src = res.task_records.at({dag.job_id(), e.src});
        const auto& dst = res.task_records.at({dag.job_id(), e.dst});
        EXPECT_LE(src.finish_us, dst.start_us)
            << "Precedence violated for edge " << e.src << " -> " << e.dst;
    }
}

// ============================================================================
// Graph Validation Tests
// ============================================================================

TEST(DAGValidationTest, RejectsEmptyDAG) {
    DAG dag(1, 0);
    EXPECT_FALSE(dag.validate().ok);
}

TEST(DAGValidationTest, RejectsDuplicateTaskIDs) {
    DAG dag(1, 0);
    dag.add_task(10, 50);
    dag.add_task(10, 60);
    EXPECT_FALSE(dag.validate().ok);
}

TEST(DAGValidationTest, RejectsZeroAndNegativeExecTime) {
    DAG zero_dag(1, 0);
    zero_dag.add_task(1, 0);
    EXPECT_FALSE(zero_dag.validate().ok);

    DAG neg_dag(2, 0);
    neg_dag.add_task(1, -25);
    EXPECT_FALSE(neg_dag.validate().ok);
}

TEST(DAGValidationTest, RejectsNegativeReleaseTime) {
    DAG dag(1, -1);
    dag.add_task(1, 10);
    EXPECT_FALSE(dag.validate().ok);
}

TEST(DAGValidationTest, RejectsInvalidEndpointsAndSelfLoop) {
    DAG missing_src(1, 0);
    missing_src.add_task(1, 10);
    EXPECT_THROW(missing_src.add_edge(99, 1), std::invalid_argument);
    EXPECT_TRUE(missing_src.edges().empty());

    DAG missing_dst(2, 0);
    missing_dst.add_task(1, 10);
    EXPECT_THROW(missing_dst.add_edge(1, 99), std::invalid_argument);
    EXPECT_TRUE(missing_dst.edges().empty());

    DAG self_loop(3, 0);
    self_loop.add_task(1, 10);
    self_loop.add_edge(1, 1);
    EXPECT_FALSE(self_loop.validate().ok);
}

TEST(DAGValidationTest, RejectsEdgeBeforeTasksAdded) {
    // Regression test for review bug: edges added before tasks must be rejected
    // immediately rather than leaving stale adjacency/in-degree indexes.
    DAG dag(1, 0);
    EXPECT_THROW(dag.add_edge(1, 2), std::invalid_argument);
    EXPECT_THROW(dag.add_edge(2, 1), std::invalid_argument);
    EXPECT_TRUE(dag.edges().empty());

    // Subsequent task additions remain clean and consistent with empty edge list.
    dag.add_task(1, 10);
    dag.add_task(2, 20);
    EXPECT_TRUE(dag.validate().ok);
    EXPECT_EQ(dag.in_degree(1), 0u);
    EXPECT_EQ(dag.in_degree(2), 0u);
    EXPECT_TRUE(dag.successors(1).empty());
    EXPECT_TRUE(dag.successors(2).empty());
}

TEST(DAGValidationTest, RejectsTwoNodeCycle) {
    DAG dag(1, 0);
    dag.add_task(1, 10);
    dag.add_task(2, 10);
    dag.add_edge(1, 2);
    dag.add_edge(2, 1);
    EXPECT_FALSE(dag.validate().ok);

    FIFOScheduler sched;
    SimulationEngine engine(2, sched);
    EXPECT_THROW(engine.add_dag(dag), std::invalid_argument);
}

TEST(DAGValidationTest, InDegreeAndSuccessorsConsistent) {
    DAG dag(1, 0);
    dag.add_task(1, 10);
    dag.add_task(2, 20);
    dag.add_task(3, 30);
    dag.add_task(4, 40);
    dag.add_edge(1, 2);
    dag.add_edge(1, 3);
    dag.add_edge(2, 4);
    dag.add_edge(3, 4);

    ASSERT_TRUE(dag.validate().ok);
    EXPECT_EQ(dag.in_degree(1), 0u);
    EXPECT_EQ(dag.in_degree(2), 1u);
    EXPECT_EQ(dag.in_degree(3), 1u);
    EXPECT_EQ(dag.in_degree(4), 2u);

    const std::vector<sim::TaskId> succ1 = {2, 3};
    const std::vector<sim::TaskId> succ2 = {4};
    const std::vector<sim::TaskId> succ3 = {4};
    EXPECT_EQ(dag.successors(1), succ1);
    EXPECT_EQ(dag.successors(2), succ2);
    EXPECT_EQ(dag.successors(3), succ3);
    EXPECT_TRUE(dag.successors(4).empty());
}

TEST(DAGValidationTest, RejectsDuplicateEdge) {
    DAG dag(1, 0);
    dag.add_task(1, 10);
    dag.add_task(2, 20);
    dag.add_edge(1, 2);
    dag.add_edge(1, 2);
    EXPECT_FALSE(dag.validate().ok);
}

TEST(DAGValidationTest, RejectsCycle) {
    DAG dag(1, 0);
    dag.add_task(1, 10);
    dag.add_task(2, 20);
    dag.add_task(3, 30);
    dag.add_edge(1, 2);
    dag.add_edge(2, 3);
    dag.add_edge(3, 1);
    EXPECT_FALSE(dag.validate().ok);
    EXPECT_THROW(dag.topological_order(), std::invalid_argument);
}

TEST(DAGValidationTest, AcceptsValidDiamondAndTopologicalOrder) {
    DAG dag(1, 0);
    dag.add_task(1, 50);
    dag.add_task(2, 100);
    dag.add_task(3, 40);
    dag.add_task(4, 30);
    dag.add_edge(1, 2);
    dag.add_edge(1, 3);
    dag.add_edge(2, 4);
    dag.add_edge(3, 4);

    EXPECT_TRUE(dag.validate().ok);
    const std::vector<sim::TaskId> expected = {1, 2, 3, 4};
    EXPECT_EQ(dag.topological_order(), expected);
}

TEST(EngineValidationTest, RejectsZeroCoresInvalidDAGAndDuplicateJobId) {
    FIFOScheduler sched;
    EXPECT_THROW(SimulationEngine(0, sched), std::invalid_argument);
    EXPECT_THROW(CPUResourceManager(0), std::invalid_argument);

    SimulationEngine engine(2, sched);
    DAG bad(1, 0);
    bad.add_task(1, 0);
    EXPECT_THROW(engine.add_dag(bad), std::invalid_argument);

    DAG good(1, 0);
    good.add_task(1, 10);
    engine.add_dag(good);
    EXPECT_THROW(engine.add_dag(good), std::invalid_argument);
}

// ============================================================================
// Hand-Calculated Exact Timestamp Tests
// ============================================================================

TEST(SimulationTest, LinearChainSingleCoreExactTimestamps) {
    // A(50) -> B(30) -> C(20), release = 10 us
    // Expected: A [10, 60], B [60, 90], C [90, 110], makespan = 110
    DAG dag(1, 10);
    dag.add_task(1, 50);
    dag.add_task(2, 30);
    dag.add_task(3, 20);
    dag.add_edge(1, 2);
    dag.add_edge(2, 3);

    FIFOScheduler sched;
    SimulationEngine engine(1, sched);
    engine.add_dag(dag);
    const SimulationResult res = engine.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);
    EXPECT_EQ(res.makespan_us, 110);

    EXPECT_EQ(res.task_records.at({1, 1}).start_us, 10);
    EXPECT_EQ(res.task_records.at({1, 1}).finish_us, 60);
    EXPECT_EQ(res.task_records.at({1, 2}).start_us, 60);
    EXPECT_EQ(res.task_records.at({1, 2}).finish_us, 90);
    EXPECT_EQ(res.task_records.at({1, 3}).start_us, 90);
    EXPECT_EQ(res.task_records.at({1, 3}).finish_us, 110);
    VerifyPrecedenceAndCompletion(dag, res);
}

TEST(SimulationTest, DiamondForkJoinTwoCoresExactTimestamps) {
    // A(50) -> B(100), C(40) -> D(30), release = 0 us, 2 cores
    // Expected:
    //   A [0, 50] on core 0
    //   B [50, 150] on core 0, C [50, 90] on core 1
    //   D [150, 180] on core 0 (waits for both B and C)
    DAG dag(1, 0);
    dag.add_task(1, 50);
    dag.add_task(2, 100);
    dag.add_task(3, 40);
    dag.add_task(4, 30);
    dag.add_edge(1, 2);
    dag.add_edge(1, 3);
    dag.add_edge(2, 4);
    dag.add_edge(3, 4);

    FIFOScheduler sched;
    SimulationEngine engine(2, sched);
    engine.add_dag(dag);
    const SimulationResult res = engine.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);
    EXPECT_EQ(res.makespan_us, 180);

    EXPECT_EQ(res.task_records.at({1, 1}).start_us, 0);
    EXPECT_EQ(res.task_records.at({1, 1}).finish_us, 50);
    EXPECT_EQ(res.task_records.at({1, 1}).core_id, 0u);

    EXPECT_EQ(res.task_records.at({1, 2}).start_us, 50);
    EXPECT_EQ(res.task_records.at({1, 2}).finish_us, 150);
    EXPECT_EQ(res.task_records.at({1, 2}).core_id, 0u);

    EXPECT_EQ(res.task_records.at({1, 3}).start_us, 50);
    EXPECT_EQ(res.task_records.at({1, 3}).finish_us, 90);
    EXPECT_EQ(res.task_records.at({1, 3}).core_id, 1u);

    EXPECT_EQ(res.task_records.at({1, 4}).start_us, 150);
    EXPECT_EQ(res.task_records.at({1, 4}).finish_us, 180);
    EXPECT_EQ(res.task_records.at({1, 4}).core_id, 0u);
    VerifyPrecedenceAndCompletion(dag, res);
}

TEST(SimulationTest, DiamondForkJoinSingleCoreExactTimestamps) {
    // Same diamond on 1 core with FIFO (successors sorted ascending: B before C)
    // Expected: A [0, 50], B [50, 150], C [150, 190], D [190, 220]
    DAG dag(1, 0);
    dag.add_task(1, 50);
    dag.add_task(2, 100);
    dag.add_task(3, 40);
    dag.add_task(4, 30);
    dag.add_edge(1, 2);
    dag.add_edge(1, 3);
    dag.add_edge(2, 4);
    dag.add_edge(3, 4);

    FIFOScheduler sched;
    SimulationEngine engine(1, sched);
    engine.add_dag(dag);
    const SimulationResult res = engine.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);
    EXPECT_EQ(res.makespan_us, 220);

    EXPECT_EQ(res.task_records.at({1, 2}).start_us, 50);
    EXPECT_EQ(res.task_records.at({1, 2}).finish_us, 150);
    EXPECT_EQ(res.task_records.at({1, 3}).start_us, 150);
    EXPECT_EQ(res.task_records.at({1, 3}).finish_us, 190);
    EXPECT_EQ(res.task_records.at({1, 4}).start_us, 190);
    EXPECT_EQ(res.task_records.at({1, 4}).finish_us, 220);
    VerifyPrecedenceAndCompletion(dag, res);
}

TEST(SimulationTest, ThreeWayParallelContentionOnTwoCores) {
    // Entry tasks 1(60), 2(40), 3(50) all released at 0 on 2 cores.
    // Expected:
    //   1 [0, 60] on core 0
    //   2 [0, 40] on core 1
    //   3 [40, 90] on core 1
    DAG dag(1, 0);
    dag.add_task(1, 60);
    dag.add_task(2, 40);
    dag.add_task(3, 50);

    FIFOScheduler sched;
    SimulationEngine engine(2, sched);
    engine.add_dag(dag);
    const SimulationResult res = engine.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);
    EXPECT_EQ(res.makespan_us, 90);

    EXPECT_EQ(res.task_records.at({1, 1}).start_us, 0);
    EXPECT_EQ(res.task_records.at({1, 1}).finish_us, 60);
    EXPECT_EQ(res.task_records.at({1, 1}).core_id, 0u);

    EXPECT_EQ(res.task_records.at({1, 2}).start_us, 0);
    EXPECT_EQ(res.task_records.at({1, 2}).finish_us, 40);
    EXPECT_EQ(res.task_records.at({1, 2}).core_id, 1u);

    EXPECT_EQ(res.task_records.at({1, 3}).start_us, 40);
    EXPECT_EQ(res.task_records.at({1, 3}).finish_us, 90);
    EXPECT_EQ(res.task_records.at({1, 3}).core_id, 1u);
}

// ============================================================================
// Same-Timestamp Two-Phase Drain Test
// ============================================================================

TEST(SimulationTest, SameTimestampJobReleaseAndTaskCompleteDrainBeforeDispatch) {
    // Job 1: Task 1(50) -> Task 2(20), released at 0 us.
    // Job 2: Task 1(30), released at 50 us.
    // At t = 50, BOTH JobRelease(job=2) and TaskComplete(job=1, task=1) occur.
    // Phase 1 must drain JobRelease (rank 1) BEFORE TaskComplete (rank 2):
    //   - Job 2's task 1 is enqueued first.
    //   - Job 1's task 2 is enqueued second.
    // Phase 2 then runs once at t = 50 on 1 core and dispatches (job=2, task=1) first!
    DAG j1(1, 0);
    j1.add_task(1, 50);
    j1.add_task(2, 20);
    j1.add_edge(1, 2);

    DAG j2(2, 50);
    j2.add_task(1, 30);

    FIFOScheduler sched;
    SimulationEngine engine(1, sched);
    engine.add_dag(j1);
    engine.add_dag(j2);
    const SimulationResult res = engine.run();

    ASSERT_EQ(res.dispatch_snapshots.size(), 3u);
    EXPECT_EQ(res.dispatch_snapshots[1].timestamp_us, 50);
    EXPECT_EQ(res.dispatch_snapshots[1].drained_event_count, 2u);
    ASSERT_EQ(res.dispatch_snapshots[1].dispatched_tasks.size(), 1u);
    EXPECT_EQ(res.dispatch_snapshots[1].dispatched_tasks[0], std::make_pair(2u, 1u));

    // Confirm exact processed event ordering at t = 50.
    ASSERT_GE(res.processed_events.size(), 3u);
    EXPECT_EQ(res.processed_events[1].timestamp_us, 50);
    EXPECT_EQ(res.processed_events[1].type, EventType::JobRelease);
    EXPECT_EQ(res.processed_events[1].job_id, 2u);
    EXPECT_EQ(res.processed_events[2].timestamp_us, 50);
    EXPECT_EQ(res.processed_events[2].type, EventType::TaskComplete);
    EXPECT_EQ(res.processed_events[2].job_id, 1u);

    EXPECT_EQ(res.task_records.at({2, 1}).start_us, 50);
    EXPECT_EQ(res.task_records.at({2, 1}).finish_us, 80);
    EXPECT_EQ(res.task_records.at({1, 2}).start_us, 80);
    EXPECT_EQ(res.task_records.at({1, 2}).finish_us, 100);
    EXPECT_EQ(res.makespan_us, 100);
    EXPECT_TRUE(res.no_cpu_overlaps);
}

// ============================================================================
// Multi-DAG Exclusivity, Single Execution & Determinism Tests
// ============================================================================

TEST(SimulationTest, MultiDAGExclusivityAndSingleExecution) {
    DAG j1(1, 0);
    j1.add_task(1, 30);
    j1.add_task(2, 40);
    j1.add_task(3, 50);
    j1.add_task(4, 20);
    j1.add_edge(1, 2);
    j1.add_edge(1, 3);
    j1.add_edge(2, 4);
    j1.add_edge(3, 4);

    DAG j2(2, 10);
    j2.add_task(1, 25);
    j2.add_task(2, 35);
    j2.add_task(3, 15);
    j2.add_edge(1, 2);
    j2.add_edge(2, 3);

    DAG j3(3, 20);
    j3.add_task(1, 20);
    j3.add_task(2, 20);
    j3.add_task(3, 10);
    j3.add_edge(1, 3);
    j3.add_edge(2, 3);

    FIFOScheduler sched;
    SimulationEngine engine(2, sched);
    engine.add_dag(j1);
    engine.add_dag(j2);
    engine.add_dag(j3);
    const SimulationResult res = engine.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);
    EXPECT_EQ(res.cpu_history.size(), 10u);  // 4 + 3 + 3 tasks, each executed once.
    VerifyPrecedenceAndCompletion(j1, res);
    VerifyPrecedenceAndCompletion(j2, res);
    VerifyPrecedenceAndCompletion(j3, res);
}

TEST(SimulationTest, DeterministicRepeatedRuns) {
    DAG j1(1, 0);
    j1.add_task(1, 30);
    j1.add_task(2, 70);
    j1.add_task(3, 40);
    j1.add_task(4, 20);
    j1.add_edge(1, 2);
    j1.add_edge(1, 3);
    j1.add_edge(2, 4);
    j1.add_edge(3, 4);

    DAG j2(2, 15);
    j2.add_task(1, 50);
    j2.add_task(2, 25);
    j2.add_edge(1, 2);

    FIFOScheduler sched_a;
    SimulationEngine eng_a(2, sched_a);
    eng_a.add_dag(j1);
    eng_a.add_dag(j2);
    const SimulationResult res_a = eng_a.run();

    FIFOScheduler sched_b;
    SimulationEngine eng_b(2, sched_b);
    eng_b.add_dag(j1);
    eng_b.add_dag(j2);
    const SimulationResult res_b = eng_b.run();

    EXPECT_EQ(res_a.makespan_us, res_b.makespan_us);
    ASSERT_EQ(res_a.cpu_history.size(), res_b.cpu_history.size());
    for (std::size_t i = 0; i < res_a.cpu_history.size(); ++i) {
        const auto& a = res_a.cpu_history[i];
        const auto& b = res_b.cpu_history[i];
        EXPECT_EQ(a.core_id, b.core_id);
        EXPECT_EQ(a.job_id, b.job_id);
        EXPECT_EQ(a.task_id, b.task_id);
        EXPECT_EQ(a.start_us, b.start_us);
        EXPECT_EQ(a.end_us, b.end_us);
    }
}

TEST(SimulationTest, ThrowsOnTimestampOverflow) {
    constexpr sim::TimeUs kMax = std::numeric_limits<sim::TimeUs>::max();
    DAG dag(1, kMax - 10);
    dag.add_task(1, 20);  // (kMax - 10) + 20 overflows int64_t.

    FIFOScheduler sched;
    SimulationEngine engine(1, sched);
    engine.add_dag(dag);
    EXPECT_THROW(engine.run(), std::overflow_error);
}

TEST(SimulationTest, AllowsExactMaxTimestampBoundary) {
    constexpr sim::TimeUs kMax = std::numeric_limits<sim::TimeUs>::max();
    DAG dag(1, kMax - 10);
    dag.add_task(1, 10);  // (kMax - 10) + 10 == kMax (no overflow).

    FIFOScheduler sched;
    SimulationEngine engine(1, sched);
    engine.add_dag(dag);
    const SimulationResult res = engine.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);
    EXPECT_EQ(res.task_records.at({1, 1}).start_us, kMax - 10);
    EXPECT_EQ(res.task_records.at({1, 1}).finish_us, kMax);
    EXPECT_EQ(res.makespan_us, kMax);
}

TEST(CPUResourceManagerTest, DetectsOverlapAttempt) {
    CPUResourceManager cpu(1);
    cpu.assign(0, 1, 1, 10, 50);
    cpu.release(0, 1, 1, 50);
    EXPECT_THROW(cpu.assign(0, 1, 2, 40, 60), std::logic_error);
}

TEST(CPUResourceManagerTest, RejectsReleaseOfIdleCore) {
    CPUResourceManager cpu(1);
    EXPECT_THROW(cpu.release(0, 1, 1, 10), std::logic_error);
}

TEST(CPUResourceManagerTest, RejectsReleaseAtIncorrectTimestamp) {
    CPUResourceManager cpu(1);
    cpu.assign(0, 1, 1, 10, 50);
    EXPECT_THROW(cpu.release(0, 1, 1, 49), std::logic_error);
    EXPECT_THROW(cpu.release(0, 1, 1, 51), std::logic_error);
    EXPECT_NO_THROW(cpu.release(0, 1, 1, 50));
}

TEST(CPUResourceManagerTest, RejectsReleaseWithWrongOwnership) {
    CPUResourceManager cpu(1);
    cpu.assign(0, 7, 42, 10, 50);
    EXPECT_THROW(cpu.release(0, 8, 42, 50), std::logic_error);  // Wrong job_id.
    EXPECT_THROW(cpu.release(0, 7, 99, 50), std::logic_error);  // Wrong task_id.
    EXPECT_NO_THROW(cpu.release(0, 7, 42, 50));
}

TEST(CPUResourceManagerTest, RejectsAssignToInvalidCoreAndBusyCore) {
    CPUResourceManager cpu(2);
    EXPECT_THROW(cpu.assign(2, 1, 1, 0, 10), std::invalid_argument);
    cpu.assign(0, 1, 1, 0, 50);
    EXPECT_THROW(cpu.assign(0, 1, 2, 10, 60), std::logic_error);
}

TEST(CPUResourceManagerTest, AllowsBackToBackIntervals) {
    CPUResourceManager cpu(1);
    cpu.assign(0, 1, 1, 0, 50);
    cpu.release(0, 1, 1, 50);
    cpu.assign(0, 1, 2, 50, 90);
    cpu.release(0, 1, 2, 90);
    EXPECT_TRUE(cpu.verify_no_overlaps());
    EXPECT_EQ(cpu.history().size(), 2u);
}

}  // namespace
