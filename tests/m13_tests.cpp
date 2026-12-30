#include <gtest/gtest.h>

#include "sim/co_schedulers.hpp"
#include "sim/dag.hpp"
#include "sim/simulation_engine.hpp"

namespace sim {
namespace {

TEST(M13Tests, EnergyAwareReclaimsSlackOnLittleCoreAndSavesEnergy) {
    // 2 cores: core 0 = 200%, core 1 = 50%.
    // Single slack-rich task: C_v = 20, D = 100 -> LCT = 100.
    // P1-Core uses core 0 (200%): dur = 10 us, active = 10 * 8 = 80.0.
    // P5-Energy uses core 1 (50%): dur = 40 us <= 100, active = 40 * 0.125 = 5.0 (16x less!).
    DAG d(1, 0, 100);
    d.add_task(1, 20);

    BranchAdaptiveSharedState s1;
    BranchAdaptiveCPUScheduler p1(0.0, &s1);
    SimulationEngine e1(2, p1);
    e1.set_core_speeds({200u, 50u});
    e1.add_dag(d);
    const SimulationResult r1 = e1.run();

    BranchAdaptiveSharedState s5;
    EnergyAwareCPUScheduler p5(0.0, &s5);
    SimulationEngine e5(2, p5);
    e5.set_core_speeds({200u, 50u});
    e5.add_dag(d);
    const SimulationResult r5 = e5.run();

    EXPECT_EQ(r1.metrics.deadline_misses, 0u);
    EXPECT_EQ(r5.metrics.deadline_misses, 0u);
    EXPECT_EQ(r1.task_records.at({1, 1}).core_id, 0u);
    EXPECT_EQ(r5.task_records.at({1, 1}).core_id, 1u);
    EXPECT_LT(r5.metrics.cpu_energy_units, r1.metrics.cpu_energy_units);
}

TEST(M13Tests, EnergyAwareUsesBigCoreWhenTight) {
    // Tight task: C_v = 20, D = 25 -> on 50% core dur = 40 > 25, so P5-Energy
    // must fall back to core 0 (200%, dur = 10 <= 25).
    DAG d(1, 0, 25);
    d.add_task(1, 20);

    BranchAdaptiveSharedState s5;
    EnergyAwareCPUScheduler p5(0.0, &s5);
    SimulationEngine e5(2, p5);
    e5.set_core_speeds({200u, 50u});
    e5.add_dag(d);
    const SimulationResult r5 = e5.run();

    EXPECT_EQ(r5.metrics.deadline_misses, 0u);
    EXPECT_EQ(r5.task_records.at({1, 1}).core_id, 0u);
    EXPECT_EQ(r5.task_records.at({1, 1}).finish_us, 10);
}

}  // namespace
}  // namespace sim
