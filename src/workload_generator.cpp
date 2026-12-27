#include "sim/workload_generator.hpp"

#include <algorithm>
#include <cmath>
#include <random>
#include <stdexcept>
#include <string>

#include "sim/urgency.hpp"

namespace sim {

namespace {

GuardPredicate when(TaskId branch_id, BranchOutcome outcome) {
    return GuardPredicate{{{branch_id, outcome}}};
}

Bits bits_for_ser_us(TimeUs target_ser_us, BitsPerSec bandwidth_bps) {
    if (target_ser_us <= 0) {
        return 0;
    }
    const long double raw =
        (static_cast<long double>(target_ser_us) *
         static_cast<long double>(bandwidth_bps)) /
        1'000'000.0L;
    return std::max<Bits>(1, static_cast<Bits>(std::llround(raw)));
}

void validate_config(const WorkloadConfig& cfg) {
    if (cfg.num_jobs == 0) {
        throw std::invalid_argument("WorkloadConfig::num_jobs must be >= 1.");
    }
    if (cfg.num_cores == 0) {
        throw std::invalid_argument("WorkloadConfig::num_cores must be >= 1.");
    }
    if (cfg.bandwidth_bps <= 0) {
        throw std::invalid_argument("WorkloadConfig::bandwidth_bps must be > 0.");
    }
    if (!(cfg.target_utilization > 0.0) || std::isinf(cfg.target_utilization)) {
        throw std::invalid_argument(
            "WorkloadConfig::target_utilization must be finite and > 0.");
    }
    if (cfg.target_ccr < 0.0 || std::isnan(cfg.target_ccr) ||
        std::isinf(cfg.target_ccr)) {
        throw std::invalid_argument(
            "WorkloadConfig::target_ccr must be finite and >= 0.");
    }
    if (cfg.branch_asymmetry < 1.0 || std::isnan(cfg.branch_asymmetry) ||
        std::isinf(cfg.branch_asymmetry)) {
        throw std::invalid_argument(
            "WorkloadConfig::branch_asymmetry must be finite and >= 1.0.");
    }
    if (cfg.light_branch_prob < 0.0 || cfg.light_branch_prob > 1.0 ||
        std::isnan(cfg.light_branch_prob)) {
        throw std::invalid_argument(
            "WorkloadConfig::light_branch_prob must be in [0.0, 1.0].");
    }
    if (cfg.prop_latency_us < 0) {
        throw std::invalid_argument("WorkloadConfig::prop_latency_us must be >= 0.");
    }
    if (!(cfg.deadline_slack_factor > 0.0) || std::isinf(cfg.deadline_slack_factor)) {
        throw std::invalid_argument(
            "WorkloadConfig::deadline_slack_factor must be finite and > 0.");
    }
}

}  // namespace

std::vector<GeneratedJob> generate_workload(const WorkloadConfig& cfg,
                                            std::uint64_t seed) {
    validate_config(cfg);

    std::mt19937_64 rng(seed);
    std::uniform_int_distribution<TimeUs> base_exec_dist(25, 65);
    std::uniform_real_distribution<double> prob_dist(0.0, 1.0);
    std::uniform_real_distribution<double> jitter_dist(0.0, 0.35);

    struct DraftJob {
        JobId id = 0;
        TimeUs wc_cpu_work_us = 0;
        TimeUs wc_comm_budget_us = 0;
        std::vector<TimeUs> execs;
        BranchOutcome outcome = 0;
        double jitter_frac = 0.0;
    };

    std::vector<DraftJob> drafts;
    drafts.reserve(cfg.num_jobs);
    TimeUs total_wc_cpu = 0;

    for (std::size_t k = 0; k < cfg.num_jobs; ++k) {
        DraftJob dj;
        dj.id = static_cast<JobId>(k + 1);
        const TimeUs light_exec = std::max<TimeUs>(10, base_exec_dist(rng) / 2);
        const TimeUs heavy_exec = std::max<TimeUs>(
            light_exec,
            static_cast<TimeUs>(std::llround(static_cast<double>(light_exec) *
                                             cfg.branch_asymmetry)));
        if (cfg.correlated_topology) {
            // Tasks: 1=A, 2=C1(branch), 3=X, 4=H(heavy), 5=L(light), 6=J(merge), 7=P
            const TimeUs t_a = base_exec_dist(rng);
            const TimeUs t_c1 = std::max<TimeUs>(15, base_exec_dist(rng) / 2);
            const TimeUs t_x = base_exec_dist(rng);
            const TimeUs t_j = std::max<TimeUs>(15, base_exec_dist(rng) / 2);
            const TimeUs t_p = base_exec_dist(rng);
            dj.execs = {t_a, t_c1, t_x, heavy_exec, light_exec, t_j, t_p};
            dj.wc_cpu_work_us = t_a + t_c1 + t_x + heavy_exec + t_j + t_p;
        } else {
            // Tasks: 1=C1(branch), 2=H(heavy), 3=L(light), 4=J(merge)
            const TimeUs t_c1 = std::max<TimeUs>(15, base_exec_dist(rng) / 2);
            const TimeUs t_j = std::max<TimeUs>(15, base_exec_dist(rng) / 2);
            dj.execs = {t_c1, heavy_exec, light_exec, t_j};
            dj.wc_cpu_work_us = t_c1 + heavy_exec + t_j;
        }
        dj.wc_comm_budget_us = static_cast<TimeUs>(
            std::llround(cfg.target_ccr * static_cast<double>(dj.wc_cpu_work_us)));
        dj.outcome = (prob_dist(rng) < cfg.light_branch_prob) ? 1u : 0u;
        dj.jitter_frac = jitter_dist(rng);
        total_wc_cpu += dj.wc_cpu_work_us;
        drafts.push_back(std::move(dj));
    }

    const long double ideal_horizon =
        static_cast<long double>(total_wc_cpu) /
        (static_cast<long double>(cfg.num_cores) *
         static_cast<long double>(cfg.target_utilization));
    const double step_us =
        (cfg.num_jobs > 1)
            ? static_cast<double>(ideal_horizon /
                                  static_cast<long double>(cfg.num_jobs))
            : 0.0;

    std::vector<GeneratedJob> jobs;
    jobs.reserve(cfg.num_jobs);

    for (std::size_t k = 0; k < drafts.size(); ++k) {
        const DraftJob& dj = drafts[k];
        const TimeUs release_us =
            (k == 0)
                ? 0
                : std::max<TimeUs>(
                      0,
                      static_cast<TimeUs>(std::llround(
                          (static_cast<double>(k) + dj.jitter_frac) * step_us)));

        // Build topology with temporary placeholder deadline to measure wc_crit_path_us.
        auto populate = [&](DAG& dag) {
            const TimeUs prop = (cfg.target_ccr > 0.0) ? cfg.prop_latency_us : 0;
            if (cfg.correlated_topology) {
                dag.add_task(1, dj.execs[0]);                       // A
                dag.add_branch_task(2, dj.execs[1], 2);             // C1
                dag.add_task(3, dj.execs[2]);                       // X
                dag.add_task(4, dj.execs[3], when(2, 0));           // H (heavy)
                dag.add_task(5, dj.execs[4], when(2, 1));           // L (light)
                dag.add_task(6, dj.execs[5]);                       // J (hybrid AND+OR)
                dag.add_task(7, dj.execs[6]);                       // P (mandatory parallel)

                // Allocate communication budget across active worst-case edges.
                // (1->2) is kept zero-cost control signal so C1 resolves promptly.
                const TimeUs ser_ax = static_cast<TimeUs>(
                    std::llround(0.15 * static_cast<double>(dj.wc_comm_budget_us)));
                const TimeUs ser_xh = static_cast<TimeUs>(
                    std::llround(0.35 * static_cast<double>(dj.wc_comm_budget_us)));
                const TimeUs ser_hj = static_cast<TimeUs>(
                    std::llround(0.25 * static_cast<double>(dj.wc_comm_budget_us)));
                const TimeUs ser_ap = static_cast<TimeUs>(
                    std::llround(0.15 * static_cast<double>(dj.wc_comm_budget_us)));
                const TimeUs ser_pj = std::max<TimeUs>(
                    0, dj.wc_comm_budget_us - ser_ax - ser_xh - ser_hj - ser_ap);

                const TimeUs ser_xl = std::max<TimeUs>(
                    0, static_cast<TimeUs>(std::llround(
                           static_cast<double>(ser_xh) / cfg.branch_asymmetry)));
                const TimeUs ser_lj = std::max<TimeUs>(
                    0, static_cast<TimeUs>(std::llround(
                           static_cast<double>(ser_hj) / cfg.branch_asymmetry)));

                dag.add_edge(1, 2, 0, 0);
                dag.add_edge(1, 3, bits_for_ser_us(ser_ax, cfg.bandwidth_bps),
                             ser_ax > 0 ? prop : 0);
                dag.add_edge(3, 4, bits_for_ser_us(ser_xh, cfg.bandwidth_bps),
                             ser_xh > 0 ? prop : 0, when(2, 0));
                dag.add_edge(3, 5, bits_for_ser_us(ser_xl, cfg.bandwidth_bps),
                             ser_xl > 0 ? prop : 0, when(2, 1));
                dag.add_edge(4, 6, bits_for_ser_us(ser_hj, cfg.bandwidth_bps),
                             ser_hj > 0 ? prop : 0, when(2, 0), 2);
                dag.add_edge(5, 6, bits_for_ser_us(ser_lj, cfg.bandwidth_bps),
                             ser_lj > 0 ? prop : 0, when(2, 1), 2);
                dag.add_edge(1, 7, bits_for_ser_us(ser_ap, cfg.bandwidth_bps),
                             ser_ap > 0 ? prop : 0);
                dag.add_edge(7, 6, bits_for_ser_us(ser_pj, cfg.bandwidth_bps),
                             ser_pj > 0 ? prop : 0);
            } else {
                // Simple if-else: 1=C1(branch), 2=H, 3=L, 4=J(OR-join)
                dag.add_branch_task(1, dj.execs[0], 2);
                dag.add_task(2, dj.execs[1], when(1, 0));
                dag.add_task(3, dj.execs[2], when(1, 1));
                dag.add_task(4, dj.execs[3]);

                const TimeUs ser_ch = static_cast<TimeUs>(
                    std::llround(0.55 * static_cast<double>(dj.wc_comm_budget_us)));
                const TimeUs ser_hj =
                    std::max<TimeUs>(0, dj.wc_comm_budget_us - ser_ch);
                const TimeUs ser_cl = std::max<TimeUs>(
                    0, static_cast<TimeUs>(std::llround(
                           static_cast<double>(ser_ch) / cfg.branch_asymmetry)));
                const TimeUs ser_lj = std::max<TimeUs>(
                    0, static_cast<TimeUs>(std::llround(
                           static_cast<double>(ser_hj) / cfg.branch_asymmetry)));

                dag.add_edge(1, 2, bits_for_ser_us(ser_ch, cfg.bandwidth_bps),
                             ser_ch > 0 ? prop : 0, when(1, 0));
                dag.add_edge(1, 3, bits_for_ser_us(ser_cl, cfg.bandwidth_bps),
                             ser_cl > 0 ? prop : 0, when(1, 1));
                dag.add_edge(2, 4, bits_for_ser_us(ser_hj, cfg.bandwidth_bps),
                             ser_hj > 0 ? prop : 0, when(1, 0), 1);
                dag.add_edge(3, 4, bits_for_ser_us(ser_lj, cfg.bandwidth_bps),
                             ser_lj > 0 ? prop : 0, when(1, 1), 1);
            }
        };

        DAG probe(dj.id, release_us, 1'000'000);
        populate(probe);
        const DAGUrgencyTable u = compute_dag_urgency(probe, cfg.bandwidth_bps);
        const TimeUs wc_cp = u.tasks.at(1).w_rem_us;
        const TimeUs rel_deadline = std::max<TimeUs>(
            1, static_cast<TimeUs>(std::llround(cfg.deadline_slack_factor *
                                                static_cast<double>(wc_cp))));

        DAG final_dag(dj.id, release_us, rel_deadline);
        populate(final_dag);
        const TaskId branch_id = cfg.correlated_topology ? 2u : 1u;
        jobs.push_back(GeneratedJob{
            std::move(final_dag),
            BranchOutcomeMap{{branch_id, dj.outcome}},
            dj.wc_cpu_work_us,
            wc_cp
        });
    }

    return jobs;
}

}  // namespace sim
