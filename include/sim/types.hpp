#pragma once

#include <cstdint>
#include <optional>
#include <vector>

namespace sim {

// Integer simulation clock in microseconds for exact, deterministic ordering.
using TimeUs = std::int64_t;
using JobId = std::uint32_t;
using TaskId = std::uint32_t;
using CoreId = std::uint32_t;
using ChannelId = std::uint32_t;
using Bits = std::int64_t;
using BitsPerSec = std::int64_t;
using BranchOutcome = std::uint32_t;

enum class TaskState : std::uint8_t {
    Pending = 0,
    Ready = 1,
    Running = 2,
    Completed = 3,
    Pruned = 4
};

enum class GuardEval : std::uint8_t {
    Unknown = 0,
    True = 1,
    False = 2
};

// A single atomic condition literal: (X_{branch_task_id} == expected_outcome).
struct GuardLiteral {
    TaskId branch_task_id = 0;
    BranchOutcome expected_outcome = 0;

    bool operator==(const GuardLiteral& other) const {
        return branch_task_id == other.branch_task_id &&
               expected_outcome == other.expected_outcome;
    }
};

// Conjunction of guard literals. Empty predicate represents unconditional TRUE.
struct GuardPredicate {
    std::vector<GuardLiteral> literals;

    bool is_true() const { return literals.empty(); }

    // Returns true iff every literal in `other` is also required by `*this`
    // (assuming non-contradictory conjunctions, checked by DAG::validate()).
    bool implies(const GuardPredicate& other) const {
        for (const GuardLiteral& req : other.literals) {
            bool found = false;
            for (const GuardLiteral& mine : literals) {
                if (mine == req) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                return false;
            }
        }
        return true;
    }
};

enum class CommMode : std::uint8_t {
    AlwaysNetwork = 0,
    LocalityAware = 1
};

enum class ExecMode : std::uint8_t {
    NonPreemptive = 0,
    Preemptive = 1
};

enum class DeadlinePolicy : std::uint8_t {
    ContinueOnMiss = 0,
    AbortOnMiss = 1
};

struct Task {
    TaskId id = 0;
    TimeUs exec_time_us = 0;
    bool is_branch_node = false;
    std::uint32_t num_branches = 0;
    GuardPredicate guard;
    std::optional<CoreId> pinned_core;
    // Optional pre-sampled actual execution time (<= exec_time_us WCET).
    // Schedulers and urgency analysis strictly observe exec_time_us only.
    std::optional<TimeUs> actual_exec_time_us;
};

struct Edge {
    TaskId src = 0;
    TaskId dst = 0;
    Bits message_size_bits = 0;
    TimeUs prop_latency_us = 0;
    GuardPredicate guard;
    // std::nullopt = mandatory AND-dependency.
    // std::optional<TaskId>(c) = alternative edge belonging to OR-group bound to X_c.
    std::optional<TaskId> or_group_branch_id;
    // Number of network hops (>= 1). Default 1 = single shared bus.
    std::uint32_t hop_count = 1;
};

}  // namespace sim
