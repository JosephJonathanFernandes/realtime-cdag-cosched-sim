#include <gtest/gtest.h>

#include <stdexcept>

#include "sim/co_schedulers.hpp"
#include "sim/simulation_engine.hpp"
#include "sim/workload_generator.hpp"

namespace {

using sim::BranchAdaptiveCPUScheduler;
using sim::BranchAdaptiveNetworkScheduler;
using sim::BranchAdaptiveSharedState;
using sim::generate_workload;
using sim::SimulationEngine;
using sim::SimulationResult;
using sim::StaticCAECPUScheduler;
using sim::StaticCAENetworkScheduler;
using sim::WorkloadConfig;

TEST(WorkloadGeneratorTest, RejectsInvalidConfiguration) {
    WorkloadConfig bad;
    bad.num_jobs = 0;
    EXPECT_THROW(generate_workload(bad, 42), std::invalid_argument);

    bad = WorkloadConfig{};
    bad.bandwidth_bps = 0;
    EXPECT_THROW(generate_workload(bad, 42), std::invalid_argument);

    bad = WorkloadConfig{};
    bad.branch_asymmetry = 0.5;
    EXPECT_THROW(generate_workload(bad, 42), std::invalid_argument);

    bad = WorkloadConfig{};
    bad.target_ccr = -0.1;
    EXPECT_THROW(generate_workload(bad, 42), std::invalid_argument);

    bad = WorkloadConfig{};
    bad.light_branch_prob = 1.5;
    EXPECT_THROW(generate_workload(bad, 42), std::invalid_argument);
}

TEST(WorkloadGeneratorTest, GeneratesValidDAGsForBothTopologiesAndDeterministically) {
    for (bool corr : {false, true}) {
        WorkloadConfig cfg;
        cfg.num_jobs = 12;
        cfg.num_cores = 4;
        cfg.target_utilization = 0.8;
        cfg.target_ccr = 1.5;
        cfg.branch_asymmetry = 5.0;
        cfg.correlated_topology = corr;

        const auto w1 = generate_workload(cfg, 1001);
        const auto w2 = generate_workload(cfg, 1001);
        ASSERT_EQ(w1.size(), 12u);
        ASSERT_EQ(w2.size(), 12u);

        for (std::size_t i = 0; i < w1.size(); ++i) {
            EXPECT_TRUE(w1[i].dag.validate().ok);
            EXPECT_EQ(w1[i].dag.release_time_us(), w2[i].dag.release_time_us());
            EXPECT_EQ(w1[i].dag.relative_deadline_us(),
                      w2[i].dag.relative_deadline_us());
            EXPECT_EQ(w1[i].outcomes, w2[i].outcomes);
            EXPECT_GT(w1[i].wc_crit_path_us, 0);
        }

        // Confirm paired runs execute cleanly with zero overlaps.
        StaticCAECPUScheduler b5c;
        StaticCAENetworkScheduler b5n;
        SimulationEngine e_b5(cfg.num_cores, b5c, cfg.bandwidth_bps, b5n, 1);
        for (const auto& j : w1) {
            e_b5.add_dag(j.dag, j.outcomes);
        }
        const SimulationResult r_b5 = e_b5.run();
        EXPECT_TRUE(r_b5.all_tasks_completed);
        EXPECT_TRUE(r_b5.no_cpu_overlaps);
        EXPECT_TRUE(r_b5.no_network_overlaps);

        BranchAdaptiveSharedState shared;
        BranchAdaptiveCPUScheduler p1c(0.0, &shared);
        BranchAdaptiveNetworkScheduler p1n(&shared);
        SimulationEngine e_p1(cfg.num_cores, p1c, cfg.bandwidth_bps, p1n, 1);
        for (const auto& j : w1) {
            e_p1.add_dag(j.dag, j.outcomes);
        }
        const SimulationResult r_p1 = e_p1.run();
        EXPECT_TRUE(r_p1.all_tasks_completed);
        EXPECT_TRUE(r_p1.no_cpu_overlaps);
        EXPECT_TRUE(r_p1.no_network_overlaps);
    }
}

TEST(WorkloadGeneratorTest, ZeroCCRProducesZeroMessageSizes) {
    WorkloadConfig cfg;
    cfg.num_jobs = 5;
    cfg.target_ccr = 0.0;
    const auto jobs = generate_workload(cfg, 7);
    for (const auto& j : jobs) {
        ASSERT_TRUE(j.dag.validate().ok);
        for (const auto& e : j.dag.edges()) {
            EXPECT_EQ(e.message_size_bits, 0);
            EXPECT_EQ(e.prop_latency_us, 0);
        }
    }
}

}  // namespace
