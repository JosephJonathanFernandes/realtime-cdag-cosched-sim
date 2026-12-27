#include <gtest/gtest.h>

#include <limits>
#include <stdexcept>

#include "sim/cpu_scheduler.hpp"
#include "sim/dag.hpp"
#include "sim/edf_scheduler.hpp"
#include "sim/network_manager.hpp"
#include "sim/network_scheduler.hpp"
#include "sim/simulation_engine.hpp"

namespace {

using sim::Bits;
using sim::BitsPerSec;
using sim::compute_serialization_time_us;
using sim::DAG;
using sim::EventType;
using sim::FIFONetworkScheduler;
using sim::FIFOScheduler;
using sim::GlobalEDFScheduler;
using sim::MessageKey;
using sim::NetworkResourceManager;
using sim::SimulationEngine;
using sim::SimulationResult;
using sim::TaskState;
using sim::TimeUs;

// ============================================================================
// Serialization Math, Bandwidth Validation & Overflow Tests
// ============================================================================

TEST(NetworkMathTest, RejectsInvalidBandwidthAndNegativeMessageSize) {
    EXPECT_THROW(compute_serialization_time_us(100, 0), std::invalid_argument);
    EXPECT_THROW(compute_serialization_time_us(100, -1000), std::invalid_argument);
    EXPECT_THROW(compute_serialization_time_us(-1, 1'000'000), std::invalid_argument);

    EXPECT_THROW(NetworkResourceManager(0, 1'000'000), std::invalid_argument);
    EXPECT_THROW(NetworkResourceManager(1, 0), std::invalid_argument);
    EXPECT_THROW(NetworkResourceManager(1, -500), std::invalid_argument);

    FIFOScheduler cpu_sched;
    FIFONetworkScheduler net_sched;
    EXPECT_THROW(SimulationEngine(1, cpu_sched, 0, net_sched, 1), std::invalid_argument);
    EXPECT_THROW(SimulationEngine(1, cpu_sched, -10, net_sched, 1), std::invalid_argument);
    EXPECT_THROW(SimulationEngine(1, cpu_sched, 1'000'000, net_sched, 0),
                 std::invalid_argument);
}

TEST(NetworkMathTest, ExactAndCeilingSerializationTime) {
    EXPECT_EQ(compute_serialization_time_us(0, 1'000'000), 0);
    // 100 bits at 1 Mbps = 100 us exactly.
    EXPECT_EQ(compute_serialization_time_us(100, 1'000'000), 100);
    // 1 bit at 1 Mbps = 1 us exact.
    EXPECT_EQ(compute_serialization_time_us(1, 1'000'000), 1);
    // 101 bits at 2 Mbps -> 50.5 us -> ceil = 51 us.
    EXPECT_EQ(compute_serialization_time_us(101, 2'000'000), 51);
    // 1 bit at 10 Gbps -> 0.0001 us -> ceil = 1 us.
    EXPECT_EQ(compute_serialization_time_us(1, 10'000'000'000LL), 1);
    // Large B where r * 1'000'000 would overflow 64-bit multiplication directly.
    constexpr BitsPerSec kLargeB = std::numeric_limits<BitsPerSec>::max();
    EXPECT_EQ(compute_serialization_time_us(kLargeB - 1, kLargeB), 1'000'000);
    EXPECT_EQ(compute_serialization_time_us(kLargeB, kLargeB), 1'000'000);
}

TEST(NetworkMathTest, DetectsSerializationOverflow) {
    constexpr Bits kMax = std::numeric_limits<Bits>::max();
    EXPECT_THROW(compute_serialization_time_us(kMax, 1), std::overflow_error);
    // Exact boundary: q = INT64_MAX / 1'000'000 fits; q + 1 overflows.
    constexpr Bits kMaxWholeSec = std::numeric_limits<TimeUs>::max() / 1'000'000LL;
    EXPECT_NO_THROW(compute_serialization_time_us(kMaxWholeSec, 1));
    EXPECT_THROW(compute_serialization_time_us(kMaxWholeSec + 1, 1), std::overflow_error);
}

TEST(NetworkMathTest, DetectsDeliveryTimestampOverflowInEngine) {
    constexpr TimeUs kMax = std::numeric_limits<TimeUs>::max();
    DAG dag(1, kMax - 10, 10);
    dag.add_task(1, 5);
    dag.add_task(2, 1);
    dag.add_edge(1, 2, 10, 0);  // T1 finishes at kMax-5; T_ser = 10 -> overflows!

    FIFOScheduler cpu_sched;
    FIFONetworkScheduler net_sched;
    SimulationEngine engine(1, cpu_sched, 1'000'000, net_sched, 1);
    engine.add_dag(dag);
    EXPECT_THROW(engine.run(), std::overflow_error);
}

TEST(NetworkResourceManagerTest, OwnershipAndOverlapChecks) {
    NetworkResourceManager net(1, 1'000'000);
    EXPECT_THROW(net.release(0, 1, 1, 2, 10), std::logic_error);  // Idle channel.
    EXPECT_THROW(net.assign(1, 1, 1, 2, 0, 10, 15, 10), std::invalid_argument);
    EXPECT_THROW(net.assign(0, 1, 1, 2, 10, 10, 15, 10), std::invalid_argument);  // T_ser=0.
    EXPECT_THROW(net.assign(0, 1, 1, 2, 0, 10, 9, 10), std::invalid_argument);    // L<0.

    net.assign(0, 1, 2, 3, 0, 20, 50, 20);
    EXPECT_THROW(net.assign(0, 1, 2, 4, 10, 30, 30, 20), std::logic_error);       // Busy.
    EXPECT_THROW(net.release(0, 2, 2, 3, 20), std::logic_error);                  // Bad job.
    EXPECT_THROW(net.release(0, 1, 9, 3, 20), std::logic_error);                  // Bad src.
    EXPECT_THROW(net.release(0, 1, 2, 9, 20), std::logic_error);                  // Bad dst.
    EXPECT_THROW(net.release(0, 1, 2, 3, 19), std::logic_error);                  // Bad time.
    EXPECT_NO_THROW(net.release(0, 1, 2, 3, 20));                                 // Free at ser_end.

    // Overlap with prior serialization window rejected; back-to-back allowed.
    EXPECT_THROW(net.assign(0, 1, 2, 4, 15, 30, 30, 15), std::logic_error);
    EXPECT_NO_THROW(net.assign(0, 1, 2, 4, 20, 35, 45, 15));
    EXPECT_NO_THROW(net.release(0, 1, 2, 4, 35));
    EXPECT_TRUE(net.verify_no_overlaps());
    EXPECT_EQ(net.total_busy_time_us(), 35);
}

// ============================================================================
// Validation Integration Tests
// ============================================================================

TEST(NetworkValidationTest, RejectsNegativeEdgeParametersAndCPUOnlyNetworkEdges) {
    DAG neg_size(1, 0, 100);
    neg_size.add_task(1, 10);
    neg_size.add_task(2, 10);
    neg_size.add_edge(1, 2, -5, 0);
    EXPECT_FALSE(neg_size.validate().ok);

    DAG neg_lat(2, 0, 100);
    neg_lat.add_task(1, 10);
    neg_lat.add_task(2, 10);
    neg_lat.add_edge(1, 2, 10, -1);
    EXPECT_FALSE(neg_lat.validate().ok);

    DAG net_dag(3, 0, 100);
    net_dag.add_task(1, 10);
    net_dag.add_task(2, 10);
    net_dag.add_edge(1, 2, 10, 5);

    FIFOScheduler cpu_only_sched;
    SimulationEngine cpu_only(1, cpu_only_sched);
    EXPECT_THROW(cpu_only.add_dag(net_dag), std::invalid_argument);
}

// ============================================================================
// Exact Pipelined Transmission & Dependency Tests
// ============================================================================

TEST(NetworkSimulationTest, SingleMessageExactSerializationAndPropagation) {
    // B = 1'000'000 bps (1 bit/us).
    // T1(10) --[M=25 bits, L=40 us]--> T2(15), release=0, D=100.
    // Expected:
    //   T1: [0, 10]
    //   msg (1->2): tx_start=10, T_ser=25, ser_end=35, delivery=75, queue_wait=0
    //   T2: [75, 90] (on-time vs d=100)
    //   makespan=90, busy_time=25, util=25/90
    DAG dag(1, 0, 100);
    dag.add_task(1, 10);
    dag.add_task(2, 15);
    dag.add_edge(1, 2, 25, 40);

    FIFOScheduler cpu_sched;
    FIFONetworkScheduler net_sched;
    SimulationEngine engine(1, cpu_sched, 1'000'000, net_sched, 1);
    engine.add_dag(dag);
    const SimulationResult res = engine.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);
    EXPECT_TRUE(res.no_network_overlaps);
    EXPECT_EQ(res.makespan_us, 90);

    const auto& m = res.message_records.at(MessageKey{1, 1, 2});
    EXPECT_FALSE(m.bypassed_channel);
    EXPECT_TRUE(m.delivered);
    EXPECT_EQ(m.ready_time_us, 10);
    EXPECT_EQ(m.tx_start_us, 10);
    EXPECT_EQ(m.serialization_time_us, 25);
    EXPECT_EQ(m.ser_end_us, 35);
    EXPECT_EQ(m.delivery_us, 75);
    EXPECT_EQ(m.queue_wait_us, 0);

    EXPECT_EQ(res.task_records.at({1, 2}).start_us, 75);
    EXPECT_EQ(res.task_records.at({1, 2}).finish_us, 90);
    EXPECT_FALSE(res.job_records.at(1).missed_deadline);

    EXPECT_EQ(res.network_metrics.total_messages, 1u);
    EXPECT_EQ(res.network_metrics.channel_transmitted_messages, 1u);
    EXPECT_EQ(res.network_metrics.total_transmitted_bits, 25);
    EXPECT_EQ(res.network_metrics.network_busy_time_us, 25);
    EXPECT_NEAR(res.network_metrics.network_utilization, 25.0 / 90.0, 1e-12);
    EXPECT_DOUBLE_EQ(res.network_metrics.mean_queue_wait_us, 0.0);
}

TEST(NetworkSimulationTest, ChannelReusedDuringPropagationPipeline) {
    // B = 1'000'000 bps (1 bit/us), 1 channel, 2 cores.
    // T1(10) forks:
    //   1 -> 2: M=20 bits, L=100 us (T_ser=20, ser_end=30, delivery=130)
    //   1 -> 3: M=30 bits, L=10 us  (waits until channel frees at t=30!
    //                                tx_start=30, ser_end=60, delivery=70, wait=20)
    // Key pipelining proof: msg(1->3) starts at t=30 while msg(1->2) is STILL propagating
    // until t=130!
    DAG dag(1, 0, 200);
    dag.add_task(1, 10);
    dag.add_task(2, 5);
    dag.add_task(3, 5);
    dag.add_edge(1, 2, 20, 100);
    dag.add_edge(1, 3, 30, 10);

    FIFOScheduler cpu_sched;
    FIFONetworkScheduler net_sched;
    SimulationEngine engine(2, cpu_sched, 1'000'000, net_sched, 1);
    engine.add_dag(dag);
    const SimulationResult res = engine.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);
    EXPECT_TRUE(res.no_network_overlaps);

    const auto& m12 = res.message_records.at(MessageKey{1, 1, 2});
    const auto& m13 = res.message_records.at(MessageKey{1, 1, 3});
    EXPECT_EQ(m12.tx_start_us, 10);
    EXPECT_EQ(m12.ser_end_us, 30);
    EXPECT_EQ(m12.delivery_us, 130);
    EXPECT_EQ(m12.queue_wait_us, 0);

    EXPECT_EQ(m13.tx_start_us, 30);
    EXPECT_EQ(m13.ser_end_us, 60);
    EXPECT_EQ(m13.delivery_us, 70);
    EXPECT_EQ(m13.queue_wait_us, 20);

    EXPECT_EQ(res.task_records.at({1, 3}).start_us, 70);
    EXPECT_EQ(res.task_records.at({1, 2}).start_us, 130);
    EXPECT_EQ(res.makespan_us, 135);
    EXPECT_EQ(res.network_metrics.total_transmitted_bits, 50);
    EXPECT_EQ(res.network_metrics.network_busy_time_us, 50);
    EXPECT_DOUBLE_EQ(res.network_metrics.mean_queue_wait_us, 10.0);
}

TEST(NetworkSimulationTest, TwoJobsCompetingForSingleChannel) {
    // 2 cores, 1 channel, B = 1'000'000 bps.
    // Job 1: T1(10) --[M=40, L=5]--> T2(10)
    // Job 2: T1(10) --[M=30, L=5]--> T2(10)
    // Both T1s finish at t=10. Job 1's message enters FIFO queue first (job_id 1 < 2):
    //   msg(J1:1->2): [10, 50), delivered at 55 -> J1:T2 [55, 65]
    //   msg(J2:1->2): [50, 80), delivered at 85 -> J2:T2 [85, 95], wait=40
    DAG j1(1, 0, 100);
    j1.add_task(1, 10);
    j1.add_task(2, 10);
    j1.add_edge(1, 2, 40, 5);

    DAG j2(2, 0, 100);
    j2.add_task(1, 10);
    j2.add_task(2, 10);
    j2.add_edge(1, 2, 30, 5);

    FIFOScheduler cpu_sched;
    FIFONetworkScheduler net_sched;
    SimulationEngine engine(2, cpu_sched, 1'000'000, net_sched, 1);
    engine.add_dag(j1);
    engine.add_dag(j2);
    const SimulationResult res = engine.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);
    EXPECT_TRUE(res.no_network_overlaps);

    const auto& mj1 = res.message_records.at(MessageKey{1, 1, 2});
    const auto& mj2 = res.message_records.at(MessageKey{2, 1, 2});
    EXPECT_EQ(mj1.tx_start_us, 10);
    EXPECT_EQ(mj1.delivery_us, 55);
    EXPECT_EQ(mj1.queue_wait_us, 0);

    EXPECT_EQ(mj2.tx_start_us, 50);
    EXPECT_EQ(mj2.delivery_us, 85);
    EXPECT_EQ(mj2.queue_wait_us, 40);

    EXPECT_EQ(res.task_records.at({1, 2}).start_us, 55);
    EXPECT_EQ(res.task_records.at({2, 2}).start_us, 85);
    EXPECT_EQ(res.makespan_us, 95);
    EXPECT_EQ(res.network_metrics.total_transmitted_bits, 70);
    EXPECT_DOUBLE_EQ(res.network_metrics.mean_queue_wait_us, 20.0);
}

TEST(NetworkSimulationTest, ZeroSizeZeroLatencyDeliveredSameTimestampBeforeDispatch) {
    // M=0, L=0 edge bypasses channel and emits MsgDelivered at t=10,
    // which Phase 1 drains BEFORE Phase 2 dispatches T2 at t=10.
    DAG dag(1, 0, 100);
    dag.add_task(1, 10);
    dag.add_task(2, 20);
    dag.add_edge(1, 2, 0, 0);

    FIFOScheduler cpu_sched;
    FIFONetworkScheduler net_sched;
    SimulationEngine engine(1, cpu_sched, 1'000'000, net_sched, 1);
    engine.add_dag(dag);
    const SimulationResult res = engine.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_EQ(res.task_records.at({1, 2}).start_us, 10);
    EXPECT_EQ(res.task_records.at({1, 2}).finish_us, 30);
    EXPECT_EQ(res.makespan_us, 30);

    const auto& m = res.message_records.at(MessageKey{1, 1, 2});
    EXPECT_TRUE(m.bypassed_channel);
    EXPECT_TRUE(m.delivered);
    EXPECT_EQ(m.delivery_us, 10);
    EXPECT_EQ(res.network_metrics.total_messages, 1u);
    EXPECT_EQ(res.network_metrics.channel_transmitted_messages, 0u);
    EXPECT_EQ(res.network_metrics.network_busy_time_us, 0);
    EXPECT_TRUE(res.network_history.empty());

    // Confirm Phase 1 at t=10 drained both TaskComplete and MsgDelivered.
    ASSERT_EQ(res.dispatch_snapshots.size(), 2u);
    EXPECT_EQ(res.dispatch_snapshots[1].timestamp_us, 10);
    EXPECT_EQ(res.dispatch_snapshots[1].drained_event_count, 2u);
    EXPECT_EQ(res.processed_events[1].type, EventType::TaskComplete);
    EXPECT_EQ(res.processed_events[2].type, EventType::MsgDelivered);
}

TEST(NetworkSimulationTest, ZeroSizePositiveLatencyBypassesChannelSerialization) {
    // M=0, L=25 edge occupies zero channel serialization time and delivers at t=10+25=35,
    // without blocking a concurrent M=30 message on the channel!
    DAG dag(1, 0, 100);
    dag.add_task(1, 10);
    dag.add_task(2, 5);
    dag.add_task(3, 5);
    dag.add_edge(1, 2, 0, 25);   // Zero-serialization, delayed by L=25.
    dag.add_edge(1, 3, 30, 0);   // Uses channel [10, 40).

    FIFOScheduler cpu_sched;
    FIFONetworkScheduler net_sched;
    SimulationEngine engine(2, cpu_sched, 1'000'000, net_sched, 1);
    engine.add_dag(dag);
    const SimulationResult res = engine.run();

    const auto& m12 = res.message_records.at(MessageKey{1, 1, 2});
    const auto& m13 = res.message_records.at(MessageKey{1, 1, 3});
    EXPECT_TRUE(m12.bypassed_channel);
    EXPECT_EQ(m12.serialization_time_us, 0);
    EXPECT_EQ(m12.delivery_us, 35);
    EXPECT_EQ(res.task_records.at({1, 2}).start_us, 35);

    EXPECT_FALSE(m13.bypassed_channel);
    EXPECT_EQ(m13.tx_start_us, 10);
    EXPECT_EQ(m13.ser_end_us, 40);
    EXPECT_EQ(m13.delivery_us, 40);
    EXPECT_EQ(m13.queue_wait_us, 0);
    EXPECT_EQ(res.network_metrics.channel_transmitted_messages, 1u);
    EXPECT_EQ(res.network_metrics.network_busy_time_us, 30);
}

TEST(NetworkSimulationTest, AndJoinWaitsForAllIncomingMessages) {
    // 2 entry tasks (T1, T2) feed AND-join T3:
    //   T1(10) --[M=10, L=5]--> T3(10)   (delivers at 25)
    //   T2(10) --[M=40, L=30]--> T3(10)  (queued at 10, waits until 20, ser_end=60, del=90)
    // T3 must NOT start until t=90 when BOTH messages have been delivered.
    DAG dag(1, 0, 120);
    dag.add_task(1, 10);
    dag.add_task(2, 10);
    dag.add_task(3, 10);
    dag.add_edge(1, 3, 10, 5);
    dag.add_edge(2, 3, 40, 30);

    GlobalEDFScheduler cpu_sched;
    FIFONetworkScheduler net_sched;
    SimulationEngine engine(2, cpu_sched, 1'000'000, net_sched, 1);
    engine.add_dag(dag);
    const SimulationResult res = engine.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_network_overlaps);
    EXPECT_EQ(res.message_records.at(MessageKey{1, 1, 3}).delivery_us, 25);
    EXPECT_EQ(res.message_records.at(MessageKey{1, 2, 3}).delivery_us, 90);
    EXPECT_EQ(res.task_records.at({1, 3}).ready_time_us, 90);
    EXPECT_EQ(res.task_records.at({1, 3}).start_us, 90);
    EXPECT_EQ(res.task_records.at({1, 3}).finish_us, 100);
    EXPECT_FALSE(res.job_records.at(1).missed_deadline);
}

TEST(NetworkSimulationTest, DeterministicRepeatedRuns) {
    DAG j1(1, 0, 200);
    j1.add_task(1, 10);
    j1.add_task(2, 20);
    j1.add_task(3, 15);
    j1.add_task(4, 10);
    j1.add_edge(1, 2, 25, 10);
    j1.add_edge(1, 3, 35, 20);
    j1.add_edge(2, 4, 15, 5);
    j1.add_edge(3, 4, 0, 0);

    GlobalEDFScheduler c1, c2;
    FIFONetworkScheduler n1, n2;
    SimulationEngine e1(2, c1, 1'000'000, n1, 1);
    SimulationEngine e2(2, c2, 1'000'000, n2, 1);
    e1.add_dag(j1);
    e2.add_dag(j1);

    const SimulationResult r1 = e1.run();
    const SimulationResult r2 = e2.run();

    EXPECT_EQ(r1.makespan_us, r2.makespan_us);
    EXPECT_EQ(r1.network_metrics.network_busy_time_us,
              r2.network_metrics.network_busy_time_us);
    ASSERT_EQ(r1.network_history.size(), r2.network_history.size());
    for (std::size_t i = 0; i < r1.network_history.size(); ++i) {
        EXPECT_EQ(r1.network_history[i].start_us, r2.network_history[i].start_us);
        EXPECT_EQ(r1.network_history[i].ser_end_us, r2.network_history[i].ser_end_us);
        EXPECT_EQ(r1.network_history[i].delivery_us, r2.network_history[i].delivery_us);
    }
}

}  // namespace
