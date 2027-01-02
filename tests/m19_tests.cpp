#include <gtest/gtest.h>

#include <filesystem>
#include <stdexcept>
#include <vector>

#include "sim/co_schedulers.hpp"
#include "sim/dag.hpp"
#include "sim/dag_io.hpp"
#include "sim/edf_scheduler.hpp"
#include "sim/schedulability.hpp"
#include "sim/simulation_engine.hpp"

namespace sim {
namespace {

TEST(M19Tests, DagFileRoundTripSaveAndLoad) {
    DAG d(1, 0, 500);
    d.add_task(1, 40);
    d.add_task(2, 60);
    d.add_task(3, 25);
    d.add_edge(1, 2, 100, 5);
    d.add_edge(2, 3, 50, 0);

    const std::filesystem::path tmp =
        std::filesystem::temp_directory_path() / "cdag_m19_roundtrip.dag";
    save_dag_to_file(d, tmp.string());

    const DAG loaded = load_dag_from_file(tmp.string(), 7, 10, 500);
    std::filesystem::remove(tmp);

    EXPECT_EQ(loaded.job_id(), 7u);
    EXPECT_EQ(loaded.release_time_us(), 10);
    EXPECT_EQ(loaded.relative_deadline_us(), 500);
    EXPECT_EQ(loaded.tasks().size(), 3u);
    EXPECT_EQ(loaded.edges().size(), 2u);
    EXPECT_EQ(loaded.task(2).exec_time_us, 60);
    EXPECT_TRUE(loaded.validate().ok);
}

TEST(M19Tests, DagFileLoaderRejectsMissingFile) {
    EXPECT_THROW(load_dag_from_file("nonexistent_m19.dag", 1, 0, 100), std::runtime_error);
}

TEST(M19Tests, PreemptiveHeterogeneousSpeedScaledPreemption) {
    // 1 core at 200% speed:
    // Job 1 (R=0, C=100, D=200 -> d=200). At 200% takes 50 us.
    // Job 2 (R=10, C=20, D=30 -> d=40). Preempts Job 1 at t=10!
    // Elapsed on 200% core = 10 us -> 20 nominal us completed, 80 nominal us left.
    // Job 2 runs [10, 20) (20 / 200% = 10 us), finishes at 20 <= 40 (ON TIME).
    // Job 1 resumes [20, 60) (80 / 200% = 40 us), finishes at 60 <= 200 (ON TIME).
    DAG j1(1, 0, 200);
    j1.add_task(1, 100);
    DAG j2(2, 10, 30);
    j2.add_task(1, 20);

    GlobalEDFScheduler sched;
    SimulationEngine eng(1, sched);
    eng.set_core_speeds({200u});
    eng.set_exec_mode(ExecMode::Preemptive);
    eng.add_dag(j1);
    eng.add_dag(j2);

    const SimulationResult res = eng.run();
    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);
    EXPECT_EQ(res.metrics.cpu_preemptions, 1u);
    EXPECT_EQ(res.metrics.deadline_misses, 0u);
    EXPECT_EQ(res.job_records.at(2).completion_time_us, 20);
    EXPECT_EQ(res.job_records.at(1).completion_time_us, 60);
}

TEST(M19Tests, MultiJobRTABoundsObservedLatency) {
    DAG d1(1, 0, 500);
    d1.add_task(1, 40);
    d1.add_task(2, 50);
    d1.add_edge(1, 2, 20, 5);

    DAG d2(2, 0, 500);
    d2.add_task(1, 30);
    d2.add_task(2, 40);
    d2.add_edge(1, 2, 30, 5);

    const MultiJobRTAResult rta =
        compute_multi_job_rta(d1, {d1, d2}, 1'000'000, 2, 1);
    EXPECT_TRUE(rta.meets_deadline);
    EXPECT_GT(rta.multi_job_ub_us, rta.isolated_ub_us);

    BranchAdaptiveSharedState shared;
    BranchAdaptiveCPUScheduler cpu(0.0, &shared);
    BranchAdaptiveNetworkScheduler net(&shared);
    SimulationEngine eng(2, cpu, 1'000'000, net, 1);
    eng.add_dag(d1);
    eng.add_dag(d2);
    const SimulationResult res = eng.run();
    EXPECT_LE(res.job_records.at(1).completion_time_us, rta.multi_job_ub_us);
}

}  // namespace
}  // namespace sim
