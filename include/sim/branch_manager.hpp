#pragma once

#include <cstdint>
#include <map>
#include <utility>

#include "sim/dag.hpp"
#include "sim/types.hpp"

namespace sim {

// Pre-sampled runtime outcome for every branch task in a job.
using BranchOutcomeMap = std::map<TaskId, BranchOutcome>;

// Deterministically pre-samples outcomes for all branch nodes in `dag` (sorted
// by ascending TaskId) using std::mt19937_64(seed) for paired-seed fairness
// across different scheduling algorithms.
BranchOutcomeMap sample_branch_outcomes(const DAG& dag, std::uint64_t seed);

class ConditionalBranchManager {
public:
    // Validates and registers pre-sampled branch outcomes for job_id.
    // Throws std::invalid_argument if any branch node is missing an outcome,
    // any outcome is >= num_branches, or an outcome references a non-branch/unknown task.
    void register_job(JobId job_id, const DAG& dag, const BranchOutcomeMap& outcomes);

    // Clears runtime resolution state while keeping registered pre-sampled outcomes.
    void reset_runtime_state();

    // Resolves a branch node at runtime and returns its pre-sampled outcome.
    // Throws std::logic_error if the branch is unregistered or already resolved.
    BranchOutcome resolve_branch(JobId job_id, TaskId branch_task_id);

    bool is_resolved(JobId job_id, TaskId branch_task_id) const;
    BranchOutcome resolved_outcome(JobId job_id, TaskId branch_task_id) const;

    // Evaluates a conjunctive guard predicate against currently resolved branches:
    //   False   - at least one literal contradicts a resolved branch outcome
    //   True    - all literals match resolved branch outcomes (or guard is empty)
    //   Unknown - no literal is false, and at least one literal is still unresolved
    GuardEval evaluate_guard(JobId job_id, const GuardPredicate& guard) const;

private:
    std::map<std::pair<JobId, TaskId>, BranchOutcome> presampled_;
    std::map<std::pair<JobId, TaskId>, BranchOutcome> resolved_;
};

}  // namespace sim
