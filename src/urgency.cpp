#include "sim/urgency.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

#include "sim/network_manager.hpp"

namespace sim {

namespace {

TimeUs checked_add(TimeUs a, TimeUs b, const char* context) {
    if (b > 0 && a > std::numeric_limits<TimeUs>::max() - b) {
        throw std::overflow_error(std::string("Overflow in urgency ") + context);
    }
    if (b < 0 && a < std::numeric_limits<TimeUs>::min() - b) {
        throw std::overflow_error(std::string("Underflow in urgency ") + context);
    }
    return a + b;
}

TimeUs checked_sub(TimeUs a, TimeUs b, const char* context) {
    if (b > 0 && a < std::numeric_limits<TimeUs>::min() + b) {
        throw std::overflow_error(std::string("Underflow in urgency ") + context);
    }
    if (b < 0 && a > std::numeric_limits<TimeUs>::max() + b) {
        throw std::overflow_error(std::string("Overflow in urgency ") + context);
    }
    return a - b;
}

}  // namespace

DAGUrgencyTable compute_dag_urgency(
    const DAG& dag,
    BitsPerSec bandwidth_bps,
    const std::set<std::pair<TaskId, TaskId>>& pruned_edges,
    const std::set<TaskId>& pruned_tasks,
    CommMode comm_mode) {
    const ValidationResult vr = dag.validate();
    if (!vr.ok) {
        throw std::invalid_argument(
            "Cannot compute urgency for invalid DAG: " + vr.error);
    }

    DAGUrgencyTable table;
    table.job_id = dag.job_id();
    table.absolute_deadline_us = dag.absolute_deadline_us();

    const std::vector<TaskId> topo = dag.topological_order();

    // Reverse topological order guarantees every active successor is computed
    // before its predecessors.
    for (auto it = topo.rbegin(); it != topo.rend(); ++it) {
        const TaskId u = *it;
        if (pruned_tasks.find(u) != pruned_tasks.end()) {
            continue;
        }
        const Task& task = dag.task(u);

        bool has_active_out = false;
        TimeUs max_w_after = 0;
        std::uint32_t max_succ_hop = 0;
        std::pair<TaskId, TaskId> best_edge{0, 0};
        TimeUs best_lms = std::numeric_limits<TimeUs>::max();

        std::vector<Edge> out = dag.outgoing_edges(u);
        std::sort(out.begin(), out.end(),
                  [](const Edge& a, const Edge& b) { return a.dst < b.dst; });

        for (const Edge& e : out) {
            const auto ekey = std::make_pair(e.src, e.dst);
            if (pruned_edges.find(ekey) != pruned_edges.end() ||
                pruned_tasks.find(e.dst) != pruned_tasks.end()) {
                continue;
            }
            const Task& dst_task = dag.task(e.dst);
            const bool is_local =
                (comm_mode == CommMode::LocalityAware &&
                 task.pinned_core.has_value() &&
                 dst_task.pinned_core.has_value() &&
                 *task.pinned_core == *dst_task.pinned_core);
            TimeUs t_ser = 0;
            TimeUs prop_lat = 0;
            if (!is_local) {
                prop_lat = e.prop_latency_us;
                if (e.message_size_bits > 0) {
                    if (bandwidth_bps <= 0) {
                        throw std::invalid_argument(
                            "Positive bandwidth required to compute urgency for non-zero message.");
                    }
                    t_ser = compute_serialization_time_us(e.message_size_bits, bandwidth_bps);
                }
            }
            const TimeUs t_tx = checked_add(t_ser, prop_lat, "t_tx");
            const TaskUrgency& dst_u = table.tasks.at(e.dst);

            const TimeUs edge_w_rem = checked_add(t_tx, dst_u.w_rem_us, "edge w_rem");
            const TimeUs edge_lmd = dst_u.lst_us;
            const TimeUs edge_lms = checked_sub(edge_lmd, t_tx, "edge lms");

            table.edges[ekey] = EdgeUrgency{t_tx, edge_w_rem, edge_lmd, edge_lms};

            if (!has_active_out || edge_w_rem > max_w_after) {
                max_w_after = edge_w_rem;
            }
            if (!has_active_out || dst_u.hop_level + 1 > max_succ_hop) {
                max_succ_hop = dst_u.hop_level + 1;
            }
            if (!has_active_out || edge_lms < best_lms) {
                best_lms = edge_lms;
                best_edge = ekey;
            }
            has_active_out = true;
        }

        TaskUrgency tu;
        if (!has_active_out) {
            tu.w_after_us = 0;
            tu.w_rem_us = task.exec_time_us;
            tu.lct_us = table.absolute_deadline_us;
            tu.lst_us = checked_sub(tu.lct_us, task.exec_time_us, "sink lst");
            tu.hop_level = 0;
        } else {
            tu.w_after_us = max_w_after;
            tu.w_rem_us = checked_add(task.exec_time_us, max_w_after, "task w_rem");
            tu.lct_us = checked_sub(table.absolute_deadline_us, max_w_after, "task lct");
            tu.lst_us = checked_sub(tu.lct_us, task.exec_time_us, "task lst");
            tu.hop_level = max_succ_hop;
            table.most_urgent_outgoing_edge[u] = best_edge;
        }
        table.tasks[u] = tu;
    }

    return table;
}

}  // namespace sim
