#include "sim/dag.hpp"

#include <algorithm>
#include <queue>
#include <set>
#include <stdexcept>
#include <utility>

namespace sim {

DAG::DAG(JobId job_id, TimeUs release_time_us)
    : job_id_(job_id), release_time_us_(release_time_us) {}

void DAG::add_task(TaskId id, TimeUs exec_time_us) {
    if (task_index_.find(id) != task_index_.end()) {
        duplicate_errors_.push_back("Duplicate task ID: " + std::to_string(id));
        return;
    }
    const std::size_t idx = tasks_.size();
    tasks_.push_back(Task{id, exec_time_us});
    task_index_[id] = idx;
    adj_[id] = {};
    in_degree_[id] = 0;
}

void DAG::add_edge(TaskId src, TaskId dst) {
    edges_.push_back(Edge{src, dst});
    if (task_index_.find(src) != task_index_.end() &&
        task_index_.find(dst) != task_index_.end()) {
        adj_[src].push_back(dst);
        ++in_degree_[dst];
    }
}

ValidationResult DAG::validate() const {
    if (release_time_us_ < 0) {
        return ValidationResult::failure(
            "Negative release time: " + std::to_string(release_time_us_));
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
        const auto key = std::make_pair(e.src, e.dst);
        if (!seen_edges.insert(key).second) {
            return ValidationResult::failure(
                "Duplicate edge detected: " + std::to_string(e.src) + " -> " +
                std::to_string(e.dst));
        }
    }

    // Kahn's algorithm for acyclicity verification.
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

}  // namespace sim
