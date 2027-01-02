#include <gtest/gtest.h>

#include <stdexcept>

#include "sim/co_schedulers.hpp"
#include "sim/dag.hpp"
#include "sim/simulation_engine.hpp"

namespace sim {
namespace {

TEST(M16Tests, DAGWeightValidation) {
    DAG d(1, 0, 100);
    EXPECT_EQ(d.weight(), 1u);
    EXPECT_THROW(d.set_weight(0), std::invalid_argument);
    d.set_weight(4);
    EXPECT_EQ(d.weight(), 4u);
}

TEST(M16Tests, WeightedMetricsAndP6ProtectsHighWeightJobs) {
    // Single core:
    // Job 1 (w=1, R=0, C=50, D=60 -> LST=10)
    // Job 2 (w=4, R=0, C=50, D=80 -> LST=30)
    // P1-Core runs Job 1 first [0, 50), then Job 2 [50, 100) -> Job 2 (w=4) MISSES!
    //   weighted DMR = 4 / 5 = 0.80.
    // P6-Weighted sees key(J2) = 30/4 = 7.5 < key(J1) = 10/1 = 10.0 -> runs Job 2 first [0, 50)
    //   Job 2 MEETS, Job 1 (w=1) misses -> weighted DMR = 1 / 5 = 0.20!
    DAG j1(1, 0, 60);
    j1.add_task(1, 50);
    j1.set_weight(1);

    DAG j2(2, 0, 80);
    j2.add_task(1, 50);
    j2.set_weight(4);

    BranchAdaptiveSharedState s1;
    BranchAdaptiveCPUScheduler p1(0.0, &s1);
    SimulationEngine e1(1, p1);
    e1.add_dag(j1);
    e1.add_dag(j2);
    const SimulationResult r1 = e1.run();
    EXPECT_DOUBLE_EQ(r1.metrics.weighted_deadline_miss_ratio, 0.8);

    BranchAdaptiveSharedState s6;
    WeightedBranchAdaptiveCPUScheduler p6(&s6);
    SimulationEngine e6(1, p6);
    e6.add_dag(j1);
    e6.add_dag(j2);
    const SimulationResult r6 = e6.run();
    EXPECT_FALSE(r6.job_records.at(2).missed_deadline);
    EXPECT_DOUBLE_EQ(r6.metrics.weighted_deadline_miss_ratio, 0.2);
    EXPECT_LT(r6.metrics.weighted_deadline_miss_ratio,
              r1.metrics.weighted_deadline_miss_ratio);
}

TEST(M16Tests, WeightedNetworkSchedulerPrioritizesHighWeight) {
    DAG j1(1, 0, 100);
    j1.add_task(1, 10);
    j1.add_task(2, 10);
    j1.add_edge(1, 2, 40, 0);
    j1.set_weight(1);

    DAG j2(2, 0, 120);
    j2.add_task(1, 10);
    j2.add_task(2, 10);
    j2.add_edge(1, 2, 40, 0);
    j2.set_weight(4);

    BranchAdaptiveSharedState shared;
    WeightedBranchAdaptiveNetworkScheduler net(&shared);
    net.on_job_registered(j1, 1'000'000);
    net.on_job_registered(j2, 1'000'000);
    net.on_message_ready(ReadyMessageRef{1, 1, 2, 40, 0, 100, 0, 0, 1});
    net.on_message_ready(ReadyMessageRef{2, 1, 2, 40, 0, 120, 0, 1, 4});

    const auto picked = net.select_next_message(0);
    ASSERT_TRUE(picked.has_value());
    EXPECT_EQ(picked->job_id, 2u);
}

}  // namespace
}  // namespace sim
