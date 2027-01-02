#pragma once

#include <optional>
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
    // Constructs a DAG with an explicit positive relative deadline D_k.
    // Absolute deadline is d_k = R_k + D_k (integer microseconds).
    DAG(JobId job_id, TimeUs release_time_us, TimeUs relative_deadline_us);

    // Backward-compatible M1 constructor: assigns the largest representable
    // relative deadline (INT64_MAX - R_k) when release_time_us >= 0.
    DAG(JobId job_id, TimeUs release_time_us);

    void add_task(TaskId id, TimeUs exec_time_us);
    void add_task(TaskId id, TimeUs exec_time_us, GuardPredicate guard);
    void add_branch_task(TaskId id, TimeUs exec_time_us, std::uint32_t num_branches,
                         GuardPredicate guard = {});

    // Task-first construction contract: both endpoint tasks (src and dst) must
    // already exist via add_task()/add_branch_task() before calling add_edge().
    // Throws std::invalid_argument without modifying the DAG if either is missing.
    // The 2-arg overload creates a zero-size, zero-latency pure precedence edge.
    void add_edge(TaskId src, TaskId dst);
    void add_edge(TaskId src, TaskId dst, Bits message_size_bits, TimeUs prop_latency_us);
    void add_edge(TaskId src, TaskId dst, Bits message_size_bits, TimeUs prop_latency_us,
                  GuardPredicate guard,
                  std::optional<TaskId> or_group_branch_id = std::nullopt);

    JobId job_id() const { return job_id_; }
    TimeUs release_time_us() const { return release_time_us_; }
    TimeUs relative_deadline_us() const { return relative_deadline_us_; }
    std::uint32_t weight() const { return weight_; }
    void set_weight(std::uint32_t w);

    // Returns absolute deadline d_k = release_time_us_ + relative_deadline_us_.
    // Throws std::invalid_argument if inputs are negative/non-positive and
    // std::overflow_error if the sum overflows TimeUs.
    TimeUs absolute_deadline_us() const;

    const std::vector<Task>& tasks() const { return tasks_; }
    const std::vector<Edge>& edges() const { return edges_; }
    bool has_branch_nodes() const;

    // Validates structural, timing, and conditional invariants:
    // - release_time_us >= 0
    // - relative_deadline_us > 0 and release_time_us + relative_deadline_us fits in TimeUs
    // - non-empty task set, unique task IDs, exec_time_us > 0
    // - edge endpoints exist, no self-loops, no duplicate edges
    // - message_size_bits >= 0 and prop_latency_us >= 0 for every edge
    // - acyclic graph (checked via Kahn's algorithm)
    // - branch nodes have num_branches >= 2
    // - guard literals reference valid branch nodes/outcomes without duplicates
    // - guard causal validity (no guard references itself or any descendant)
    // - endpoint guard consistency (edge guard implies src and dst guards)
    // - OR-groups contain mutually exclusive, exhaustive literals on bound branch var
    ValidationResult validate() const;

    // Returns a deterministic topological ordering of task IDs (sorted by task_id
    // among zero-in-degree nodes). Throws std::invalid_argument if DAG is invalid.
    std::vector<TaskId> topological_order() const;

    const std::vector<TaskId>& successors(TaskId id) const;
    const std::vector<Edge>& outgoing_edges(TaskId id) const;
    const std::vector<Edge>& incoming_edges(TaskId id) const;
    std::size_t in_degree(TaskId id) const;
    const Task& task(TaskId id) const;
    // Pins an existing task to a specific CPU core (used in LocalityAware mode).
    void set_task_core(TaskId id, CoreId core_id);
    // Sets an optional pre-sampled actual execution time (must satisfy 1 <= actual <= WCET).
    void set_task_actual_exec_time(TaskId id, TimeUs actual_us);
    // Sets hop count (>= 1) on an existing edge (src -> dst).
    void set_edge_hop_count(TaskId src, TaskId dst, std::uint32_t hop_count);

private:
    JobId job_id_ = 0;
    TimeUs release_time_us_ = 0;
    TimeUs relative_deadline_us_ = 0;
    std::uint32_t weight_ = 1;

    std::vector<Task> tasks_;
    std::vector<Edge> edges_;

    std::unordered_map<TaskId, std::size_t> task_index_;
    std::unordered_map<TaskId, std::vector<TaskId>> adj_;
    std::unordered_map<TaskId, std::vector<Edge>> out_edges_;
    std::unordered_map<TaskId, std::vector<Edge>> in_edges_;
    std::unordered_map<TaskId, std::size_t> in_degree_;
    std::vector<std::string> duplicate_errors_;
    std::vector<TaskId> empty_successors_;
    std::vector<Edge> empty_edges_;
};

}  // namespace sim
