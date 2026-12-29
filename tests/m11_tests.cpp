#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

#include "sim/co_schedulers.hpp"
#include "sim/dag.hpp"
#include "sim/simulation_engine.hpp"
#include "sim/workload_generator.hpp"

namespace sim {
namespace {

TEST(M11Tests, HeteroAwareSelectsLittleCoreForSlackRichAndBigForTight) {
    BranchAdaptiveSharedState shared;
    HeteroAwareCPUScheduler cpu(0.0, &shared);

    // Job 1: slack-rich (D=100, C_v=20). With another ready task queued (has_ready_tasks() == true),
    // on 50% core dur=40 <= LCT(100) -> picks core 1 (50%) to preserve core 0 (200%).
    DAG j1(1, 0, 100);
    j1.add_task(1, 20);
    j1.add_task(2, 20);
    cpu.on_job_registered(j1, 0);
    cpu.on_task_ready(ReadyTaskRef{1, 2, 100, 0, 99});
    const std::vector<CoreId> idle = {0u, 1u};
    const std::vector<std::uint32_t> speeds = {200u, 50u};
    const auto c1 = cpu.select_core(ReadyTaskRef{1, 1, 100, 0, 0}, idle, speeds, 0);
    ASSERT_TRUE(c1.has_value());
    EXPECT_EQ(*c1, 1u);

    // Job 2: tight (D=25, C_v=20). On 50% core dur=40 > LCT(25), on 200% dur=10 <= 25 -> core 0.
    DAG j2(2, 0, 25);
    j2.add_task(1, 20);
    cpu.on_job_registered(j2, 0);
    const auto c2 = cpu.select_core(ReadyTaskRef{2, 1, 25, 0, 1}, idle, speeds, 0);
    ASSERT_TRUE(c2.has_value());
    EXPECT_EQ(*c2, 0u);
}

TEST(M11Tests, HeteroAwarePreservesBigCoreReducesMisses) {
    // 2 cores: core 0 = 200%, core 1 = 50%.
    // Two simultaneous jobs at R=0:
    //   Job 1: C=20, D=100 (slack-rich, LST=80)
    //   Job 2: C=20, D=20  (tight, LST=0 -> popped first; on 50% takes 40>20, so uses 200% core 0)
    // Work-conserving P4-Hetero dispatches Job 2 to core 0 (200%) and Job 1 to core 1 (50%),
    // meeting both deadlines with 0 misses.
    DAG j1(1, 0, 100);
    j1.add_task(1, 20);
    DAG j2(2, 0, 20);
    j2.add_task(1, 20);

    BranchAdaptiveSharedState shared;
    HeteroAwareCPUScheduler cpu(0.0, &shared);
    SimulationEngine eng(2, cpu);
    eng.set_core_speeds({200u, 50u});
    eng.add_dag(j1);
    eng.add_dag(j2);
    const SimulationResult res = eng.run();
    EXPECT_EQ(res.metrics.deadline_misses, 0u);
    EXPECT_EQ(res.task_records.at({2, 1}).core_id, 0u);
    EXPECT_EQ(res.task_records.at({1, 1}).core_id, 1u);
}

TEST(M11Tests, P95AndP99TardinessPercentiles) {
    // 20 sequential jobs on 1 core, each taking 10 us, released at t=0,
    // with D_k = 100 us -> completions at 10, 20, ..., 200 -> tardiness 0..0 (10x), 10, 20, ..., 100.
    // Sorted tardiness (n=20): 10 zeros, then 10,20,30,40,50,60,70,80,90,100.
    // idx95 = ceil(0.95*20)-1 = 18 -> 90; idx99 = ceil(0.99*20)-1 = 19 -> 100.
    FIFOScheduler sched;
    SimulationEngine eng(1, sched);
    for (JobId k = 1; k <= 20; ++k) {
        DAG d(k, 0, 100);
        d.add_task(1, 10);
        eng.add_dag(d);
    }
    const SimulationResult res = eng.run();
    EXPECT_EQ(res.metrics.completed_jobs, 20u);
    EXPECT_EQ(res.metrics.p95_tardiness_us, 90);
    EXPECT_EQ(res.metrics.p99_tardiness_us, 100);
    EXPECT_EQ(res.metrics.max_observed_tardiness_us, 100);
}

TEST(M11Tests, ReleaseJitterValidationAndZeroJitter) {
    WorkloadConfig bad1;
    bad1.release_jitter_max = -0.1;
    EXPECT_THROW(generate_workload(bad1, 1), std::invalid_argument);

    WorkloadConfig bad2;
    bad2.release_jitter_max = 1.0;
    EXPECT_THROW(generate_workload(bad2, 1), std::invalid_argument);

    WorkloadConfig zero;
    zero.num_jobs = 10;
    zero.release_jitter_max = 0.0;
    const auto jobs = generate_workload(zero, 42);
    ASSERT_EQ(jobs.size(), 10u);
    EXPECT_EQ(jobs[0].dag.release_time_us(), 0);
    // Zero jitter -> strictly monotonic, nearly uniform spacing.
    for (std::size_t i = 1; i < jobs.size(); ++i) {
        EXPECT_GE(jobs[i].dag.release_time_us(), jobs[i - 1].dag.release_time_us());
    }
}

}  // namespace
}  // namespace sim
