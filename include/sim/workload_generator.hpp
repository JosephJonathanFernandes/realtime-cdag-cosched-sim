#pragma once

#include <cstdint>
#include <vector>

#include "sim/branch_manager.hpp"
#include "sim/dag.hpp"
#include "sim/types.hpp"

namespace sim {

struct WorkloadConfig {
    std::size_t num_jobs = 60;
    std::uint32_t num_cores = 4;
    BitsPerSec bandwidth_bps = 1'000'000;  // 1 Mbps default (1 bit / us)
    double target_utilization = 0.85;      // Nominal worst-case CPU utilization
    double target_ccr = 1.5;               // Communication-to-Computation Ratio
    double branch_asymmetry = 5.0;         // Heavy / Light branch ratio (>= 1.0)
    double light_branch_prob = 0.5;        // P(Light branch selected) in [0, 1]
    TimeUs prop_latency_us = 10;           // Per-edge propagation latency (non-zero edges)
    double deadline_slack_factor = 1.25;   // D_k = round(factor * wc_crit_path_us)
    bool correlated_topology = true;       // true: parallel compute + correlated branch
    double release_jitter_max = 0.35;      // Max fractional inter-arrival jitter in [0, 1)
};

struct GeneratedJob {
    DAG dag;
    BranchOutcomeMap outcomes;
    TimeUs wc_cpu_work_us = 0;     // Sum of task C_v on worst-case (Heavy) path
    TimeUs wc_crit_path_us = 0;    // Static W_rem(entry) from compute_dag_urgency()
};

// Validates `cfg` (throws std::invalid_argument on invalid fields) and generates
// a deterministic, repeatable multi-job conditional DAG workload with pre-sampled
// branch outcomes derived strictly from `seed`.
std::vector<GeneratedJob> generate_workload(const WorkloadConfig& cfg,
                                            std::uint64_t seed);

struct RandomCDAGConfig {
    std::uint32_t num_branches = 3;        // Multi-way outer branch count in [2, 4]
    bool include_nested_branch = true;     // Nest a 2-way branch inside arm 0
    std::uint32_t parallel_width = 2;      // Mandatory parallel tasks in [1, 3]
    BitsPerSec bandwidth_bps = 1'000'000;
    double target_ccr = 0.8;
    double branch_asymmetry = 5.0;
    double light_branch_prob = 0.5;
    TimeUs prop_latency_us = 10;
    double deadline_slack_factor = 1.45;
};

// Generates a single valid multi-way + optionally nested conditional DAG with
// pre-sampled branch outcomes and parallel mandatory tasks.
GeneratedJob generate_random_cdag(JobId job_id, TimeUs release_us,
                                  const RandomCDAGConfig& cfg,
                                  std::uint64_t seed);

// Generates a multi-job workload of parameterized random c-DAGs calibrated to
// `target_utilization` across `num_cores`.
std::vector<GeneratedJob> generate_random_cdag_workload(
    std::size_t num_jobs,
    std::uint32_t num_cores,
    double target_utilization,
    const RandomCDAGConfig& cfg,
    std::uint64_t seed);

}  // namespace sim
