#include "sim/admission.hpp"

#include <cmath>
#include <stdexcept>

#include "sim/schedulability.hpp"

namespace sim {

AdmissionDecision filter_workload_admission(
    const std::vector<GeneratedJob>& offered,
    BitsPerSec bandwidth_bps,
    std::uint32_t num_cores,
    std::uint32_t num_channels,
    const AdmissionConfig& cfg) {
    if (num_cores == 0 || num_channels == 0 || bandwidth_bps <= 0) {
        throw std::invalid_argument(
            "filter_workload_admission: num_cores, num_channels, and bandwidth_bps must be > 0.");
    }
    if (!(cfg.max_cpu_utilization > 0.0) || std::isnan(cfg.max_cpu_utilization) ||
        std::isinf(cfg.max_cpu_utilization)) {
        throw std::invalid_argument(
            "AdmissionConfig::max_cpu_utilization must be finite and > 0.");
    }
    if (!(cfg.max_net_utilization > 0.0) || std::isnan(cfg.max_net_utilization) ||
        std::isinf(cfg.max_net_utilization)) {
        throw std::invalid_argument(
            "AdmissionConfig::max_net_utilization must be finite and > 0.");
    }
    if (cfg.window_us <= 0) {
        throw std::invalid_argument("AdmissionConfig::window_us must be > 0.");
    }

    AdmissionDecision decision;
    decision.offered_count = offered.size();

    struct AdmittedInfo {
        TimeUs release_us = 0;
        TimeUs abs_deadline_us = 0;
        TimeUs wc_cpu_us = 0;
        TimeUs wc_net_us = 0;
    };
    std::vector<AdmittedInfo> active;
    active.reserve(offered.size());

    const double cpu_cap =
        static_cast<double>(num_cores) * static_cast<double>(cfg.window_us) *
        cfg.max_cpu_utilization;
    const double net_cap =
        static_cast<double>(num_channels) * static_cast<double>(cfg.window_us) *
        cfg.max_net_utilization;

    for (const GeneratedJob& job : offered) {
        const CDAGAnalyticalBounds bounds =
            compute_cdag_bounds(job.dag, bandwidth_bps, num_cores, num_channels);

        if (cfg.check_isolated_bound &&
            bounds.isolated_lower_bound_us > job.dag.relative_deadline_us()) {
            ++decision.rejected_count;
            continue;
        }

        const TimeUs r = job.dag.release_time_us();
        const TimeUs win_end = r + cfg.window_us;
        double sum_cpu = static_cast<double>(bounds.worst_case_cpu_volume_us);
        double sum_net = static_cast<double>(bounds.worst_case_net_volume_us);

        for (const AdmittedInfo& prev : active) {
            if (prev.abs_deadline_us > r && prev.release_us < win_end) {
                sum_cpu += static_cast<double>(prev.wc_cpu_us);
                sum_net += static_cast<double>(prev.wc_net_us);
            }
        }

        if (sum_cpu > cpu_cap || sum_net > net_cap) {
            ++decision.rejected_count;
            continue;
        }

        active.push_back(AdmittedInfo{
            r,
            job.dag.absolute_deadline_us(),
            bounds.worst_case_cpu_volume_us,
            bounds.worst_case_net_volume_us
        });
        decision.admitted_jobs.push_back(job);
        ++decision.admitted_count;
    }

    if (decision.offered_count > 0) {
        decision.admission_rate =
            static_cast<double>(decision.admitted_count) /
            static_cast<double>(decision.offered_count);
    }
    return decision;
}

}  // namespace sim
