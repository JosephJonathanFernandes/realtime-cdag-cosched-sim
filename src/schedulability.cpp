#include "sim/schedulability.hpp"

#include <algorithm>
#include <cstddef>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "sim/network_manager.hpp"

namespace sim {

namespace {

constexpr std::size_t kMaxBranchCombinations = 4096;

TimeUs checked_add(TimeUs a, TimeUs b, const char* context) {
    if (b > 0 && a > std::numeric_limits<TimeUs>::max() - b) {
        throw std::overflow_error(std::string("Overflow in schedulability ") + context);
    }
    if (b < 0 && a < std::numeric_limits<TimeUs>::min() - b) {
        throw std::overflow_error(std::string("Underflow in schedulability ") + context);
    }
    return a + b;
}

TimeUs ceil_div_nonneg(TimeUs num, std::uint32_t den) {
    if (num <= 0) {
        return 0;
    }
    const TimeUs d = static_cast<TimeUs>(den);
    return (num - 1) / d + 1;
}

bool guard_true_for_outcomes(const GuardPredicate& guard,
                             const std::map<TaskId, BranchOutcome>& outcomes) {
    for (const GuardLiteral& lit : guard.literals) {
        const auto it = outcomes.find(lit.branch_task_id);
        if (it == outcomes.end() || it->second != lit.expected_outcome) {
            return false;
        }
    }
    return true;
}

struct SubgraphStats {
    TimeUs len_us = 0;
    TimeUs cp_cpu_us = 0;
    TimeUs cp_net_us = 0;
    TimeUs vol_cpu_us = 0;
    TimeUs vol_net_us = 0;
};

SubgraphStats evaluate_subgraph(
    const DAG& dag,
    const std::vector<TaskId>& topo,
    BitsPerSec bandwidth_bps,
    CommMode comm_mode,
    const std::set<TaskId>& active_tasks,
    const std::set<std::pair<TaskId, TaskId>>& active_edges) {
    SubgraphStats stats;

    for (TaskId u : topo) {
        if (active_tasks.find(u) == active_tasks.end()) {
            continue;
        }
        stats.vol_cpu_us = checked_add(stats.vol_cpu_us, dag.task(u).exec_time_us, "vol_cpu");
    }

    auto edge_costs = [&](const Edge& e) -> std::pair<TimeUs, TimeUs> {
        const Task& src_t = dag.task(e.src);
        const Task& dst_t = dag.task(e.dst);
        const bool is_local =
            (comm_mode == CommMode::LocalityAware &&
             src_t.pinned_core.has_value() &&
             dst_t.pinned_core.has_value() &&
             *src_t.pinned_core == *dst_t.pinned_core);
        if (is_local) {
            return {0, 0};
        }
        TimeUs t_ser = 0;
        if (e.message_size_bits > 0) {
            t_ser = compute_serialization_time_us(e.message_size_bits, bandwidth_bps);
        }
        return {t_ser, e.prop_latency_us};
    };

    for (const Edge& e : dag.edges()) {
        if (active_edges.find({e.src, e.dst}) == active_edges.end()) {
            continue;
        }
        const auto costs = edge_costs(e);
        stats.vol_net_us = checked_add(stats.vol_net_us, costs.first, "vol_net");
    }

    struct NodeDP {
        TimeUs len = 0;
        TimeUs cp_cpu = 0;
        TimeUs cp_net = 0;
    };
    std::map<TaskId, NodeDP> dp;

    for (auto it = topo.rbegin(); it != topo.rend(); ++it) {
        const TaskId u = *it;
        if (active_tasks.find(u) == active_tasks.end()) {
            continue;
        }
        const Task& task = dag.task(u);

        bool has_out = false;
        TimeUs best_after = 0;
        TimeUs best_succ_cpu = 0;
        TimeUs best_succ_net = 0;

        for (const Edge& e : dag.outgoing_edges(u)) {
            if (active_edges.find({e.src, e.dst}) == active_edges.end()) {
                continue;
            }
            const auto costs = edge_costs(e);
            const TimeUs t_tx = checked_add(costs.first, costs.second, "t_tx");
            const NodeDP& dst_dp = dp.at(e.dst);
            const TimeUs cand_after = checked_add(t_tx, dst_dp.len, "cand_after");
            const TimeUs cand_cpu = dst_dp.cp_cpu;
            const TimeUs cand_net = checked_add(costs.first, dst_dp.cp_net, "cand_net");

            if (!has_out || cand_after > best_after ||
                (cand_after == best_after &&
                 (cand_cpu < best_succ_cpu ||
                  (cand_cpu == best_succ_cpu && cand_net < best_succ_net)))) {
                best_after = cand_after;
                best_succ_cpu = cand_cpu;
                best_succ_net = cand_net;
                has_out = true;
            }
        }

        NodeDP cur;
        cur.len = checked_add(task.exec_time_us, best_after, "node len");
        cur.cp_cpu = checked_add(task.exec_time_us, best_succ_cpu, "node cp_cpu");
        cur.cp_net = best_succ_net;
        dp[u] = cur;

        if (cur.len > stats.len_us ||
            (cur.len == stats.len_us &&
             (cur.cp_cpu < stats.cp_cpu_us ||
              (cur.cp_cpu == stats.cp_cpu_us && cur.cp_net < stats.cp_net_us)))) {
            stats.len_us = cur.len;
            stats.cp_cpu_us = cur.cp_cpu;
            stats.cp_net_us = cur.cp_net;
        }
    }

    return stats;
}

void accumulate_bounds(CDAGAnalyticalBounds& bounds,
                       const SubgraphStats& s,
                       std::uint32_t num_cores,
                       std::uint32_t num_channels) {
    if (s.len_us > bounds.worst_case_critical_path_us) {
        bounds.worst_case_critical_path_us = s.len_us;
        bounds.cp_cpu_on_critical_path_us = s.cp_cpu_us;
        bounds.cp_net_on_critical_path_us = s.cp_net_us;
    }
    bounds.worst_case_cpu_volume_us = std::max(bounds.worst_case_cpu_volume_us, s.vol_cpu_us);
    bounds.worst_case_net_volume_us = std::max(bounds.worst_case_net_volume_us, s.vol_net_us);

    const TimeUs cpu_int = ceil_div_nonneg(s.vol_cpu_us - s.cp_cpu_us, num_cores);
    const TimeUs net_int = ceil_div_nonneg(s.vol_net_us - s.cp_net_us, num_channels);
    const TimeUs cpu_ub = checked_add(s.len_us, cpu_int, "cpu_ub");
    const TimeUs comm_ub = checked_add(cpu_ub, net_int, "comm_ub");

    bounds.isolated_cpu_upper_bound_us = std::max(bounds.isolated_cpu_upper_bound_us, cpu_ub);
    bounds.isolated_comm_upper_bound_us = std::max(bounds.isolated_comm_upper_bound_us, comm_ub);
}

}  // namespace

CDAGAnalyticalBounds compute_cdag_bounds(
    const DAG& dag,
    BitsPerSec bandwidth_bps,
    std::uint32_t num_cores,
    std::uint32_t num_channels,
    CommMode comm_mode) {
    if (num_cores == 0) {
        throw std::invalid_argument("compute_cdag_bounds: num_cores must be >= 1.");
    }
    if (num_channels == 0) {
        throw std::invalid_argument("compute_cdag_bounds: num_channels must be >= 1.");
    }
    const ValidationResult vr = dag.validate();
    if (!vr.ok) {
        throw std::invalid_argument("compute_cdag_bounds: invalid DAG: " + vr.error);
    }
    for (const Edge& e : dag.edges()) {
        if ((e.message_size_bits > 0 || e.prop_latency_us > 0) && bandwidth_bps <= 0) {
            throw std::invalid_argument(
                "compute_cdag_bounds: bandwidth_bps must be > 0 when any edge has M > 0 or L > 0.");
        }
    }

    const std::vector<TaskId> topo = dag.topological_order();

    // Collect branch nodes and determine whether exact enumeration fits budget.
    std::vector<Task> branches;
    for (TaskId tid : topo) {
        const Task& t = dag.task(tid);
        if (t.is_branch_node) {
            branches.push_back(t);
        }
    }

    std::size_t combos = 1;
    bool can_enumerate = true;
    for (const Task& bt : branches) {
        if (bt.num_branches == 0 ||
            combos > kMaxBranchCombinations / static_cast<std::size_t>(bt.num_branches)) {
            can_enumerate = false;
            break;
        }
        combos *= static_cast<std::size_t>(bt.num_branches);
    }

    CDAGAnalyticalBounds bounds;
    bounds.exact_branch_enumeration = can_enumerate;

    if (!can_enumerate) {
        // Conservative all-active fallback when branch combinations exceed budget.
        std::set<TaskId> all_tasks;
        for (TaskId tid : topo) {
            all_tasks.insert(tid);
        }
        std::set<std::pair<TaskId, TaskId>> all_edges;
        for (const Edge& e : dag.edges()) {
            all_edges.insert({e.src, e.dst});
        }
        const SubgraphStats s =
            evaluate_subgraph(dag, topo, bandwidth_bps, comm_mode, all_tasks, all_edges);
        accumulate_bounds(bounds, s, num_cores, num_channels);
    } else {
        std::map<TaskId, BranchOutcome> outcomes;
        auto dfs = [&](auto&& self, std::size_t idx) -> void {
            if (idx == branches.size()) {
                std::set<TaskId> active_tasks;
                for (TaskId tid : topo) {
                    if (guard_true_for_outcomes(dag.task(tid).guard, outcomes)) {
                        active_tasks.insert(tid);
                    }
                }
                std::set<std::pair<TaskId, TaskId>> active_edges;
                for (const Edge& e : dag.edges()) {
                    if (active_tasks.find(e.src) != active_tasks.end() &&
                        active_tasks.find(e.dst) != active_tasks.end() &&
                        guard_true_for_outcomes(e.guard, outcomes)) {
                        active_edges.insert({e.src, e.dst});
                    }
                }
                const SubgraphStats s = evaluate_subgraph(
                    dag, topo, bandwidth_bps, comm_mode, active_tasks, active_edges);
                accumulate_bounds(bounds, s, num_cores, num_channels);
                return;
            }
            const Task& bt = branches[idx];
            for (BranchOutcome o = 0; o < bt.num_branches; ++o) {
                outcomes[bt.id] = o;
                self(self, idx + 1);
            }
        };
        dfs(dfs, 0);
    }

    bounds.isolated_lower_bound_us = bounds.worst_case_critical_path_us;
    bounds.isolated_bound_meets_deadline =
        (bounds.isolated_comm_upper_bound_us <= dag.relative_deadline_us());
    return bounds;
}

MultiJobRTAResult compute_multi_job_rta(
    const DAG& target,
    const std::vector<DAG>& interfering,
    BitsPerSec bandwidth_bps,
    std::uint32_t num_cores,
    std::uint32_t num_channels,
    CommMode comm_mode) {
    const CDAGAnalyticalBounds tb =
        compute_cdag_bounds(target, bandwidth_bps, num_cores, num_channels, comm_mode);
    TimeUs sum_cpu = 0;
    TimeUs sum_net = 0;
    for (const DAG& other : interfering) {
        if (other.job_id() == target.job_id()) {
            continue;
        }
        const CDAGAnalyticalBounds ob =
            compute_cdag_bounds(other, bandwidth_bps, num_cores, num_channels, comm_mode);
        sum_cpu = checked_add(sum_cpu, ob.worst_case_cpu_volume_us, "rta sum_cpu");
        sum_net = checked_add(sum_net, ob.worst_case_net_volume_us, "rta sum_net");
    }
    MultiJobRTAResult res;
    res.isolated_ub_us = tb.isolated_comm_upper_bound_us;
    res.cpu_interference_us = ceil_div_nonneg(sum_cpu, num_cores);
    res.net_interference_us = ceil_div_nonneg(sum_net, num_channels);
    res.multi_job_ub_us = checked_add(
        res.isolated_ub_us,
        checked_add(res.cpu_interference_us, res.net_interference_us, "rta int"),
        "rta total");
    res.meets_deadline = (res.multi_job_ub_us <= target.relative_deadline_us());
    return res;
}

}  // namespace sim
