#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

#include "sim/admission.hpp"
#include "sim/co_schedulers.hpp"
#include "sim/dag.hpp"
#include "sim/simulation_engine.hpp"
#include "sim/workload_generator.hpp"

namespace sim {
namespace {

TEST(M14Tests, RejectsInfeasibleIsolatedJob) {
    // Task takes 100 us, relative deadline is 50 us -> isolated_lb (100) > 50 -> rejected.
    DAG d(1, 0, 50);
    d.add_task(1, 100);
    std::vector<GeneratedJob> offered;
    offered.push_back(GeneratedJob{d, BranchOutcomeMap{}, 100, 100});

    const AdmissionDecision dec = filter_workload_admission(offered, 1'000'000, 2, 1);
    EXPECT_EQ(dec.offered_count, 1u);
    EXPECT_EQ(dec.admitted_count, 0u);
    EXPECT_EQ(dec.rejected_count, 1u);
    EXPECT_DOUBLE_EQ(dec.admission_rate, 0.0);
}

TEST(M14Tests, ShedsOverloadAndPreservesAdmittedDeadlines) {
    // 10 jobs all released at t=0 on 1 core, each taking 100 us with D=250 us.
    // Without admission: all 10 run -> 8 miss deadlines (only first 2 finish <= 250).
    // With admission (window=300, max_cpu_util=0.80 -> cap=240 us): admits 2 jobs -> 0% DMR!
    std::vector<GeneratedJob> offered;
    for (JobId k = 1; k <= 10; ++k) {
        DAG d(k, 0, 250);
        d.add_task(1, 100);
        offered.push_back(GeneratedJob{d, BranchOutcomeMap{}, 100, 100});
    }

    AdmissionConfig cfg;
    cfg.max_cpu_utilization = 0.80;
    cfg.max_net_utilization = 0.90;
    cfg.window_us = 300;
    const AdmissionDecision dec = filter_workload_admission(offered, 1'000'000, 1, 1, cfg);
    EXPECT_EQ(dec.admitted_count, 2u);
    EXPECT_EQ(dec.rejected_count, 8u);

    BranchAdaptiveSharedState shared;
    BranchAdaptiveCPUScheduler cpu(0.0, &shared);
    BranchAdaptiveNetworkScheduler net(&shared);
    SimulationEngine eng(1, cpu, 1'000'000, net, 1);
    for (const auto& j : dec.admitted_jobs) {
        eng.add_dag(j.dag, j.outcomes);
    }
    const SimulationResult res = eng.run();
    EXPECT_EQ(res.metrics.deadline_misses, 0u);
    EXPECT_DOUBLE_EQ(res.metrics.deadline_miss_ratio, 0.0);
}

TEST(M14Tests, RejectsInvalidAdmissionConfig) {
    std::vector<GeneratedJob> empty;
    AdmissionConfig bad1;
    bad1.max_cpu_utilization = 0.0;
    EXPECT_THROW(filter_workload_admission(empty, 1'000'000, 1, 1, bad1), std::invalid_argument);

    AdmissionConfig bad2;
    bad2.window_us = 0;
    EXPECT_THROW(filter_workload_admission(empty, 1'000'000, 1, 1, bad2), std::invalid_argument);

    EXPECT_THROW(filter_workload_admission(empty, 0, 1, 1), std::invalid_argument);
}

}  // namespace
}  // namespace sim
