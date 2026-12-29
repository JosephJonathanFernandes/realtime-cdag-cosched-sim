#include <gtest/gtest.h>

#include <set>
#include <stdexcept>
#include <vector>

#include "sim/co_schedulers.hpp"
#include "sim/dag.hpp"
#include "sim/schedulability.hpp"
#include "sim/simulation_engine.hpp"
#include "sim/workload_generator.hpp"

namespace sim {
namespace {

TEST(M10Tests, GraduatedMultiWayRandomCDAGDistinctArms) {
    RandomCDAGConfig cfg;
    cfg.num_branches = 4;
    cfg.include_nested_branch = true;
    cfg.parallel_width = 2;
    cfg.branch_asymmetry = 6.0;
    cfg.target_ccr = 0.6;

    const GeneratedJob job = generate_random_cdag(1, 0, cfg, 2026);
    EXPECT_TRUE(job.dag.validate().ok);

    // Non-nested outer arms (b = 1, 2, 3) must have graduated (distinct, descending)
    // execution times when heavy_base > light_base.
    std::vector<TimeUs> outer_arm_execs;
    for (const Task& t : job.dag.tasks()) {
        if (t.guard.literals.size() == 1 &&
            t.guard.literals[0].branch_task_id == 2u &&
            t.guard.literals[0].expected_outcome >= 1u) {
            outer_arm_execs.push_back(t.exec_time_us);
        }
    }
    ASSERT_EQ(outer_arm_execs.size(), 3u);
    std::set<TimeUs> distinct(outer_arm_execs.begin(), outer_arm_execs.end());
    EXPECT_EQ(distinct.size(), 3u);
    EXPECT_GT(outer_arm_execs[0], outer_arm_execs[1]);
    EXPECT_GT(outer_arm_execs[1], outer_arm_execs[2]);
}

TEST(M10Tests, TimeHybridDistinguishesSmallVsLargeMessageBursts) {
    BranchAdaptiveSharedState shared;
    HybridCongestionCPUScheduler cpu(200, &shared, HybridMetric::BacklogTimeUs);
    cpu.reset();
    EXPECT_EQ(cpu.metric(), HybridMetric::BacklogTimeUs);
    EXPECT_EQ(cpu.enter_threshold(), 200u);
    EXPECT_EQ(cpu.exit_threshold(), 100u);
    EXPECT_FALSE(cpu.is_congested());

    // 4 small messages (10 us each) = 40 us drain < 200 us -> stays unsaturated.
    NetworkBacklogView small_burst;
    small_burst.num_channels = 1;
    small_burst.channel_residual_us = 0;
    for (TaskId d = 2; d <= 5; ++d) {
        small_burst.queued_messages.push_back(QueuedMessageInfo{1, 1, d, 10});
    }
    cpu.on_network_state_update(small_burst);
    EXPECT_FALSE(cpu.is_congested());

    // 2 large messages (150 us each) = 300 us drain >= 200 us -> enters congested mode.
    NetworkBacklogView large_burst;
    large_burst.num_channels = 1;
    large_burst.channel_residual_us = 0;
    large_burst.queued_messages.push_back(QueuedMessageInfo{1, 1, 2, 150});
    large_burst.queued_messages.push_back(QueuedMessageInfo{1, 1, 3, 150});
    cpu.on_network_state_update(large_burst);
    EXPECT_TRUE(cpu.is_congested());

    // 100 us drain stays in hysteresis band [100, 200).
    NetworkBacklogView mid_burst;
    mid_burst.num_channels = 1;
    mid_burst.channel_residual_us = 100;
    cpu.on_network_state_update(mid_burst);
    EXPECT_TRUE(cpu.is_congested());

    // 99 us drain < 100 us exit threshold -> exits congested mode.
    mid_burst.channel_residual_us = 99;
    cpu.on_network_state_update(mid_burst);
    EXPECT_FALSE(cpu.is_congested());

    // Per-channel division: 2 channels with 300 us queued = 150 us/ch < 200 us.
    large_burst.num_channels = 2;
    cpu.on_network_state_update(large_burst);
    EXPECT_FALSE(cpu.is_congested());
}

TEST(M10Tests, TimeHybridDeterminismAndHysteresis) {
    WorkloadConfig cfg;
    cfg.num_jobs = 15;
    cfg.num_cores = 4;
    cfg.target_utilization = 0.85;
    cfg.target_ccr = 0.8;
    cfg.branch_asymmetry = 5.0;
    cfg.deadline_slack_factor = 1.3;
    cfg.correlated_topology = true;
    const auto jobs = generate_workload(cfg, 99);

    auto run_once = [&]() {
        BranchAdaptiveSharedState shared;
        HybridCongestionCPUScheduler cpu(400, &shared, HybridMetric::BacklogTimeUs);
        HybridCongestionNetworkScheduler net(400, &shared, HybridMetric::BacklogTimeUs);
        SimulationEngine eng(cfg.num_cores, cpu, cfg.bandwidth_bps, net, 2);
        for (const auto& j : jobs) {
            eng.add_dag(j.dag, j.outcomes);
        }
        return eng.run();
    };

    const SimulationResult r1 = run_once();
    const SimulationResult r2 = run_once();
    EXPECT_TRUE(r1.all_tasks_completed);
    EXPECT_TRUE(r1.no_cpu_overlaps);
    EXPECT_TRUE(r1.no_network_overlaps);
    EXPECT_GT(r1.metrics.branch_recomputes, 0u);
    EXPECT_EQ(r1.makespan_us, r2.makespan_us);
    EXPECT_EQ(r1.metrics.deadline_misses, r2.metrics.deadline_misses);
    EXPECT_EQ(r1.cpu_history.size(), r2.cpu_history.size());
    for (std::size_t i = 0; i < r1.cpu_history.size(); ++i) {
        EXPECT_EQ(r1.cpu_history[i].job_id, r2.cpu_history[i].job_id);
        EXPECT_EQ(r1.cpu_history[i].task_id, r2.cpu_history[i].task_id);
        EXPECT_EQ(r1.cpu_history[i].start_us, r2.cpu_history[i].start_us);
        EXPECT_EQ(r1.cpu_history[i].end_us, r2.cpu_history[i].end_us);
    }
}

TEST(M10Tests, HeterogeneousCoreSpeedsExactTimingAndFastestCoreSelection) {
    // 3 cores: core 0 = 200%, core 1 = 200%, core 2 = 50%.
    // Unpinned tasks at t=0:
    //   task 1 (50 us) -> core 0 (200%): ceil(50*100/200) = 25 us
    //   task 2 (51 us) -> core 1 (200%): ceil(51*100/200) = 26 us
    //   task 3 (50 us) -> core 2 (50%):  ceil(50*100/50)  = 100 us
    DAG d(1, 0, 500);
    d.add_task(1, 50);
    d.add_task(2, 51);
    d.add_task(3, 50);

    FIFOScheduler sched;
    SimulationEngine eng(3, sched);
    eng.set_core_speeds({200u, 200u, 50u});
    eng.add_dag(d);

    const SimulationResult res = eng.run();
    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_TRUE(res.no_cpu_overlaps);

    const TaskRecord& t1 = res.task_records.at({1, 1});
    const TaskRecord& t2 = res.task_records.at({1, 2});
    const TaskRecord& t3 = res.task_records.at({1, 3});
    EXPECT_EQ(t1.core_id, 0u);
    EXPECT_EQ(t1.finish_us - t1.start_us, 25);
    EXPECT_EQ(t2.core_id, 1u);
    EXPECT_EQ(t2.finish_us - t2.start_us, 26);
    EXPECT_EQ(t3.core_id, 2u);
    EXPECT_EQ(t3.finish_us - t3.start_us, 100);
    EXPECT_EQ(res.makespan_us, 100);

    // Also verify slowest core is skipped when a fast core is idle (core 0 = 50%, core 1 = 200%).
    DAG d2(2, 0, 500);
    d2.add_task(1, 40);
    SimulationEngine eng2(2, sched);
    eng2.set_core_speeds({50u, 200u});
    eng2.add_dag(d2);
    const SimulationResult res2 = eng2.run();
    EXPECT_EQ(res2.task_records.at({2, 1}).core_id, 1u);
    EXPECT_EQ(res2.task_records.at({2, 1}).finish_us, 20);
}

TEST(M10Tests, HeterogeneousCoreSpeedsValidationAndPreemptionGuard) {
    FIFOScheduler sched;
    SimulationEngine eng(2, sched);
    EXPECT_THROW(eng.set_core_speeds({100u}), std::invalid_argument);
    EXPECT_THROW(eng.set_core_speeds({100u, 100u, 100u}), std::invalid_argument);
    EXPECT_THROW(eng.set_core_speeds({100u, 0u}), std::invalid_argument);

    eng.set_core_speeds({150u, 50u});
    eng.set_exec_mode(ExecMode::Preemptive);
    DAG d(1, 0, 200);
    d.add_task(1, 10);
    eng.add_dag(d);
    EXPECT_THROW(eng.run(), std::invalid_argument);
}

TEST(M10Tests, AnalyticalBoundTightnessAcrossCoresAndChannels) {
    WorkloadConfig cfg;
    cfg.num_jobs = 1;
    cfg.num_cores = 4;
    cfg.target_utilization = 0.80;
    cfg.target_ccr = 1.0;
    cfg.branch_asymmetry = 5.0;
    cfg.deadline_slack_factor = 1.5;
    cfg.correlated_topology = true;

    const std::vector<std::pair<std::uint32_t, std::uint32_t>> configs = {
        {1, 1}, {2, 1}, {4, 1}, {4, 2}
    };

    for (std::uint64_t seed = 500; seed < 505; ++seed) {
        const auto jobs = generate_workload(cfg, seed);
        const GeneratedJob& j = jobs[0];
        for (const auto& mq : configs) {
            const CDAGAnalyticalBounds b =
                compute_cdag_bounds(j.dag, cfg.bandwidth_bps, mq.first, mq.second);
            EXPECT_TRUE(b.exact_branch_enumeration);

            BranchAdaptiveSharedState shared;
            BranchAdaptiveCPUScheduler cpu(0.0, &shared);
            BranchAdaptiveNetworkScheduler net(&shared);
            SimulationEngine eng(mq.first, cpu, cfg.bandwidth_bps, net, mq.second);
            eng.add_dag(j.dag, j.outcomes);
            const SimulationResult r = eng.run();
            const TimeUs obs = r.job_records.at(j.dag.job_id()).completion_time_us -
                               j.dag.release_time_us();
            EXPECT_LE(obs, b.isolated_comm_upper_bound_us);
            // When the heavy branch (0) executes, obs >= worst-case critical path.
            if (j.outcomes.at(2u) == 0u) {
                EXPECT_GE(obs, b.isolated_lower_bound_us);
            }
        }
    }
}

}  // namespace
}  // namespace sim
