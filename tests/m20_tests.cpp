#include <gtest/gtest.h>

#include <stdexcept>

#include "sim/cpu_scheduler.hpp"
#include "sim/dag.hpp"
#include "sim/network_scheduler.hpp"
#include "sim/simulation_engine.hpp"

namespace sim {
namespace {

TEST(M20Tests, MultiHopAddsSwitchDelayWithoutBlockingChannel) {
    // Edge 1->2: M=20 bits @ 1 Mbps (T_ser=20 us), L=5 us, hop_count=3,
    // per_hop_switch_delay_us=15 -> extra=(3-1)*15=30 -> eff_prop=35 us.
    // Channel frees at 10 + 20 = 30 us; message delivers at 30 + 35 = 65 us.
    DAG d(1, 0, 200);
    d.add_task(1, 10);
    d.add_task(2, 10);
    d.add_edge(1, 2, 20, 5);
    d.set_edge_hop_count(1, 2, 3);

    FIFOScheduler cpu;
    FIFONetworkScheduler net;
    SimulationEngine eng(1, cpu, 1'000'000, net, 1);
    eng.set_per_hop_switch_delay_us(15);
    eng.add_dag(d);

    const SimulationResult res = eng.run();
    EXPECT_TRUE(res.all_tasks_completed);
    const MessageRecord& mrec = res.message_records.at({1, 1, 2});
    EXPECT_EQ(mrec.ser_end_us, 30);
    EXPECT_EQ(mrec.delivery_us, 65);
    EXPECT_EQ(res.task_records.at({1, 2}).finish_us, 75);
}

TEST(M20Tests, RejectsNegativeSwitchDelay) {
    FIFOScheduler cpu;
    SimulationEngine eng(1, cpu);
    EXPECT_THROW(eng.set_per_hop_switch_delay_us(-1), std::invalid_argument);
}

}  // namespace
}  // namespace sim
