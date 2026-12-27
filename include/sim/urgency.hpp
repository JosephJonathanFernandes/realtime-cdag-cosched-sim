#pragma once

#include <cstdint>
#include <map>
#include <set>
#include <utility>

#include "sim/dag.hpp"
#include "sim/types.hpp"

namespace sim {

// NOTE ON SEMANTICS:
// All backward-propagated quantities below (W_rem, W_after, LCT, LST, LMD, LMS)
// are ZERO-CONTENTION, critical-path-derived scheduling priority estimates.
// They are NOT guaranteed feasible start or completion times under competing
// jobs or shared CPU/network contention.

struct TaskUrgency {
    TimeUs w_rem_us = 0;       // Remaining critical path INCLUDING C_v
    TimeUs w_after_us = 0;     // Remaining critical path AFTER v finishes (w_rem - C_v)
    TimeUs lct_us = 0;         // Latest permissible completion estimate: d_k - w_after_us
    TimeUs lst_us = 0;         // Latest permissible start estimate:      d_k - w_rem_us
    std::uint32_t hop_level = 0;  // Longest hop count to an active sink (sink = 0)
};

struct EdgeUrgency {
    TimeUs t_tx_us = 0;        // Nominal transfer time T_ser + L (zero contention)
    TimeUs w_rem_us = 0;       // t_tx_us + dst.w_rem_us
    TimeUs lmd_us = 0;         // Latest permissible delivery deadline: dst.lst_us
    TimeUs lms_us = 0;         // Latest permissible tx start estimate: lmd_us - t_tx_us
};

struct DAGUrgencyTable {
    JobId job_id = 0;
    TimeUs absolute_deadline_us = 0;
    std::map<TaskId, TaskUrgency> tasks;
    std::map<std::pair<TaskId, TaskId>, EdgeUrgency> edges;
    std::map<TaskId, std::pair<TaskId, TaskId>> most_urgent_outgoing_edge;
};

// Computes backward-propagated urgencies over the active (unpruned) subgraph of `dag`.
// Pass bandwidth_bps == 0 for CPU-only mode (all edges must have M == 0, L == 0).
// Pass empty pruned sets for static worst-case urgency; pass cumulative pruned sets
// after runtime branch resolution for dynamic branch-adaptive urgency.
DAGUrgencyTable compute_dag_urgency(
    const DAG& dag,
    BitsPerSec bandwidth_bps,
    const std::set<std::pair<TaskId, TaskId>>& pruned_edges = {},
    const std::set<TaskId>& pruned_tasks = {},
    CommMode comm_mode = CommMode::AlwaysNetwork);

}  // namespace sim
