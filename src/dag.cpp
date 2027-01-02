#include "sim/dag.hpp"

#include <algorithm>
#include <limits>
#include <map>
#include <queue>
#include <set>
#include <stdexcept>
#include <unordered_set>
#include <utility>

namespace sim {

namespace {

bool is_valid_guard_syntax(
    const GuardPredicate& guard,
    const std::unordered_map<TaskId, std::size_t>& task_index,
    const std::vector<Task>& tasks,
    const std::string& owner_label,
    std::string& error_out) {
    std::set<TaskId> seen_vars;
    for (const GuardLiteral& lit : guard.literals) {
        const auto it = task_index.find(lit.branch_task_id);
        if (it == task_index.end()) {
            error_out = owner_label + " guard references unknown branch task ID: " +
                        std::to_string(lit.branch_task_id);
            return false;
        }
        const Task& branch_task = tasks[it->second];
        if (!branch_task.is_branch_node) {
            error_out = owner_label + " guard references non-branch task ID: " +
                        std::to_string(lit.branch_task_id);
            return false;
        }
        if (lit.expected_outcome >= branch_task.num_branches) {
            error_out = owner_label + " guard outcome " +
                        std::to_string(lit.expected_outcome) +
                        " out of range for branch task " +
                        std::to_string(lit.branch_task_id) + " (num_branches=" +
                        std::to_string(branch_task.num_branches) + ").";
            return false;
        }
        if (!seen_vars.insert(lit.branch_task_id).second) {
            error_out = owner_label +
                        " guard contains duplicate/contradictory literal for branch task ID: " +
                        std::to_string(lit.branch_task_id);
            return false;
        }
    }
    return true;
}

// Returns true iff `target` is reachable from `start` via directed edges (including
// start == target).
bool is_reachable(TaskId start, TaskId target,
                  const std::unordered_map<TaskId, std::vector<TaskId>>& adj) {
    if (start == target) {
        return true;
    }
    std::unordered_set<TaskId> visited;
    std::queue<TaskId> q;
    q.push(start);
    visited.insert(start);
    while (!q.empty()) {
        const TaskId u = q.front();
        q.pop();
        const auto it = adj.find(u);
        if (it == adj.end()) {
            continue;
        }
        for (TaskId v : it->second) {
            if (v == target) {
                return true;
            }
            if (visited.insert(v).second) {
                q.push(v);
            }
        }
    }
    return false;
}

}  // namespace

DAG::DAG(JobId job_id, TimeUs release_time_us, TimeUs relative_deadline_us)
    : job_id_(job_id),
      release_time_us_(release_time_us),
      relative_deadline_us_(relative_deadline_us) {}

DAG::DAG(JobId job_id, TimeUs release_time_us)
    : job_id_(job_id),
      release_time_us_(release_time_us),
      relative_deadline_us_(
          (release_time_us >= 0 &&
           release_time_us < std::numeric_limits<TimeUs>::max())
              ? (std::numeric_limits<TimeUs>::max() - release_time_us)
              : 1) {}

void DAG::set_weight(std::uint32_t w) {
    if (w == 0) {
        throw std::invalid_argument("DAG::set_weight: weight must be >= 1.");
    }
    weight_ = w;
}

void DAG::set_edge_hop_count(TaskId src, TaskId dst, std::uint32_t hop_count) {
    if (hop_count == 0) {
        throw std::invalid_argument("DAG::set_edge_hop_count: hop_count must be >= 1.");
    }
    bool found = false;
    for (Edge& e : edges_) {
        if (e.src == src && e.dst == dst) {
            e.hop_count = hop_count;
            found = true;
        }
    }
    if (!found) {
        throw std::invalid_argument("DAG::set_edge_hop_count: edge not found.");
    }
    for (Edge& e : out_edges_.at(src)) {
        if (e.dst == dst) {
            e.hop_count = hop_count;
        }
    }
    for (Edge& e : in_edges_.at(dst)) {
        if (e.src == src) {
            e.hop_count = hop_count;
        }
    }
}

TimeUs DAG::absolute_deadline_us() const {
    if (release_time_us_ < 0) {
        throw std::invalid_argument(
            "Cannot compute absolute deadline for negative release time: " +
            std::to_string(release_time_us_));
    }
    if (relative_deadline_us_ <= 0) {
        throw std::invalid_argument(
            "Cannot compute absolute deadline for non-positive relative deadline: " +
            std::to_string(relative_deadline_us_));
    }
    if (relative_deadline_us_ > std::numeric_limits<TimeUs>::max() - release_time_us_) {
        throw std::overflow_error(
            "Absolute deadline overflow: release_time_us=" +
            std::to_string(release_time_us_) + " + relative_deadline_us=" +
            std::to_string(relative_deadline_us_) + " exceeds TimeUs::max.");
    }
    return release_time_us_ + relative_deadline_us_;
}

void DAG::add_task(TaskId id, TimeUs exec_time_us) {
    add_task(id, exec_time_us, GuardPredicate{});
}

void DAG::add_task(TaskId id, TimeUs exec_time_us, GuardPredicate guard) {
    if (task_index_.find(id) != task_index_.end()) {
        duplicate_errors_.push_back("Duplicate task ID: " + std::to_string(id));
        return;
    }
    const std::size_t idx = tasks_.size();
    tasks_.push_back(Task{id, exec_time_us, false, 0, std::move(guard), std::nullopt, std::nullopt});
    task_index_[id] = idx;
    adj_[id] = {};
    out_edges_[id] = {};
    in_edges_[id] = {};
    in_degree_[id] = 0;
}

void DAG::add_branch_task(TaskId id, TimeUs exec_time_us, std::uint32_t num_branches,
                          GuardPredicate guard) {
    if (task_index_.find(id) != task_index_.end()) {
        duplicate_errors_.push_back("Duplicate task ID: " + std::to_string(id));
        return;
    }
    const std::size_t idx = tasks_.size();
    tasks_.push_back(Task{id, exec_time_us, true, num_branches, std::move(guard), std::nullopt, std::nullopt});
    task_index_[id] = idx;
    adj_[id] = {};
    out_edges_[id] = {};
    in_edges_[id] = {};
    in_degree_[id] = 0;
}

void DAG::add_edge(TaskId src, TaskId dst) {
    add_edge(src, dst, 0, 0, GuardPredicate{}, std::nullopt);
}

void DAG::add_edge(TaskId src, TaskId dst, Bits message_size_bits, TimeUs prop_latency_us) {
    add_edge(src, dst, message_size_bits, prop_latency_us, GuardPredicate{}, std::nullopt);
}

void DAG::add_edge(TaskId src, TaskId dst, Bits message_size_bits, TimeUs prop_latency_us,
                   GuardPredicate guard, std::optional<TaskId> or_group_branch_id) {
    if (task_index_.find(src) == task_index_.end()) {
        throw std::invalid_argument(
            "Cannot add edge: source task ID " + std::to_string(src) +
            " has not been added yet (task-first construction required).");
    }
    if (task_index_.find(dst) == task_index_.end()) {
        throw std::invalid_argument(
            "Cannot add edge: destination task ID " + std::to_string(dst) +
            " has not been added yet (task-first construction required).");
    }
    Edge edge{src, dst, message_size_bits, prop_latency_us,
              std::move(guard), or_group_branch_id};
    edges_.push_back(edge);
    adj_[src].push_back(dst);
    out_edges_[src].push_back(edge);
    in_edges_[dst].push_back(edge);
    ++in_degree_[dst];
}

bool DAG::has_branch_nodes() const {
    for (const Task& t : tasks_) {
        if (t.is_branch_node) {
            return true;
        }
    }
    return false;
}

ValidationResult DAG::validate() const {
    if (release_time_us_ < 0) {
        return ValidationResult::failure(
            "Negative release time: " + std::to_string(release_time_us_));
    }

    if (relative_deadline_us_ <= 0) {
        return ValidationResult::failure(
            "Non-positive relative deadline: " + std::to_string(relative_deadline_us_));
    }

    if (relative_deadline_us_ > std::numeric_limits<TimeUs>::max() - release_time_us_) {
        return ValidationResult::failure(
            "Absolute deadline overflow: release_time_us=" +
            std::to_string(release_time_us_) + " + relative_deadline_us=" +
            std::to_string(relative_deadline_us_) + " exceeds TimeUs::max.");
    }

    if (!duplicate_errors_.empty()) {
        return ValidationResult::failure(duplicate_errors_.front());
    }

    if (tasks_.empty()) {
        return ValidationResult::failure("DAG contains no tasks.");
    }

    for (const Task& t : tasks_) {
        if (t.exec_time_us <= 0) {
            return ValidationResult::failure(
                "Task " + std::to_string(t.id) +
                " has non-positive execution time: " + std::to_string(t.exec_time_us));
        }
        if (t.actual_exec_time_us.has_value() &&
            (*t.actual_exec_time_us <= 0 || *t.actual_exec_time_us > t.exec_time_us)) {
            return ValidationResult::failure(
                "Task " + std::to_string(t.id) +
                " has invalid actual_exec_time_us=" +
                std::to_string(*t.actual_exec_time_us) +
                " (must be in [1, " + std::to_string(t.exec_time_us) + "]).");
        }
        if (t.is_branch_node && t.num_branches < 2) {
            return ValidationResult::failure(
                "Branch task " + std::to_string(t.id) +
                " must have num_branches >= 2, got: " +
                std::to_string(t.num_branches));
        }
        if (!t.is_branch_node && t.num_branches != 0) {
            return ValidationResult::failure(
                "Non-branch task " + std::to_string(t.id) +
                " must have num_branches == 0.");
        }
    }

    std::set<std::pair<TaskId, TaskId>> seen_edges;
    for (const Edge& e : edges_) {
        if (task_index_.find(e.src) == task_index_.end()) {
            return ValidationResult::failure(
                "Edge references unknown source task ID: " + std::to_string(e.src));
        }
        if (task_index_.find(e.dst) == task_index_.end()) {
            return ValidationResult::failure(
                "Edge references unknown destination task ID: " + std::to_string(e.dst));
        }
        if (e.src == e.dst) {
            return ValidationResult::failure(
                "Self-loop detected on task ID: " + std::to_string(e.src));
        }
        if (e.message_size_bits < 0) {
            return ValidationResult::failure(
                "Edge " + std::to_string(e.src) + " -> " + std::to_string(e.dst) +
                " has negative message size: " + std::to_string(e.message_size_bits));
        }
        if (e.prop_latency_us < 0) {
            return ValidationResult::failure(
                "Edge " + std::to_string(e.src) + " -> " + std::to_string(e.dst) +
                " has negative propagation latency: " + std::to_string(e.prop_latency_us));
        }
        const auto key = std::make_pair(e.src, e.dst);
        if (!seen_edges.insert(key).second) {
            return ValidationResult::failure(
                "Duplicate edge detected: " + std::to_string(e.src) + " -> " +
                std::to_string(e.dst));
        }
    }

    // Kahn's algorithm for acyclicity verification (before reachability checks).
    std::unordered_map<TaskId, std::size_t> remaining = in_degree_;
    std::priority_queue<TaskId, std::vector<TaskId>, std::greater<TaskId>> ready;
    for (const Task& t : tasks_) {
        if (remaining.at(t.id) == 0) {
            ready.push(t.id);
        }
    }

    std::size_t visited = 0;
    while (!ready.empty()) {
        const TaskId u = ready.top();
        ready.pop();
        ++visited;
        const auto it = adj_.find(u);
        if (it != adj_.end()) {
            for (TaskId v : it->second) {
                if (--remaining[v] == 0) {
                    ready.push(v);
                }
            }
        }
    }

    if (visited != tasks_.size()) {
        return ValidationResult::failure("DAG contains a cycle.");
    }

    // Validate task guards (syntax + causal validity).
    std::string guard_err;
    for (const Task& t : tasks_) {
        if (!is_valid_guard_syntax(t.guard, task_index_, tasks_,
                                   "Task " + std::to_string(t.id), guard_err)) {
            return ValidationResult::failure(guard_err);
        }
        for (const GuardLiteral& lit : t.guard.literals) {
            if (is_reachable(t.id, lit.branch_task_id, adj_)) {
                return ValidationResult::failure(
                    "Circular/causal guard violation: task " + std::to_string(t.id) +
                    " depends on branch task " + std::to_string(lit.branch_task_id) +
                    " which is itself or a descendant.");
            }
        }
    }

    // Validate edge guards (syntax, causal validity, endpoint consistency) and
    // collect OR-groups keyed by (dst, branch_task_id).
    std::map<std::pair<TaskId, TaskId>, std::vector<BranchOutcome>> or_groups;
    for (const Edge& e : edges_) {
        const std::string elabel =
            "Edge " + std::to_string(e.src) + " -> " + std::to_string(e.dst);
        if (!is_valid_guard_syntax(e.guard, task_index_, tasks_, elabel, guard_err)) {
            return ValidationResult::failure(guard_err);
        }
        for (const GuardLiteral& lit : e.guard.literals) {
            if (is_reachable(e.dst, lit.branch_task_id, adj_)) {
                return ValidationResult::failure(
                    "Circular/causal guard violation: " + elabel +
                    " depends on branch task " + std::to_string(lit.branch_task_id) +
                    " which is its destination or a descendant.");
            }
        }
        const Task& src_task = tasks_[task_index_.at(e.src)];
        const Task& dst_task = tasks_[task_index_.at(e.dst)];
        if (!e.guard.implies(src_task.guard)) {
            return ValidationResult::failure(
                "Endpoint guard mismatch: " + elabel +
                " guard must imply source task " + std::to_string(e.src) + " guard.");
        }
        if (!e.guard.implies(dst_task.guard)) {
            return ValidationResult::failure(
                "Endpoint guard mismatch: " + elabel +
                " guard must imply destination task " + std::to_string(e.dst) + " guard.");
        }

        if (e.or_group_branch_id.has_value()) {
            const TaskId bid = *e.or_group_branch_id;
            const auto bit = task_index_.find(bid);
            if (bit == task_index_.end() || !tasks_[bit->second].is_branch_node) {
                return ValidationResult::failure(
                    elabel + " OR-group references invalid/non-branch task ID: " +
                    std::to_string(bid));
            }
            bool found_lit = false;
            BranchOutcome outcome = 0;
            for (const GuardLiteral& lit : e.guard.literals) {
                if (lit.branch_task_id == bid) {
                    found_lit = true;
                    outcome = lit.expected_outcome;
                    break;
                }
            }
            if (!found_lit) {
                return ValidationResult::failure(
                    elabel + " belongs to OR-group for branch task " +
                    std::to_string(bid) +
                    " but its guard has no literal on that branch variable.");
            }
            or_groups[std::make_pair(e.dst, bid)].push_back(outcome);
        }
    }

    // Validate each OR-group is mutually exclusive and exhaustive.
    for (const auto& kv : or_groups) {
        const TaskId dst_id = kv.first.first;
        const TaskId bid = kv.first.second;
        const std::uint32_t num_branches = tasks_[task_index_.at(bid)].num_branches;
        std::set<BranchOutcome> seen_outcomes;
        for (BranchOutcome o : kv.second) {
            if (!seen_outcomes.insert(o).second) {
                return ValidationResult::failure(
                    "OR-group on task " + std::to_string(dst_id) + " for branch " +
                    std::to_string(bid) + " has duplicate outcome: " +
                    std::to_string(o));
            }
        }
        if (seen_outcomes.size() != static_cast<std::size_t>(num_branches)) {
            return ValidationResult::failure(
                "OR-group on task " + std::to_string(dst_id) + " for branch " +
                std::to_string(bid) + " is not exhaustive (expected " +
                std::to_string(num_branches) + " mutually exclusive outcomes, got " +
                std::to_string(seen_outcomes.size()) + ").");
        }
    }

    return ValidationResult::success();
}

std::vector<TaskId> DAG::topological_order() const {
    const ValidationResult vr = validate();
    if (!vr.ok) {
        throw std::invalid_argument("Invalid DAG: " + vr.error);
    }

    std::unordered_map<TaskId, std::size_t> remaining = in_degree_;
    std::priority_queue<TaskId, std::vector<TaskId>, std::greater<TaskId>> ready;
    for (const Task& t : tasks_) {
        if (remaining.at(t.id) == 0) {
            ready.push(t.id);
        }
    }

    std::vector<TaskId> order;
    order.reserve(tasks_.size());
    while (!ready.empty()) {
        const TaskId u = ready.top();
        ready.pop();
        order.push_back(u);
        const auto it = adj_.find(u);
        if (it != adj_.end()) {
            for (TaskId v : it->second) {
                if (--remaining[v] == 0) {
                    ready.push(v);
                }
            }
        }
    }

    return order;
}

const std::vector<TaskId>& DAG::successors(TaskId id) const {
    const auto it = adj_.find(id);
    if (it == adj_.end()) {
        return empty_successors_;
    }
    return it->second;
}

const std::vector<Edge>& DAG::outgoing_edges(TaskId id) const {
    const auto it = out_edges_.find(id);
    if (it == out_edges_.end()) {
        return empty_edges_;
    }
    return it->second;
}

const std::vector<Edge>& DAG::incoming_edges(TaskId id) const {
    const auto it = in_edges_.find(id);
    if (it == in_edges_.end()) {
        return empty_edges_;
    }
    return it->second;
}

std::size_t DAG::in_degree(TaskId id) const {
    const auto it = in_degree_.find(id);
    if (it == in_degree_.end()) {
        throw std::out_of_range("Unknown task ID: " + std::to_string(id));
    }
    return it->second;
}

const Task& DAG::task(TaskId id) const {
    const auto it = task_index_.find(id);
    if (it == task_index_.end()) {
        throw std::out_of_range("Unknown task ID: " + std::to_string(id));
    }
    return tasks_[it->second];
}

void DAG::set_task_core(TaskId id, CoreId core_id) {
    const auto it = task_index_.find(id);
    if (it == task_index_.end()) {
        throw std::out_of_range("Unknown task ID: " + std::to_string(id));
    }
    tasks_[it->second].pinned_core = core_id;
}

void DAG::set_task_actual_exec_time(TaskId id, TimeUs actual_us) {
    const auto it = task_index_.find(id);
    if (it == task_index_.end()) {
        throw std::out_of_range("Unknown task ID: " + std::to_string(id));
    }
    tasks_[it->second].actual_exec_time_us = actual_us;
}

}  // namespace sim
