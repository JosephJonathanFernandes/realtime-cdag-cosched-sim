#include "sim/branch_manager.hpp"

#include <algorithm>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

namespace sim {

BranchOutcomeMap sample_branch_outcomes(const DAG& dag, std::uint64_t seed) {
    const ValidationResult vr = dag.validate();
    if (!vr.ok) {
        throw std::invalid_argument("Cannot sample outcomes for invalid DAG: " +
                                    vr.error);
    }

    std::vector<Task> branch_tasks;
    for (const Task& t : dag.tasks()) {
        if (t.is_branch_node) {
            branch_tasks.push_back(t);
        }
    }
    std::sort(branch_tasks.begin(), branch_tasks.end(),
              [](const Task& a, const Task& b) { return a.id < b.id; });

    std::mt19937_64 rng(seed);
    BranchOutcomeMap outcomes;
    for (const Task& t : branch_tasks) {
        std::uniform_int_distribution<BranchOutcome> dist(0, t.num_branches - 1);
        outcomes[t.id] = dist(rng);
    }
    return outcomes;
}

void ConditionalBranchManager::register_job(JobId job_id, const DAG& dag,
                                            const BranchOutcomeMap& outcomes) {
    std::size_t expected_branches = 0;
    for (const Task& t : dag.tasks()) {
        if (!t.is_branch_node) {
            continue;
        }
        ++expected_branches;
        const auto it = outcomes.find(t.id);
        if (it == outcomes.end()) {
            throw std::invalid_argument(
                "Missing pre-sampled outcome for branch task " +
                std::to_string(t.id) + " in job " + std::to_string(job_id) + ".");
        }
        if (it->second >= t.num_branches) {
            throw std::invalid_argument(
                "Invalid outcome " + std::to_string(it->second) +
                " for branch task " + std::to_string(t.id) + " in job " +
                std::to_string(job_id) + " (num_branches=" +
                std::to_string(t.num_branches) + ").");
        }
    }

    if (outcomes.size() != expected_branches) {
        for (const auto& kv : outcomes) {
            try {
                if (!dag.task(kv.first).is_branch_node) {
                    throw std::invalid_argument(
                        "Branch outcome provided for non-branch task " +
                        std::to_string(kv.first) + " in job " +
                        std::to_string(job_id) + ".");
                }
            } catch (const std::out_of_range&) {
                throw std::invalid_argument(
                    "Branch outcome provided for unknown task " +
                    std::to_string(kv.first) + " in job " +
                    std::to_string(job_id) + ".");
            }
        }
    }

    for (const Task& t : dag.tasks()) {
        if (t.is_branch_node) {
            presampled_[std::make_pair(job_id, t.id)] = outcomes.at(t.id);
        }
    }
}

void ConditionalBranchManager::reset_runtime_state() {
    resolved_.clear();
}

BranchOutcome ConditionalBranchManager::resolve_branch(JobId job_id,
                                                       TaskId branch_task_id) {
    const auto key = std::make_pair(job_id, branch_task_id);
    if (resolved_.find(key) != resolved_.end()) {
        throw std::logic_error("Duplicate branch resolution for job " +
                               std::to_string(job_id) + ", task " +
                               std::to_string(branch_task_id) + ".");
    }
    const auto it = presampled_.find(key);
    if (it == presampled_.end()) {
        throw std::logic_error("No pre-sampled outcome registered for job " +
                               std::to_string(job_id) + ", branch task " +
                               std::to_string(branch_task_id) + ".");
    }
    resolved_[key] = it->second;
    return it->second;
}

bool ConditionalBranchManager::is_resolved(JobId job_id,
                                           TaskId branch_task_id) const {
    return resolved_.find(std::make_pair(job_id, branch_task_id)) != resolved_.end();
}

BranchOutcome ConditionalBranchManager::resolved_outcome(JobId job_id,
                                                         TaskId branch_task_id) const {
    const auto it = resolved_.find(std::make_pair(job_id, branch_task_id));
    if (it == resolved_.end()) {
        throw std::logic_error("Branch not yet resolved for job " +
                               std::to_string(job_id) + ", task " +
                               std::to_string(branch_task_id) + ".");
    }
    return it->second;
}

GuardEval ConditionalBranchManager::evaluate_guard(JobId job_id,
                                                   const GuardPredicate& guard) const {
    bool any_unknown = false;
    for (const GuardLiteral& lit : guard.literals) {
        const auto it = resolved_.find(std::make_pair(job_id, lit.branch_task_id));
        if (it == resolved_.end()) {
            any_unknown = true;
        } else if (it->second != lit.expected_outcome) {
            return GuardEval::False;
        }
    }
    return any_unknown ? GuardEval::Unknown : GuardEval::True;
}

}  // namespace sim
