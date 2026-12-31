#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "sim/types.hpp"
#include "sim/workload_generator.hpp"

namespace sim {

struct AdmissionConfig {
    double max_cpu_utilization = 0.90;
    double max_net_utilization = 0.90;
    TimeUs window_us = 10'000;
    bool check_isolated_bound = true;
};

struct AdmissionDecision {
    std::vector<GeneratedJob> admitted_jobs;
    std::size_t offered_count = 0;
    std::size_t admitted_count = 0;
    std::size_t rejected_count = 0;
    double admission_rate = 0.0;
};

// Evaluates offered jobs in release order against isolated-DAG feasibility and
// sliding-window CPU/network utilization caps. Throws std::invalid_argument on
// invalid config, num_cores == 0, num_channels == 0, or bandwidth_bps <= 0.
AdmissionDecision filter_workload_admission(
    const std::vector<GeneratedJob>& offered,
    BitsPerSec bandwidth_bps,
    std::uint32_t num_cores,
    std::uint32_t num_channels,
    const AdmissionConfig& cfg = {});

}  // namespace sim
