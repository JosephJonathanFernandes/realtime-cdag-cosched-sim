#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include "sim/types.hpp"

namespace sim {

struct ValidationResult {
    bool ok = true;
    std::string error;

    static ValidationResult success() { return ValidationResult{true, ""}; }
    static ValidationResult failure(std::string msg) {
        return ValidationResult{false, std::move(msg)};
    }
};

class DAG {
public:
    DAG(JobId job_id, TimeUs release_time_us);

    void add_task(TaskId id, TimeUs exec_time_us);
    void add_edge(TaskId src, TaskId dst);

    JobId job_id() const { return job_id_; }
    TimeUs release_time_us() const { return release_time_us_; }

    const std::vector<Task>& tasks() const { return tasks_; }
    const std::vector<Edge>& edges() const { return edges_; }

    // Validates structural and timing invariants:
    // - release_time_us >= 0
    // - non-empty task set, unique task IDs, exec_time_us > 0
    // - edge endpoints exist, no self-loops, no duplicate edges
    // - acyclic graph (checked via Kahn's algorithm)
    ValidationResult validate() const;

    // Returns a deterministic topological ordering of task IDs (sorted by task_id
    // among zero-in-degree nodes). Throws std::invalid_argument if DAG is invalid.
    std::vector<TaskId> topological_order() const;

    const std::vector<TaskId>& successors(TaskId id) const;
    std::size_t in_degree(TaskId id) const;
    const Task& task(TaskId id) const;

private:
    JobId job_id_ = 0;
    TimeUs release_time_us_ = 0;

    std::vector<Task> tasks_;
    std::vector<Edge> edges_;

    // Populated lazily or via build_indices() helpers; kept simple for M1.
    std::unordered_map<TaskId, std::size_t> task_index_;
    std::unordered_map<TaskId, std::vector<TaskId>> adj_;
    std::unordered_map<TaskId, std::size_t> in_degree_;
    std::vector<std::string> duplicate_errors_;
    std::vector<TaskId> empty_successors_;
};

}  // namespace sim
