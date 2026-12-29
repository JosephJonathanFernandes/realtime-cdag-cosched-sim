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
    if (cfg.release_jitter_max < 0.0 || cfg.release_jitter_max >= 1.0 ||
        std::isnan(cfg.release_jitter_max)) {
        throw std::invalid_argument(
            "WorkloadConfig::release_jitter_max must be in [0.0, 1.0).");
    }
}

}  // namespace

std::vector<GeneratedJob> generate_workload(const WorkloadConfig& cfg,
                                            std::uint64_t seed) {
    validate_config(cfg);

    std::mt19937_64 rng(seed);
    std::uniform_int_distribution<TimeUs> base_exec_dist(25, 65);
    std::uniform_real_distribution<double> prob_dist(0.0, 1.0);
    std::uniform_real_distribution<double> jitter_dist(
        0.0, cfg.release_jitter_max > 0.0 ? cfg.release_jitter_max : 0.0);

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
        dj.jitter_frac = (cfg.release_jitter_max > 0.0) ? jitter_dist(rng) : 0.0;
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

namespace sim {

namespace {

void validate_random_cfg(const RandomCDAGConfig& cfg) {
    if (cfg.num_branches < 2 || cfg.num_branches > 4) {
        throw std::invalid_argument("RandomCDAGConfig::num_branches must be in [2, 4].");
    }
    if (cfg.parallel_width < 1 || cfg.parallel_width > 3) {
        throw std::invalid_argument("RandomCDAGConfig::parallel_width must be in [1, 3].");
    }
    if (cfg.bandwidth_bps <= 0) {
        throw std::invalid_argument("RandomCDAGConfig::bandwidth_bps must be > 0.");
    }
    if (cfg.target_ccr < 0.0 || std::isnan(cfg.target_ccr) || std::isinf(cfg.target_ccr)) {
        throw std::invalid_argument("RandomCDAGConfig::target_ccr must be finite and >= 0.");
    }
    if (cfg.branch_asymmetry < 1.0 || std::isnan(cfg.branch_asymmetry) ||
        std::isinf(cfg.branch_asymmetry)) {
        throw std::invalid_argument("RandomCDAGConfig::branch_asymmetry must be >= 1.0.");
    }
    if (cfg.light_branch_prob < 0.0 || cfg.light_branch_prob > 1.0 ||
        std::isnan(cfg.light_branch_prob)) {
        throw std::invalid_argument("RandomCDAGConfig::light_branch_prob must be in [0, 1].");
    }
    if (cfg.prop_latency_us < 0) {
        throw std::invalid_argument("RandomCDAGConfig::prop_latency_us must be >= 0.");
    }
    if (!(cfg.deadline_slack_factor > 0.0) || std::isinf(cfg.deadline_slack_factor)) {
        throw std::invalid_argument("RandomCDAGConfig::deadline_slack_factor must be > 0.");
    }
}

GuardPredicate when_both(TaskId b1, BranchOutcome o1, TaskId b2, BranchOutcome o2) {
    return GuardPredicate{{{b1, o1}, {b2, o2}}};
}

}  // namespace

GeneratedJob generate_random_cdag(JobId job_id, TimeUs release_us,
                                  const RandomCDAGConfig& cfg,
                                  std::uint64_t seed) {
    validate_random_cfg(cfg);
    std::mt19937_64 rng(seed);
    std::uniform_int_distribution<TimeUs> exec_dist(20, 55);
    std::uniform_real_distribution<double> prob_dist(0.0, 1.0);

    const TimeUs t_entry = exec_dist(rng);
    const TimeUs t_c1 = std::max<TimeUs>(15, exec_dist(rng) / 2);
    const TimeUs t_x = exec_dist(rng);
    const TimeUs t_join = std::max<TimeUs>(15, exec_dist(rng) / 2);
    const TimeUs light_base = std::max<TimeUs>(10, exec_dist(rng) / 2);
    const TimeUs heavy_base = std::max<TimeUs>(
        light_base,
        static_cast<TimeUs>(std::llround(static_cast<double>(light_base) *
                                         cfg.branch_asymmetry)));

    std::vector<TimeUs> par_execs(cfg.parallel_width);
    for (std::uint32_t i = 0; i < cfg.parallel_width; ++i) {
        par_execs[i] = exec_dist(rng);
    }

    const TimeUs t_c2 = std::max<TimeUs>(12, exec_dist(rng) / 2);
    const TimeUs t_n_heavy = heavy_base;
    const TimeUs t_n_light = light_base;
    const TimeUs t_n_join = std::max<TimeUs>(10, exec_dist(rng) / 2);

    std::vector<TimeUs> arm_execs(cfg.num_branches);
    std::vector<TimeUs> arm_ser_in(cfg.num_branches);
    const TimeUs prop = (cfg.target_ccr > 0.0) ? cfg.prop_latency_us : 0;
    const TimeUs scale_msg = [&](TimeUs work_us) -> TimeUs {
        return static_cast<TimeUs>(
            std::llround(cfg.target_ccr * static_cast<double>(work_us)));
    }(heavy_base);

    const TimeUs wc_msg_heavy = std::max<TimeUs>(0, scale_msg);
    const TimeUs wc_msg_light = static_cast<TimeUs>(
        std::llround(static_cast<double>(wc_msg_heavy) / cfg.branch_asymmetry));

    for (std::uint32_t b = 0; b < cfg.num_branches; ++b) {
        if (b == 0) {
            arm_execs[b] = heavy_base;
            arm_ser_in[b] = wc_msg_heavy;
        } else if (cfg.num_branches == 2) {
            arm_execs[b] = light_base;
            arm_ser_in[b] = wc_msg_light;
        } else {
            const double frac =
                static_cast<double>(cfg.num_branches - 1 - b) /
                static_cast<double>(cfg.num_branches - 2);
            arm_execs[b] = std::max<TimeUs>(
                light_base,
                static_cast<TimeUs>(std::llround(
                    static_cast<double>(light_base) +
                    0.55 * frac * static_cast<double>(heavy_base - light_base))));
            arm_ser_in[b] = std::max<TimeUs>(
                wc_msg_light,
                static_cast<TimeUs>(std::llround(
                    static_cast<double>(wc_msg_light) +
                    0.55 * frac * static_cast<double>(wc_msg_heavy - wc_msg_light))));
        }
    }

    auto populate = [&](DAG& dag) {
        // Core IDs: 1=entry, 2=outer branch C1, 3=parallel compute X, 4=outer merge J.
        dag.add_task(1, t_entry);
        dag.add_branch_task(2, t_c1, cfg.num_branches);
        dag.add_task(3, t_x);
        dag.add_task(4, t_join);
        dag.add_edge(1, 2, 0, 0);
        dag.add_edge(1, 3, bits_for_ser_us(wc_msg_heavy / 3, cfg.bandwidth_bps),
                     wc_msg_heavy / 3 > 0 ? prop : 0);

        TaskId next_id = 5;
        // Mandatory parallel tasks (AND-joined into outer merge 4).
        for (std::uint32_t i = 0; i < cfg.parallel_width; ++i) {
            const TaskId pid = next_id++;
            dag.add_task(pid, par_execs[i]);
            dag.add_edge(1, pid, bits_for_ser_us(wc_msg_heavy / 4, cfg.bandwidth_bps),
                         wc_msg_heavy / 4 > 0 ? prop : 0);
            dag.add_edge(pid, 4, bits_for_ser_us(wc_msg_heavy / 4, cfg.bandwidth_bps),
                         wc_msg_heavy / 4 > 0 ? prop : 0);
        }

        // Outer multi-way branches (arm 0 may contain a nested 2-way branch).
        for (std::uint32_t b = 0; b < cfg.num_branches; ++b) {
            const GuardPredicate g_arm = when(2, b);
            if (b == 0 && cfg.include_nested_branch) {
                const TaskId c2 = next_id++;
                const TaskId nh = next_id++;
                const TaskId nl = next_id++;
                const TaskId nj = next_id++;
                dag.add_branch_task(c2, t_c2, 2, g_arm);
                dag.add_task(nh, t_n_heavy, when_both(2, 0, c2, 0));
                dag.add_task(nl, t_n_light, when_both(2, 0, c2, 1));
                dag.add_task(nj, t_n_join, g_arm);

                dag.add_edge(3, c2, bits_for_ser_us(wc_msg_heavy / 2, cfg.bandwidth_bps),
                             wc_msg_heavy / 2 > 0 ? prop : 0, g_arm);
                dag.add_edge(c2, nh, bits_for_ser_us(wc_msg_heavy / 2, cfg.bandwidth_bps),
                             wc_msg_heavy / 2 > 0 ? prop : 0, when_both(2, 0, c2, 0));
                dag.add_edge(c2, nl, bits_for_ser_us(wc_msg_light / 2, cfg.bandwidth_bps),
                             wc_msg_light / 2 > 0 ? prop : 0, when_both(2, 0, c2, 1));
                dag.add_edge(nh, nj, bits_for_ser_us(wc_msg_heavy / 3, cfg.bandwidth_bps),
                             wc_msg_heavy / 3 > 0 ? prop : 0, when_both(2, 0, c2, 0), c2);
                dag.add_edge(nl, nj, bits_for_ser_us(wc_msg_light / 3, cfg.bandwidth_bps),
                             wc_msg_light / 3 > 0 ? prop : 0, when_both(2, 0, c2, 1), c2);
                dag.add_edge(nj, 4, bits_for_ser_us(wc_msg_heavy / 3, cfg.bandwidth_bps),
                             wc_msg_heavy / 3 > 0 ? prop : 0, g_arm, 2);
            } else {
                const TaskId aid = next_id++;
                const TimeUs ser_in = arm_ser_in[b];
                dag.add_task(aid, arm_execs[b], g_arm);
                dag.add_edge(3, aid, bits_for_ser_us(ser_in, cfg.bandwidth_bps),
                             ser_in > 0 ? prop : 0, g_arm);
                dag.add_edge(aid, 4, bits_for_ser_us(ser_in / 2, cfg.bandwidth_bps),
                             ser_in / 2 > 0 ? prop : 0, g_arm, 2);
            }
        }
    };

    DAG probe(job_id, release_us, 1'000'000);
    populate(probe);
    const DAGUrgencyTable u = compute_dag_urgency(probe, cfg.bandwidth_bps);
    const TimeUs wc_cp = u.tasks.at(1).w_rem_us;
    const TimeUs rel_deadline = std::max<TimeUs>(
        1, static_cast<TimeUs>(std::llround(cfg.deadline_slack_factor *
                                            static_cast<double>(wc_cp))));

    DAG dag(job_id, release_us, rel_deadline);
    populate(dag);

    BranchOutcomeMap outcomes;
    const bool outer_light = (prob_dist(rng) < cfg.light_branch_prob);
    if (outer_light) {
        std::uniform_int_distribution<BranchOutcome> light_dist(1, cfg.num_branches - 1);
        outcomes[2] = light_dist(rng);
    } else {
        outcomes[2] = 0;
    }
    for (const Task& t : dag.tasks()) {
        if (t.is_branch_node && t.id != 2) {
            outcomes[t.id] = (prob_dist(rng) < cfg.light_branch_prob) ? 1u : 0u;
        }
    }

    TimeUs wc_cpu = t_entry + t_c1 + t_x + t_join;
    for (TimeUs p : par_execs) wc_cpu += p;
    wc_cpu += cfg.include_nested_branch ? (t_c2 + t_n_heavy + t_n_join) : arm_execs[0];

    return GeneratedJob{std::move(dag), std::move(outcomes), wc_cpu, wc_cp};
}

std::vector<GeneratedJob> generate_random_cdag_workload(
    std::size_t num_jobs,
    std::uint32_t num_cores,
    double target_utilization,
    const RandomCDAGConfig& cfg,
    std::uint64_t seed) {
    if (num_jobs == 0 || num_cores == 0 || !(target_utilization > 0.0) ||
        std::isinf(target_utilization)) {
        throw std::invalid_argument("Invalid workload parameters for random c-DAGs.");
    }
    validate_random_cfg(cfg);
    std::vector<GeneratedJob> drafts;
    drafts.reserve(num_jobs);
    TimeUs total_wc = 0;
    for (std::size_t k = 0; k < num_jobs; ++k) {
        GeneratedJob j = generate_random_cdag(
            static_cast<JobId>(k + 1), 0, cfg, seed + static_cast<std::uint64_t>(k) * 131ULL);
        total_wc += j.wc_cpu_work_us;
        drafts.push_back(std::move(j));
    }

    const long double horizon =
        static_cast<long double>(total_wc) /
        (static_cast<long double>(num_cores) *
         static_cast<long double>(target_utilization));
    const double step = (num_jobs > 1) ? static_cast<double>(horizon / num_jobs) : 0.0;

    std::vector<GeneratedJob> final_jobs;
    final_jobs.reserve(num_jobs);
    for (std::size_t k = 0; k < num_jobs; ++k) {
        const TimeUs release_us =
            (k == 0) ? 0 : static_cast<TimeUs>(std::llround(static_cast<double>(k) * step));
        final_jobs.push_back(generate_random_cdag(
            static_cast<JobId>(k + 1), release_us, cfg,
            seed + static_cast<std::uint64_t>(k) * 131ULL));
    }
    return final_jobs;
}

}  // namespace sim
