#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

#include "sim/co_schedulers.hpp"
#include "sim/dag.hpp"
#include "sim/network_scheduler.hpp"
#include "sim/schedulability.hpp"
#include "sim/simulation_engine.hpp"
#include "sim/workload_generator.hpp"

namespace sim {
namespace {

class RecordingCPUScheduler : public ICPUScheduler {
public:
    void reset() override {
        ready_.clear();
        update_calls_ = 0;
        last_num_channels_ = 0;
    }
    void on_network_state_update(const NetworkBacklogView& view) override {
        ++update_calls_;
        last_num_channels_ = view.num_channels;
    }
    void on_task_ready(const ReadyTaskRef& task) override { ready_.push_back(task); }
    bool has_ready_tasks() const override { return !ready_.empty(); }
    std::optional<ReadyTaskRef> select_next_task(TimeUs /*now_us*/) override {
        if (ready_.empty()) {
            return std::nullopt;
        }
        const ReadyTaskRef t = ready_.front();
        ready_.erase(ready_.begin());
        return t;
    }
    bool is_higher_priority(const ReadyTaskRef& candidate,
                            const ReadyTaskRef& running) const override {
        return candidate.job_deadline_us < running.job_deadline_us;
    }

    std::size_t update_calls_ = 0;
    std::uint32_t last_num_channels_ = 0;

private:
    std::vector<ReadyTaskRef> ready_;
};

TEST(M9Tests, HybridChannelNormalizedAndHysteresis) {
    BranchAdaptiveSharedState shared_cpu;
    HybridCongestionCPUScheduler cpu(4, &shared_cpu);
    cpu.reset();

    // q = 1 -> enter = 4, exit = 2
    NetworkBacklogView v1;
    v1.num_channels = 1;
    v1.queued_messages.resize(3);
    cpu.on_network_state_update(v1);
    EXPECT_EQ(cpu.enter_threshold(), 4u);
    EXPECT_EQ(cpu.exit_threshold(), 2u);
    EXPECT_FALSE(cpu.is_congested());

    v1.queued_messages.resize(4);
    cpu.on_network_state_update(v1);
    EXPECT_TRUE(cpu.is_congested());

    // Stay congested inside hysteresis band [2, 4).
    v1.queued_messages.resize(2);
    cpu.on_network_state_update(v1);
    EXPECT_TRUE(cpu.is_congested());

    // Exit only strictly below exit_threshold (2).
    v1.queued_messages.resize(1);
    cpu.on_network_state_update(v1);
    EXPECT_FALSE(cpu.is_congested());

    // q = 4 -> enter = 16, exit = 8
    NetworkBacklogView v4;
    v4.num_channels = 4;
    v4.queued_messages.resize(15);
    cpu.on_network_state_update(v4);
    EXPECT_EQ(cpu.enter_threshold(), 16u);
    EXPECT_EQ(cpu.exit_threshold(), 8u);
    EXPECT_FALSE(cpu.is_congested());

    v4.queued_messages.resize(16);
    cpu.on_network_state_update(v4);
    EXPECT_TRUE(cpu.is_congested());

    v4.queued_messages.resize(8);
    cpu.on_network_state_update(v4);
    EXPECT_TRUE(cpu.is_congested());

    v4.queued_messages.resize(7);
    cpu.on_network_state_update(v4);
    EXPECT_FALSE(cpu.is_congested());

    // Network scheduler matches the same channel-normalized hysteresis rules.
    BranchAdaptiveSharedState shared_net;
    HybridCongestionNetworkScheduler net(4, &shared_net);
    net.reset();
    net.on_network_config(4);
    EXPECT_EQ(net.enter_threshold(), 16u);
    EXPECT_EQ(net.exit_threshold(), 8u);
    EXPECT_FALSE(net.is_congested());

    DAG d(1, 0, 5000);
    d.add_task(1, 10);
    for (TaskId dst = 2; dst <= 17; ++dst) {
        d.add_task(dst, 10);
        d.add_edge(1, dst, 100, 0);
    }
    net.on_job_registered(d, 1'000'000);
    for (TaskId dst = 2; dst <= 16; ++dst) {
        net.on_message_ready(ReadyMessageRef{1, 1, dst, 100, 0, 5000, 0, dst});
    }
    EXPECT_FALSE(net.is_congested());  // 15 < 16
    net.on_message_ready(ReadyMessageRef{1, 1, 17, 100, 0, 5000, 0, 17});
    EXPECT_TRUE(net.is_congested());   // 16 >= 16

    // Drain down to 8 queued messages -> still congested.
    for (int i = 0; i < 8; ++i) {
        ASSERT_TRUE(net.select_next_message(0).has_value());
    }
    EXPECT_TRUE(net.is_congested());
    // Drain one more -> 7 queued < 8 -> exits congested mode.
    ASSERT_TRUE(net.select_next_message(0).has_value());
    EXPECT_FALSE(net.is_congested());
}

TEST(M9Tests, HybridDualHeapDeterminismAndBranchUpdate) {
    WorkloadConfig cfg;
    cfg.num_jobs = 12;
    cfg.num_cores = 2;
    cfg.target_utilization = 0.85;
    cfg.target_ccr = 0.8;
    cfg.branch_asymmetry = 5.0;
    cfg.deadline_slack_factor = 1.3;
    cfg.correlated_topology = true;
    const auto jobs = generate_workload(cfg, 42);

    auto run_once = [&]() {
        BranchAdaptiveSharedState shared;
        HybridCongestionCPUScheduler cpu(2, &shared);
        HybridCongestionNetworkScheduler net(2, &shared);
        SimulationEngine eng(cfg.num_cores, cpu, cfg.bandwidth_bps, net, 1);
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
    EXPECT_EQ(r1.makespan_us, r2.makespan_us);
    EXPECT_EQ(r1.metrics.deadline_misses, r2.metrics.deadline_misses);
    EXPECT_EQ(r1.cpu_history.size(), r2.cpu_history.size());
    EXPECT_EQ(r1.network_history.size(), r2.network_history.size());
    EXPECT_GT(r1.metrics.branch_recomputes, 0u);
    for (std::size_t i = 0; i < r1.cpu_history.size(); ++i) {
        EXPECT_EQ(r1.cpu_history[i].job_id, r2.cpu_history[i].job_id);
        EXPECT_EQ(r1.cpu_history[i].task_id, r2.cpu_history[i].task_id);
        EXPECT_EQ(r1.cpu_history[i].start_us, r2.cpu_history[i].start_us);
        EXPECT_EQ(r1.cpu_history[i].end_us, r2.cpu_history[i].end_us);
    }

    // Verify no version clobbering between shared CPU & Network dual heaps.
    BranchAdaptiveSharedState shared;
    HybridCongestionCPUScheduler cpu(4, &shared);
    HybridCongestionNetworkScheduler net(4, &shared);
    DAG d(1, 0, 1000);
    d.add_branch_task(1, 10, 2);
    d.add_task(2, 200, GuardPredicate{{{1, 0}}});
    d.add_task(3, 20, GuardPredicate{{{1, 1}}});
    d.add_task(4, 50);
    d.add_task(5, 10);
    d.add_edge(1, 2, 10, 0, GuardPredicate{{{1, 0}}});
    d.add_edge(1, 3, 10, 0, GuardPredicate{{{1, 1}}});
    d.add_edge(1, 4, 50, 0);
    d.add_edge(2, 5, 10, 0, GuardPredicate{{{1, 0}}}, 1);
    d.add_edge(3, 5, 10, 0, GuardPredicate{{{1, 1}}}, 1);
    d.add_edge(4, 5, 20, 0);

    cpu.reset();
    net.reset();
    cpu.on_job_registered(d, 1'000'000);
    net.on_job_registered(d, 1'000'000);
    cpu.on_task_ready(ReadyTaskRef{1, 4, 1000, 0, 0});
    net.on_message_ready(ReadyMessageRef{1, 1, 4, 50, 0, 1000, 0, 0});

    // Resolve branch to light arm (1), pruning task 2 and edges (1,2),(2,5).
    const std::set<std::pair<TaskId, TaskId>> pe = {{1, 2}, {2, 5}};
    const std::set<TaskId> pt = {2};
    cpu.on_branch_resolved(1, d, 1'000'000, pe, pt);
    net.on_branch_resolved(1, d, 1'000'000, pe, pt);

    const auto picked_task = cpu.select_next_task(10);
    ASSERT_TRUE(picked_task.has_value());
    EXPECT_EQ(picked_task->task_id, 4u);
    const auto picked_msg = net.select_next_message(10);
    ASSERT_TRUE(picked_msg.has_value());
    EXPECT_EQ(picked_msg->src_task_id, 1u);
    EXPECT_EQ(picked_msg->dst_task_id, 4u);
}

TEST(M9Tests, PreemptiveNetworkViewRefreshWhenCoresBusy) {
    RecordingCPUScheduler cpu;
    FIFONetworkScheduler net;
    SimulationEngine eng(1, cpu, 1'000'000, net, 2);
    eng.set_exec_mode(ExecMode::Preemptive);

    // Job 1 occupies the single core from t=0..100; Job 2 arrives at t=10
    // with an earlier deadline while the core is busy.
    DAG j1(1, 0, 500);
    j1.add_task(1, 100);
    DAG j2(2, 10, 200);
    j2.add_task(1, 30);

    eng.add_dag(j1);
    eng.add_dag(j2);
    const SimulationResult res = eng.run();

    EXPECT_TRUE(res.all_tasks_completed);
    EXPECT_EQ(cpu.last_num_channels_, 2u);
    EXPECT_GE(cpu.update_calls_, 2u);
    EXPECT_GE(res.metrics.cpu_preemptions, 1u);
}

TEST(M9Tests, AnalyticalBoundsLinearAndForkJoin) {
    // 1. Linear chain: 1(50) --(30 bits @ 1Mbps, L=10)--> 2(40) --(20, L=5)--> 3(10)
    // len = 50 + 40 + 40 + 25 + 10 = 165
    DAG lin(1, 0, 200);
    lin.add_task(1, 50);
    lin.add_task(2, 40);
    lin.add_task(3, 10);
    lin.add_edge(1, 2, 30, 10);
    lin.add_edge(2, 3, 20, 5);

    const CDAGAnalyticalBounds b_lin = compute_cdag_bounds(lin, 1'000'000, 2, 1);
    EXPECT_EQ(b_lin.worst_case_critical_path_us, 165);
    EXPECT_EQ(b_lin.worst_case_cpu_volume_us, 100);
    EXPECT_EQ(b_lin.worst_case_net_volume_us, 50);
    EXPECT_EQ(b_lin.cp_cpu_on_critical_path_us, 100);
    EXPECT_EQ(b_lin.cp_net_on_critical_path_us, 50);
    EXPECT_EQ(b_lin.isolated_lower_bound_us, 165);
    EXPECT_EQ(b_lin.isolated_cpu_upper_bound_us, 165);
    EXPECT_EQ(b_lin.isolated_comm_upper_bound_us, 165);
    EXPECT_TRUE(b_lin.exact_branch_enumeration);
    EXPECT_TRUE(b_lin.isolated_bound_meets_deadline);

    FIFOScheduler cpu;
    FIFONetworkScheduler net;
    SimulationEngine eng_lin(2, cpu, 1'000'000, net, 1);
    eng_lin.add_dag(lin);
    const SimulationResult r_lin = eng_lin.run();
    const TimeUs obs_lin = r_lin.job_records.at(1).completion_time_us;
    EXPECT_EQ(obs_lin, 165);
    EXPECT_LE(b_lin.isolated_lower_bound_us, obs_lin);
    EXPECT_LE(obs_lin, b_lin.isolated_comm_upper_bound_us);

    // 2. Parallel fork-join:
    // 1(10) -> 2(100) [M=20, L=0], 1(10) -> 3(60) [M=40, L=0], 2->4(10) [0], 3->4(10) [0]
    // len = 10 + 20 + 100 + 10 = 140
    // vol_cpu = 180, cp_cpu = 120 -> diff = 60 -> ceil(60 / 2) = 30
    // vol_net = 60,  cp_net = 20  -> diff = 40 -> ceil(40 / 1) = 40
    // cpu_ub = 140 + 30 = 170, comm_ub = 170 + 40 = 210
    DAG fj(2, 0, 200);
    fj.add_task(1, 10);
    fj.add_task(2, 100);
    fj.add_task(3, 60);
    fj.add_task(4, 10);
    fj.add_edge(1, 2, 20, 0);
    fj.add_edge(1, 3, 40, 0);
    fj.add_edge(2, 4, 0, 0);
    fj.add_edge(3, 4, 0, 0);

    const CDAGAnalyticalBounds b_fj = compute_cdag_bounds(fj, 1'000'000, 2, 1);
    EXPECT_EQ(b_fj.worst_case_critical_path_us, 140);
    EXPECT_EQ(b_fj.worst_case_cpu_volume_us, 180);
    EXPECT_EQ(b_fj.worst_case_net_volume_us, 60);
    EXPECT_EQ(b_fj.cp_cpu_on_critical_path_us, 120);
    EXPECT_EQ(b_fj.cp_net_on_critical_path_us, 20);
    EXPECT_EQ(b_fj.isolated_cpu_upper_bound_us, 170);
    EXPECT_EQ(b_fj.isolated_comm_upper_bound_us, 210);
    EXPECT_FALSE(b_fj.isolated_bound_meets_deadline);

    SimulationEngine eng_fj(2, cpu, 1'000'000, net, 1);
    eng_fj.add_dag(fj);
    const SimulationResult r_fj = eng_fj.run();
    const TimeUs obs_fj = r_fj.job_records.at(2).completion_time_us;
    EXPECT_GE(obs_fj, b_fj.isolated_lower_bound_us);
    EXPECT_LE(obs_fj, b_fj.isolated_comm_upper_bound_us);
}

TEST(M9Tests, AnalyticalBoundsConditionalExactEnumeration) {
    // Mutually-exclusive diamond: B(10) selects Heavy H(200) or Light L(30) -> J(10).
    // Exact enumeration must NOT sum H + L into worst_case_cpu_volume_us.
    DAG cdag(1, 0, 400);
    cdag.add_branch_task(1, 10, 2);
    cdag.add_task(2, 200, GuardPredicate{{{1, 0}}});
    cdag.add_task(3, 30, GuardPredicate{{{1, 1}}});
    cdag.add_task(4, 10);
    cdag.add_edge(1, 2, 20, 5, GuardPredicate{{{1, 0}}});
    cdag.add_edge(1, 3, 10, 5, GuardPredicate{{{1, 1}}});
    cdag.add_edge(2, 4, 15, 0, GuardPredicate{{{1, 0}}}, 1);
    cdag.add_edge(3, 4, 10, 0, GuardPredicate{{{1, 1}}}, 1);

    const CDAGAnalyticalBounds b = compute_cdag_bounds(cdag, 1'000'000, 2, 1);
    EXPECT_TRUE(b.exact_branch_enumeration);
    EXPECT_EQ(b.worst_case_cpu_volume_us, 220);  // 10 + 200 + 10 (NOT 250)
    EXPECT_EQ(b.worst_case_net_volume_us, 35);   // 20 + 15 (NOT 55)
    EXPECT_EQ(b.worst_case_critical_path_us, 260);  // 10 + 25 + 200 + 15 + 10
    EXPECT_EQ(b.isolated_comm_upper_bound_us, 260);
    EXPECT_TRUE(b.isolated_bound_meets_deadline);

    // Verify lb <= observed <= ub on both branch outcomes and random c-DAGs.
    for (BranchOutcome o : {0u, 1u}) {
        FIFOScheduler cpu;
        FIFONetworkScheduler net;
        SimulationEngine eng(2, cpu, 1'000'000, net, 1);
        eng.add_dag(cdag, BranchOutcomeMap{{1, o}});
        const SimulationResult r = eng.run();
        const TimeUs obs = r.job_records.at(1).completion_time_us;
        EXPECT_LE(obs, b.isolated_comm_upper_bound_us);
        if (o == 0u) {
            EXPECT_EQ(obs, b.isolated_lower_bound_us);
        }
    }

    RandomCDAGConfig rc;
    rc.num_branches = 3;
    rc.include_nested_branch = true;
    rc.parallel_width = 2;
    const GeneratedJob gjob = generate_random_cdag(1, 0, rc, 77);
    const CDAGAnalyticalBounds rb =
        compute_cdag_bounds(gjob.dag, rc.bandwidth_bps, 2, 1);
    EXPECT_TRUE(rb.exact_branch_enumeration);
    FIFOScheduler cpu;
    FIFONetworkScheduler net;
    SimulationEngine reng(2, cpu, rc.bandwidth_bps, net, 1);
    reng.add_dag(gjob.dag, gjob.outcomes);
    const SimulationResult rr = reng.run();
    const TimeUs robs = rr.job_records.at(1).completion_time_us;
    EXPECT_LE(robs, rb.isolated_comm_upper_bound_us);
}

TEST(M9Tests, AnalyticalBoundsRejectsInvalidInputs) {
    DAG valid(1, 0, 100);
    valid.add_task(1, 20);
    EXPECT_THROW(compute_cdag_bounds(valid, 1'000'000, 0, 1), std::invalid_argument);
    EXPECT_THROW(compute_cdag_bounds(valid, 1'000'000, 1, 0), std::invalid_argument);

    DAG empty(2, 0, 100);
    EXPECT_THROW(compute_cdag_bounds(empty, 1'000'000, 1, 1), std::invalid_argument);

    DAG net_dag(3, 0, 100);
    net_dag.add_task(1, 10);
    net_dag.add_task(2, 10);
    net_dag.add_edge(1, 2, 50, 0);
    EXPECT_THROW(compute_cdag_bounds(net_dag, 0, 1, 1), std::invalid_argument);
}

}  // namespace
}  // namespace sim
