#include <gtest/gtest.h>

#include <vector>

#include "sim/co_schedulers.hpp"
#include "sim/cpu_scheduler.hpp"
#include "sim/dag.hpp"
#include "sim/network_scheduler.hpp"
#include "sim/simulation_engine.hpp"
#include "sim/workload_generator.hpp"

namespace sim {
namespace {

TEST(M12Tests, EnergyModelScalesCubicallyWithCoreSpeed) {
    // 1 core, single task of nominal 100 us + 1 edge of 200 bits @ 1 Mbps (200 us ser).
    // At 100%: CPU dur = 100 us, P = 1.0 -> active CPU = 100.0; net busy = 200 -> net = 100.0.
    //          idle CPU during network = 200 us * 0.05 = 10.0 -> total CPU = 110.0.
    // At 200%: CPU dur = 50 us, P = 8.0 -> active CPU = 400.0; idle CPU = 200*0.05 = 10.0.
    // At 50%:  CPU dur = 200 us, P = 0.125 -> active CPU = 25.0; idle CPU = 200*0.05 = 10.0.
    DAG d(1, 0, 1000);
    d.add_task(1, 100);
    d.add_task(2, 100);
    d.add_edge(1, 2, 200, 0);

    auto run_speed = [&](std::uint32_t sp) {
        FIFOScheduler cpu;
        FIFONetworkScheduler net;
        SimulationEngine eng(1, cpu, 1'000'000, net, 1);
        eng.set_core_speeds({sp});
        eng.add_dag(d);
        return eng.run();
    };

    const SimulationResult r100 = run_speed(100u);
    const SimulationResult r200 = run_speed(200u);
    const SimulationResult r50 = run_speed(50u);

    EXPECT_NEAR(r100.metrics.net_energy_units, 100.0, 1e-9);
    EXPECT_NEAR(r100.metrics.cpu_energy_units, 210.0, 1e-9);
    EXPECT_NEAR(r200.metrics.cpu_energy_units, 810.0, 1e-9);
    EXPECT_NEAR(r50.metrics.cpu_energy_units, 60.0, 1e-9);
    EXPECT_NEAR(r100.metrics.total_energy_units, 310.0, 1e-9);
}

TEST(M12Tests, HeteroAwareWorkConservingUsesBigCoreWhenQueueEmpty) {
    // When only 1 task is ready (!has_ready_tasks()), P4-Hetero must NOT leave the
    // 200% BIG core idle — it must use the 200% core (finishing at 10 us, not 40 us).
    DAG d(1, 0, 200);
    d.add_task(1, 20);

    BranchAdaptiveSharedState shared;
    HeteroAwareCPUScheduler cpu(0.0, &shared);
    SimulationEngine eng(2, cpu);
    eng.set_core_speeds({200u, 50u});
    eng.add_dag(d);

    const SimulationResult res = eng.run();
    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_EQ(res.task_records.at({1, 1}).core_id, 0u);
    EXPECT_EQ(res.task_records.at({1, 1}).finish_us, 10);
}

TEST(M12Tests, BandwidthScalingReducesDMRMonotonically) {
    WorkloadConfig cfg;
    cfg.num_jobs = 25;
    cfg.num_cores = 4;
    cfg.bandwidth_bps = 1'000'000;
    cfg.target_utilization = 0.85;
    cfg.target_ccr = 1.5;
    cfg.deadline_slack_factor = 1.25;
    const auto jobs = generate_workload(cfg, 1001);

    std::vector<double> dmrs;
    std::vector<double> net_utils;
    for (BitsPerSec bw : {500'000, 1'000'000, 2'000'000, 4'000'000}) {
        BranchAdaptiveSharedState shared;
        BranchAdaptiveCPUScheduler cpu(0.0, &shared);
        BranchAdaptiveNetworkScheduler net(&shared);
        SimulationEngine eng(cfg.num_cores, cpu, bw, net, 1);
        for (const auto& j : jobs) {
            eng.add_dag(j.dag, j.outcomes);
        }
        const SimulationResult r = eng.run();
        dmrs.push_back(r.metrics.deadline_miss_ratio);
        net_utils.push_back(r.network_metrics.network_utilization);
    }

    for (std::size_t i = 1; i < dmrs.size(); ++i) {
        EXPECT_LE(dmrs[i], dmrs[i - 1] + 1e-9);
        EXPECT_LE(net_utils[i], net_utils[i - 1] + 1e-9);
    }
    EXPECT_LT(dmrs.back(), dmrs.front());
}

}  // namespace
}  // namespace sim
