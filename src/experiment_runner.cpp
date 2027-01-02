#include <algorithm>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "sim/admission.hpp"
#include "sim/co_schedulers.hpp"
#include "sim/cpu_scheduler.hpp"
#include "sim/edf_scheduler.hpp"
#include "sim/network_scheduler.hpp"
#include "sim/schedulability.hpp"
#include "sim/simulation_engine.hpp"
#include "sim/trace_export.hpp"
#include "sim/workload_generator.hpp"

namespace {

using namespace sim;

struct SweepPoint {
    std::string sweep_name;
    WorkloadConfig cfg;
    CommMode comm_mode = CommMode::AlwaysNetwork;
    ExecMode exec_mode = ExecMode::NonPreemptive;
    std::uint32_t num_channels = 1;
    bool apply_affinity = false;
    TimeUs context_switch_us = 0;
    double actual_exec_ratio_min = 1.0;  // 1.0 = always run at full WCET
    bool random_cdag = false;
    std::uint32_t rand_branches = 3;
    std::size_t hybrid_threshold = 4;
    std::vector<std::uint32_t> core_speeds;
    std::string core_profile = "Homogeneous";
    BitsPerSec sim_bandwidth_bps = 0;  // 0 = use cfg.bandwidth_bps
    bool admission_enabled = false;
    double alpha_param = -1.0;         // >= 0.0: run S_AlphaAblation with P1_Backlog(alpha)
    DeadlinePolicy deadline_policy = DeadlinePolicy::ContinueOnMiss;

    SweepPoint(std::string sweep,
               WorkloadConfig c,
               CommMode cm = CommMode::AlwaysNetwork,
               ExecMode em = ExecMode::NonPreemptive,
               std::uint32_t q = 1,
               bool affinity = false,
               TimeUs csw = 0,
               double min_r = 1.0,
               bool rand_c = false,
               std::uint32_t rb = 3,
               std::size_t hthr = 4,
               std::vector<std::uint32_t> speeds = {},
               std::string profile = "Homogeneous",
               BitsPerSec sim_bw = 0,
               bool adm = false,
               double alpha_p = -1.0,
               DeadlinePolicy dp = DeadlinePolicy::ContinueOnMiss)
        : sweep_name(std::move(sweep)),
          cfg(std::move(c)),
          comm_mode(cm),
          exec_mode(em),
          num_channels(q),
          apply_affinity(affinity),
          context_switch_us(csw),
          actual_exec_ratio_min(min_r),
          random_cdag(rand_c),
          rand_branches(rb),
          hybrid_threshold(hthr),
          core_speeds(std::move(speeds)),
          core_profile(std::move(profile)),
          sim_bandwidth_bps(sim_bw),
          admission_enabled(adm),
          alpha_param(alpha_p),
          deadline_policy(dp) {}
};

void apply_early_exec(std::vector<GeneratedJob>& jobs, double min_ratio, std::uint64_t seed) {
    if (min_ratio >= 1.0) {
        return;
    }
    std::mt19937_64 rng(seed ^ 0x9E3779B97F4A7C15ULL);
    std::uniform_real_distribution<double> dist(min_ratio, 1.0);
    for (auto& j : jobs) {
        for (const auto& t : j.dag.tasks()) {
            const TimeUs actual = std::max<TimeUs>(
                1, static_cast<TimeUs>(std::llround(static_cast<double>(t.exec_time_us) * dist(rng))));
            j.dag.set_task_actual_exec_time(t.id, std::min(actual, t.exec_time_us));
        }
    }
}

void apply_critical_chain_affinity(std::vector<GeneratedJob>& jobs, std::uint32_t m) {
    for (std::size_t k = 0; k < jobs.size(); ++k) {
        const CoreId main_core = static_cast<CoreId>(k % m);
        const CoreId branch_core = static_cast<CoreId>((k + 1) % m);
        const CoreId par_core = static_cast<CoreId>((k + 2) % m);
        DAG& d = jobs[k].dag;
        // Correlated topology tasks: 1=A, 2=C1, 3=X, 4=H, 5=L, 6=J, 7=P
        d.set_task_core(1, main_core);
        d.set_task_core(3, main_core);
        d.set_task_core(4, main_core);
        d.set_task_core(5, main_core);
        d.set_task_core(6, main_core);
        d.set_task_core(2, branch_core);
        d.set_task_core(7, par_core);
    }
}

struct PolicyBundle {
    std::string name;
    std::unique_ptr<BranchAdaptiveSharedState> shared;
    std::unique_ptr<ICPUScheduler> cpu;
    std::unique_ptr<INetworkScheduler> net;
};

PolicyBundle make_policy(const std::string& name, std::size_t hybrid_threshold = 4) {
    PolicyBundle b;
    b.name = name;
    if (name == "B1_GEDF_FIFO") {
        b.cpu = std::make_unique<GlobalEDFScheduler>();
        b.net = std::make_unique<FIFONetworkScheduler>();
    } else if (name == "B2_GEDF_EDFNet") {
        b.cpu = std::make_unique<GlobalEDFScheduler>();
        b.net = std::make_unique<EDFNetworkScheduler>();
    } else if (name == "B3_CPF_CPNet") {
        b.cpu = std::make_unique<CriticalPathCPUScheduler>();
        b.net = std::make_unique<CriticalPathNetworkScheduler>();
    } else if (name == "B4_HLF_FIFO") {
        b.cpu = std::make_unique<HighestLevelCPUScheduler>();
        b.net = std::make_unique<FIFONetworkScheduler>();
    } else if (name == "B5_StaticCAE") {
        b.cpu = std::make_unique<StaticCAECPUScheduler>();
        b.net = std::make_unique<StaticCAENetworkScheduler>();
    } else if (name == "P1_Core_a0") {
        b.shared = std::make_unique<BranchAdaptiveSharedState>();
        b.cpu = std::make_unique<BranchAdaptiveCPUScheduler>(0.0, b.shared.get());
        b.net = std::make_unique<BranchAdaptiveNetworkScheduler>(b.shared.get());
    } else if (name == "P1_Backlog_a05") {
        b.shared = std::make_unique<BranchAdaptiveSharedState>();
        b.cpu = std::make_unique<BranchAdaptiveCPUScheduler>(0.5, b.shared.get());
        b.net = std::make_unique<BranchAdaptiveNetworkScheduler>(b.shared.get());
    } else if (name == "P1_Backlog_a10") {
        b.shared = std::make_unique<BranchAdaptiveSharedState>();
        b.cpu = std::make_unique<BranchAdaptiveCPUScheduler>(1.0, b.shared.get());
        b.net = std::make_unique<BranchAdaptiveNetworkScheduler>(b.shared.get());
    } else if (name == "P2_Hybrid") {
        b.shared = std::make_unique<BranchAdaptiveSharedState>();
        b.cpu = std::make_unique<HybridCongestionCPUScheduler>(hybrid_threshold, b.shared.get());
        b.net = std::make_unique<HybridCongestionNetworkScheduler>(hybrid_threshold, b.shared.get());
    } else if (name == "P3_TimeHybrid") {
        b.shared = std::make_unique<BranchAdaptiveSharedState>();
        b.cpu = std::make_unique<HybridCongestionCPUScheduler>(
            400, b.shared.get(), HybridMetric::BacklogTimeUs);
        b.net = std::make_unique<HybridCongestionNetworkScheduler>(
            400, b.shared.get(), HybridMetric::BacklogTimeUs);
    } else if (name == "P4_Hetero") {
        b.shared = std::make_unique<BranchAdaptiveSharedState>();
        b.cpu = std::make_unique<HeteroAwareCPUScheduler>(0.0, b.shared.get());
        b.net = std::make_unique<BranchAdaptiveNetworkScheduler>(b.shared.get());
    } else if (name == "P5_Energy") {
        b.shared = std::make_unique<BranchAdaptiveSharedState>();
        b.cpu = std::make_unique<EnergyAwareCPUScheduler>(0.0, b.shared.get());
        b.net = std::make_unique<BranchAdaptiveNetworkScheduler>(b.shared.get());
    } else if (name == "P6_Weighted") {
        b.shared = std::make_unique<BranchAdaptiveSharedState>();
        b.cpu = std::make_unique<WeightedBranchAdaptiveCPUScheduler>(b.shared.get());
        b.net = std::make_unique<WeightedBranchAdaptiveNetworkScheduler>(b.shared.get());
    } else {
        throw std::invalid_argument("Unknown policy: " + name);
    }
    return b;
}

double compute_cpu_utilization(const SimulationResult& res, std::uint32_t num_cores) {
    if (res.makespan_us <= 0 || num_cores == 0) {
        return 0.0;
    }
    long double busy = 0.0L;
    for (const auto& iv : res.cpu_history) {
        busy += static_cast<long double>(iv.end_us - iv.start_us);
    }
    const long double cap =
        static_cast<long double>(num_cores) * static_cast<long double>(res.makespan_us);
    return static_cast<double>(busy / cap);
}

void write_gantt_trace(const std::string& gantt_path) {
    WorkloadConfig cfg;
    cfg.num_jobs = 4;
    cfg.num_cores = 2;
    cfg.target_utilization = 0.90;
    cfg.target_ccr = 1.5;
    cfg.branch_asymmetry = 6.0;
    cfg.light_branch_prob = 0.5;
    cfg.deadline_slack_factor = 1.15;
    cfg.correlated_topology = true;

    const auto jobs = generate_workload(cfg, 1007);
    std::ofstream out(gantt_path);
    if (!out) {
        throw std::runtime_error("Cannot open Gantt output: " + gantt_path);
    }
    out << "policy,resource_type,resource_id,job_id,label,start_us,end_us,delivery_us\n";

    for (const std::string pol_name : {"B5_StaticCAE", "P1_Core_a0"}) {
        PolicyBundle pb = make_policy(pol_name);
        SimulationEngine eng(cfg.num_cores, *pb.cpu, cfg.bandwidth_bps, *pb.net, 1);
        for (const auto& j : jobs) {
            eng.add_dag(j.dag, j.outcomes);
        }
        const SimulationResult res = eng.run();
        for (const auto& iv : res.cpu_history) {
            out << pol_name << ",CPU," << iv.core_id << "," << iv.job_id << ","
                << "J" << iv.job_id << ":T" << iv.task_id << ","
                << iv.start_us << "," << iv.end_us << "," << iv.end_us << "\n";
        }
        for (const auto& iv : res.network_history) {
            out << pol_name << ",NET," << iv.channel_id << "," << iv.job_id << ","
                << "J" << iv.job_id << ":" << iv.src_task_id << "->" << iv.dst_task_id << ","
                << iv.start_us << "," << iv.ser_end_us << "," << iv.delivery_us << "\n";
        }
        if (pol_name == "P1_Core_a0") {
            const std::filesystem::path gp(gantt_path);
            const std::filesystem::path json_path =
                gp.parent_path().empty() ? std::filesystem::path("schedule_trace.json")
                                         : (gp.parent_path() / "schedule_trace.json");
            write_chrome_trace_json(res, json_path.string(), "P1_Core");
        }
    }
}

void write_bound_tightness(const std::string& path) {
    std::ofstream out(path);
    if (!out) {
        throw std::runtime_error("Cannot open bound tightness output: " + path);
    }
    out << "seed,num_cores,num_channels,heavy_taken,isolated_lb_us,observed_latency_us,"
           "isolated_cpu_ub_us,isolated_comm_ub_us,ub_to_obs_ratio\n";
    out << std::fixed << std::setprecision(4);

    WorkloadConfig cfg;
    cfg.num_jobs = 1;
    cfg.num_cores = 4;
    cfg.target_utilization = 0.80;
    cfg.target_ccr = 1.0;
    cfg.branch_asymmetry = 5.0;
    cfg.light_branch_prob = 0.0;  // Heavy branch isolates worst-case path tightness.
    cfg.deadline_slack_factor = 1.5;
    cfg.correlated_topology = true;

    const std::vector<std::pair<std::uint32_t, std::uint32_t>> mq_list = {
        {1u, 1u}, {2u, 1u}, {4u, 1u}, {4u, 2u}
    };
    for (std::uint64_t seed = 2000; seed < 2015; ++seed) {
        const auto jobs = generate_workload(cfg, seed);
        const GeneratedJob& j = jobs[0];
        const bool heavy_taken = (j.outcomes.at(2u) == 0u);
        for (const auto& mq : mq_list) {
            const CDAGAnalyticalBounds b =
                compute_cdag_bounds(j.dag, cfg.bandwidth_bps, mq.first, mq.second);
            BranchAdaptiveSharedState shared;
            BranchAdaptiveCPUScheduler cpu(0.0, &shared);
            BranchAdaptiveNetworkScheduler net(&shared);
            SimulationEngine eng(mq.first, cpu, cfg.bandwidth_bps, net, mq.second);
            eng.add_dag(j.dag, j.outcomes);
            const SimulationResult r = eng.run();
            const TimeUs obs = r.job_records.at(j.dag.job_id()).completion_time_us -
                               j.dag.release_time_us();
            if (obs > b.isolated_comm_upper_bound_us ||
                (heavy_taken && obs < b.isolated_lower_bound_us)) {
                throw std::logic_error("Analytical bound violated in write_bound_tightness!");
            }
            const double ratio =
                (obs > 0) ? static_cast<double>(b.isolated_comm_upper_bound_us) /
                                static_cast<double>(obs)
                          : 1.0;
            out << seed << "," << mq.first << "," << mq.second << ","
                << (heavy_taken ? 1 : 0) << ","
                << b.isolated_lower_bound_us << ","
                << obs << ","
                << b.isolated_cpu_upper_bound_us << ","
                << b.isolated_comm_upper_bound_us << ","
                << ratio << "\n";
        }
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    std::size_t num_seeds = 30;
    std::size_t num_jobs = 60;
    std::uint64_t seed_base = 1000;
    std::string out_csv = "results/sweep_results.csv";
    std::string gantt_csv = "results/gantt_trace.csv";

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--seeds" && i + 1 < argc) {
            num_seeds = static_cast<std::size_t>(std::stoull(argv[++i]));
        } else if (arg == "--jobs" && i + 1 < argc) {
            num_jobs = static_cast<std::size_t>(std::stoull(argv[++i]));
        } else if (arg == "--out" && i + 1 < argc) {
            out_csv = argv[++i];
        } else if (arg == "--gantt" && i + 1 < argc) {
            gantt_csv = argv[++i];
        } else if (arg == "--help") {
            std::cout << "Usage: exp_runner [--seeds N] [--jobs K] [--out PATH] [--gantt PATH]\n";
            return 0;
        }
    }

    const std::filesystem::path out_parent = std::filesystem::path(out_csv).parent_path();
    if (!out_parent.empty()) {
        std::filesystem::create_directories(out_parent);
    }
    const std::filesystem::path gantt_parent = std::filesystem::path(gantt_csv).parent_path();
    if (!gantt_parent.empty()) {
        std::filesystem::create_directories(gantt_parent);
    }

    const std::vector<std::string> policies = {
        "B1_GEDF_FIFO",
        "B2_GEDF_EDFNet",
        "B3_CPF_CPNet",
        "B4_HLF_FIFO",
        "B5_StaticCAE",
        "P1_Core_a0",
        "P1_Backlog_a05",
        "P1_Backlog_a10",
        "P2_Hybrid",
        "P3_TimeHybrid",
        "P4_Hetero",
        "P5_Energy",
        "P6_Weighted"
    };

    std::vector<SweepPoint> points;
    auto base_cfg = [&]() {
        WorkloadConfig c;
        c.num_jobs = num_jobs;
        c.num_cores = 4;
        c.bandwidth_bps = 1'000'000;
        c.target_utilization = 0.85;
        c.target_ccr = 1.5;
        c.branch_asymmetry = 5.0;
        c.light_branch_prob = 0.5;
        c.prop_latency_us = 10;
        c.deadline_slack_factor = 1.25;
        c.correlated_topology = true;
        return c;
    };

    // Sweep A: Communication-to-Computation Ratio (CCR)
    for (double ccr : {0.1, 1.0, 3.0, 5.0}) {
        WorkloadConfig c = base_cfg();
        c.target_ccr = ccr;
        points.push_back({"A_CCR", c, CommMode::AlwaysNetwork, ExecMode::NonPreemptive, 1, false});
    }
    // Sweep B: Utilization & Overload (0.40 .. 1.30)
    for (double u : {0.40, 0.70, 0.95, 1.15, 1.30}) {
        WorkloadConfig c = base_cfg();
        c.target_utilization = u;
        points.push_back({"B_Utilization", c, CommMode::AlwaysNetwork, ExecMode::NonPreemptive, 1, false});
    }
    // Sweep C: Branch Asymmetry Ratio (1:1, 3:1, 10:1)
    for (double rho : {1.0, 3.0, 10.0}) {
        WorkloadConfig c = base_cfg();
        c.branch_asymmetry = rho;
        points.push_back({"C_Asymmetry", c, CommMode::AlwaysNetwork, ExecMode::NonPreemptive, 1, false});
    }
    // Sweep D: CPU Core Scaling (2, 4, 8)
    for (std::uint32_t m : {2u, 4u, 8u}) {
        WorkloadConfig c = base_cfg();
        c.num_cores = m;
        points.push_back({"D_Cores", c, CommMode::AlwaysNetwork, ExecMode::NonPreemptive, 1, false});
    }
    // Sweep E: Topology Ablation (simple if-else vs. correlated parallel branch)
    for (bool corr : {false, true}) {
        WorkloadConfig c = base_cfg();
        c.correlated_topology = corr;
        points.push_back({"E_Topology", c, CommMode::AlwaysNetwork, ExecMode::NonPreemptive, 1, false});
    }
    // Sweep F: Moderate-Congestion Regime (unsaturated sweet spot, slack=1.6)
    for (double ccr : {0.25, 0.40, 0.55, 0.70}) {
        WorkloadConfig c = base_cfg();
        c.target_utilization = 0.80;
        c.target_ccr = ccr;
        c.deadline_slack_factor = 1.60;
        points.push_back({"F_ModerateCCR", c, CommMode::AlwaysNetwork, ExecMode::NonPreemptive, 1, false});
    }
    // Sweep G: Always-Network vs. Locality-Aware (critical-chain core affinity)
    for (CommMode cm : {CommMode::AlwaysNetwork, CommMode::LocalityAware}) {
        WorkloadConfig c = base_cfg();
        points.push_back({"G_Locality", c, cm, ExecMode::NonPreemptive, 1, true});
    }
    // Sweep H: Multi-Channel Scaling (q = 1, 2, 4 shared channels)
    for (std::uint32_t q : {1u, 2u, 4u}) {
        WorkloadConfig c = base_cfg();
        points.push_back({"H_Channels", c, CommMode::AlwaysNetwork, ExecMode::NonPreemptive, q, false});
    }
    // Sweep I: Non-Preemptive vs. Preemptive CPU Execution (CCR=0.40, slack=1.45)
    for (ExecMode em : {ExecMode::NonPreemptive, ExecMode::Preemptive}) {
        WorkloadConfig c = base_cfg();
        c.target_ccr = 0.40;
        c.deadline_slack_factor = 1.45;
        points.push_back({"I_Preemption", c, CommMode::AlwaysNetwork, em, 1, false});
    }
    // Sweep J: Preemption Context-Switch Overhead Break-Even
    for (TimeUs csw : {0, 5, 15, 30}) {
        WorkloadConfig c = base_cfg();
        c.target_ccr = 0.40;
        c.deadline_slack_factor = 1.45;
        points.push_back({"J_CtxSwitch", c, CommMode::AlwaysNetwork,
                          ExecMode::Preemptive, 1, false, csw, 1.0, false, 3});
    }
    // Sweep K: Actual Execution Time <= WCET (early completion slack)
    for (double min_r : {1.0, 0.7, 0.5}) {
        WorkloadConfig c = base_cfg();
        c.target_ccr = 0.40;
        c.deadline_slack_factor = 1.45;
        points.push_back({"K_EarlyExec", c, CommMode::AlwaysNetwork,
                          ExecMode::NonPreemptive, 1, false, 0, min_r, false, 3});
    }
    // Sweep L: Parameterized Random Multi-Way Nested c-DAGs (2, 3, 4 branches) — stressed
    for (std::uint32_t nb : {2u, 3u, 4u}) {
        WorkloadConfig c = base_cfg();
        c.target_utilization = 0.85;
        c.target_ccr = 0.45;
        c.deadline_slack_factor = 1.25;
        points.push_back({"L_RandomCDAG", c, CommMode::AlwaysNetwork,
                          ExecMode::NonPreemptive, 1, false, 0, 1.0, true, nb, 4});
    }
    // Sweep M: P2-Hybrid per-channel congestion threshold ablation (q = 1, 4)
    for (std::uint32_t q : {1u, 4u}) {
        for (std::size_t thr : {std::size_t{1}, std::size_t{2}, std::size_t{4}, std::size_t{8}}) {
            WorkloadConfig c = base_cfg();
            c.target_ccr = 1.5;
            c.deadline_slack_factor = 1.25;
            points.push_back({"M_HybridThreshold", c, CommMode::AlwaysNetwork,
                              ExecMode::NonPreemptive, q, false, 0, 1.0, false, 3, thr});
        }
    }
    // Sweep N: Homogeneous vs. Heterogeneous big.LITTLE (same 400% total capacity)
    for (double ccr : {0.40, 1.50}) {
        WorkloadConfig c = base_cfg();
        c.target_ccr = ccr;
        c.deadline_slack_factor = (ccr < 1.0) ? 1.45 : 1.25;
        points.push_back({"N_Heterogeneous", c, CommMode::AlwaysNetwork,
                          ExecMode::NonPreemptive, 1, false, 0, 1.0, false, 3, 4,
                          {100u, 100u, 100u, 100u}, "Homogeneous"});
        points.push_back({"N_Heterogeneous", c, CommMode::AlwaysNetwork,
                          ExecMode::NonPreemptive, 1, false, 0, 1.0, false, 3, 4,
                          {150u, 150u, 50u, 50u}, "BigLITTLE"});
    }
    // Sweep O: Sporadic Release Jitter Sensitivity (release_jitter_max)
    for (double jit : {0.0, 0.35, 0.70, 0.95}) {
        WorkloadConfig c = base_cfg();
        c.target_ccr = 0.40;
        c.deadline_slack_factor = 1.45;
        c.release_jitter_max = jit;
        points.push_back({"O_ReleaseJitter", c});
    }
    // Sweep P: Network Bandwidth Scaling (fixed 1 Mbps-calibrated messages on 0.5..4 Mbps links)
    for (BitsPerSec bw : {500'000, 1'000'000, 2'000'000, 4'000'000}) {
        WorkloadConfig c = base_cfg();
        c.target_ccr = 1.5;
        c.deadline_slack_factor = 1.25;
        points.push_back({"P_Bandwidth", c, CommMode::AlwaysNetwork, ExecMode::NonPreemptive,
                          1, false, 0, 1.0, false, 3, 4, {}, "Homogeneous", bw});
    }
    // Sweep Q: Multi-DAG Scale-Up (30..240 jobs, O(log N) heap scaling)
    for (std::size_t nj : {std::size_t{30}, std::size_t{60}, std::size_t{120}, std::size_t{240}}) {
        WorkloadConfig c = base_cfg();
        c.num_jobs = nj;
        c.target_ccr = 0.40;
        c.deadline_slack_factor = 1.45;
        points.push_back({"Q_ScaleUp", c});
    }
    // Sweep R: Overload Admission Control (NoAdmission vs. AdmissionControl)
    for (double u : {0.85, 1.15, 1.45}) {
        for (bool adm : {false, true}) {
            WorkloadConfig c = base_cfg();
            c.target_utilization = u;
            c.target_ccr = 0.40;
            c.deadline_slack_factor = 1.45;
            points.push_back({"R_OverloadAdmission", c, CommMode::AlwaysNetwork,
                              ExecMode::NonPreemptive, 1, false, 0, 1.0, false, 3, 4,
                              {}, "Homogeneous", 0, adm});
        }
    }
    // Sweep S: P1-Backlog Alpha Ablation (0.0 .. 4.0)
    for (double a : {0.0, 0.25, 0.5, 1.0, 2.0, 4.0}) {
        WorkloadConfig c1 = base_cfg();
        c1.target_ccr = 0.40;
        c1.deadline_slack_factor = 1.45;
        points.push_back({"S_AlphaAblation", c1, CommMode::AlwaysNetwork,
                          ExecMode::NonPreemptive, 1, false, 0, 1.0, false, 3, 4,
                          {}, "Homogeneous", 0, false, a});
        WorkloadConfig c2 = base_cfg();
        c2.target_ccr = 1.50;
        c2.deadline_slack_factor = 1.25;
        points.push_back({"S_AlphaAblation", c2, CommMode::LocalityAware,
                          ExecMode::NonPreemptive, 1, true, 0, 1.0, false, 3, 4,
                          {}, "Homogeneous", 0, false, a});
    }

    // Sweep T: Mixed-Criticality (30% high-weight w=4 jobs, 70% w=1 jobs)
    for (double ccr : {0.40, 1.50}) {
        WorkloadConfig c = base_cfg();
        c.target_ccr = ccr;
        c.deadline_slack_factor = (ccr < 1.0) ? 1.45 : 1.25;
        points.push_back({"T_MixedCriticality", c});
    }
    // Sweep U: Deadline Policy (ContinueOnMiss vs. AbortOnMiss under overload)
    for (double u : {0.85, 1.15, 1.45}) {
        for (DeadlinePolicy dp : {DeadlinePolicy::ContinueOnMiss, DeadlinePolicy::AbortOnMiss}) {
            WorkloadConfig c = base_cfg();
            c.target_utilization = u;
            c.target_ccr = 0.40;
            c.deadline_slack_factor = 1.45;
            points.push_back({"U_AbortPolicy", c, CommMode::AlwaysNetwork,
                              ExecMode::NonPreemptive, 1, false, 0, 1.0, false, 3, 4,
                              {}, "Homogeneous", 0, false, -1.0, dp});
        }
    }
    // Sweep V: Combined AdmissionControl + AbortOnMiss under overload
    for (double u : {0.85, 1.15, 1.45}) {
        WorkloadConfig c = base_cfg();
        c.target_utilization = u;
        c.target_ccr = 0.40;
        c.deadline_slack_factor = 1.45;
        points.push_back({"V_CombinedOverload", c, CommMode::AlwaysNetwork,
                          ExecMode::NonPreemptive, 1, false, 0, 1.0, false, 3, 4,
                          {}, "Homogeneous", 0, true, -1.0, DeadlinePolicy::AbortOnMiss});
    }

    std::ofstream out(out_csv);
    if (!out) {
        std::cerr << "Failed to open output CSV: " << out_csv << "\n";
        return 1;
    }
    out << "sweep,seed,num_cores,num_channels,bandwidth_bps,target_u,target_ccr,branch_asymmetry,correlated,comm_mode,exec_mode,ctx_switch_us,actual_min_ratio,rand_branches,hybrid_threshold,core_profile,release_jitter_max,admission_enabled,offered_jobs,admission_rate,goodput,alpha_param,deadline_policy,policy,"
           "total_jobs,deadline_misses,dmr,weighted_dmr,mean_tardiness_us,weighted_mean_tardiness_us,p95_tardiness_us,p99_tardiness_us,max_obs_tardiness_us,"
           "mean_latency_us,max_obs_latency_us,makespan_us,cpu_util,net_util,"
           "mean_msg_wait_us,cpu_energy_units,net_energy_units,total_energy_units,cpu_decisions,net_decisions,branch_recomputes,cpu_preemptions,total_ctx_switch_us,wall_time_us\n";
    out << std::fixed << std::setprecision(6);

    const std::size_t total_runs = points.size() * num_seeds * policies.size();
    std::cout << "Running " << points.size() << " configs x " << num_seeds
              << " seeds x " << policies.size() << " policies = " << total_runs
              << " simulations...\n";

    for (const SweepPoint& sp : points) {
        for (std::size_t s = 0; s < num_seeds; ++s) {
            const std::uint64_t seed = seed_base + s;
            std::vector<GeneratedJob> jobs;
            if (sp.random_cdag) {
                RandomCDAGConfig rc;
                rc.num_branches = sp.rand_branches;
                rc.include_nested_branch = true;
                rc.parallel_width = 2;
                rc.bandwidth_bps = sp.cfg.bandwidth_bps;
                rc.target_ccr = sp.cfg.target_ccr;
                rc.branch_asymmetry = sp.cfg.branch_asymmetry;
                rc.light_branch_prob = sp.cfg.light_branch_prob;
                rc.prop_latency_us = sp.cfg.prop_latency_us;
                rc.deadline_slack_factor = sp.cfg.deadline_slack_factor;
                jobs = generate_random_cdag_workload(
                    sp.cfg.num_jobs, sp.cfg.num_cores, sp.cfg.target_utilization, rc, seed);
            } else {
                jobs = generate_workload(sp.cfg, seed);
            }
            if (sp.apply_affinity) {
                apply_critical_chain_affinity(jobs, sp.cfg.num_cores);
            }
            if (sp.actual_exec_ratio_min < 1.0) {
                apply_early_exec(jobs, sp.actual_exec_ratio_min, seed);
            }

            if (sp.sweep_name == "T_MixedCriticality") {
                for (std::size_t idx = 0; idx < jobs.size(); ++idx) {
                    if (idx % 10 < 3) {
                        jobs[idx].dag.set_weight(4);
                    }
                }
            }
            const BitsPerSec eff_bw =
                (sp.sim_bandwidth_bps > 0) ? sp.sim_bandwidth_bps : sp.cfg.bandwidth_bps;
            const std::size_t offered_jobs = jobs.size();
            double admission_rate = 1.0;
            if (sp.admission_enabled) {
                AdmissionConfig acfg;
                acfg.max_cpu_utilization = 0.85;
                acfg.max_net_utilization = 0.85;
                acfg.window_us = 400;
                const AdmissionDecision dec = filter_workload_admission(
                    jobs, eff_bw, sp.cfg.num_cores, sp.num_channels, acfg);
                jobs = dec.admitted_jobs;
                admission_rate = dec.admission_rate;
            }
            const std::vector<std::string> run_policies =
                (sp.alpha_param >= 0.0)
                    ? std::vector<std::string>{"P1_Backlog_alpha"}
                    : policies;
            for (const std::string& pol_name : run_policies) {
                PolicyBundle pb;
                if (pol_name == "P1_Backlog_alpha") {
                    pb.name = pol_name;
                    pb.shared = std::make_unique<BranchAdaptiveSharedState>();
                    pb.cpu = std::make_unique<BranchAdaptiveCPUScheduler>(
                        sp.alpha_param, pb.shared.get());
                    pb.net = std::make_unique<BranchAdaptiveNetworkScheduler>(pb.shared.get());
                } else {
                    pb = make_policy(pol_name, sp.hybrid_threshold);
                }
                SimulationEngine eng(sp.cfg.num_cores, *pb.cpu,
                                     eff_bw, *pb.net, sp.num_channels);
                eng.set_comm_mode(sp.comm_mode);
                eng.set_exec_mode(sp.exec_mode);
                eng.set_context_switch_us(sp.context_switch_us);
                eng.set_deadline_policy(sp.deadline_policy);
                if (!sp.core_speeds.empty()) {
                    eng.set_core_speeds(sp.core_speeds);
                }
                for (const auto& j : jobs) {
                    eng.add_dag(j.dag, j.outcomes);
                }

                const auto t0 = std::chrono::steady_clock::now();
                const SimulationResult res = eng.run();
                const auto t1 = std::chrono::steady_clock::now();
                const auto wall_us =
                    std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();

                if (!res.all_tasks_completed || !res.no_cpu_overlaps ||
                    !res.no_network_overlaps) {
                    std::cerr << "Invariant failure in sweep=" << sp.sweep_name
                              << " seed=" << seed << " policy=" << pol_name << "\n";
                    return 2;
                }

                long double lat_sum = 0.0L;
                TimeUs max_lat = 0;
                for (const auto& kv : res.job_records) {
                    const TimeUs lat = kv.second.completion_time_us -
                                       kv.second.release_time_us;
                    lat_sum += static_cast<long double>(lat);
                    max_lat = std::max(max_lat, lat);
                }
                const double mean_lat =
                    res.metrics.completed_jobs > 0
                        ? static_cast<double>(lat_sum /
                                              static_cast<long double>(res.metrics.completed_jobs))
                        : 0.0;
                const double cpu_util = compute_cpu_utilization(res, sp.cfg.num_cores);

                const std::size_t on_time_jobs =
                    (res.metrics.completed_jobs >= res.metrics.deadline_misses)
                        ? (res.metrics.completed_jobs - res.metrics.deadline_misses)
                        : 0;
                const double goodput =
                    (offered_jobs > 0)
                        ? static_cast<double>(on_time_jobs) / static_cast<double>(offered_jobs)
                        : 0.0;

                out << sp.sweep_name << ","
                    << seed << ","
                    << sp.cfg.num_cores << ","
                    << sp.num_channels << ","
                    << eff_bw << ","
                    << sp.cfg.target_utilization << ","
                    << sp.cfg.target_ccr << ","
                    << sp.cfg.branch_asymmetry << ","
                    << (sp.cfg.correlated_topology ? 1 : 0) << ","
                    << (sp.comm_mode == CommMode::LocalityAware ? "LocalityAware" : "AlwaysNetwork") << ","
                    << (sp.exec_mode == ExecMode::Preemptive ? "Preemptive" : "NonPreemptive") << ","
                    << sp.context_switch_us << ","
                    << sp.actual_exec_ratio_min << ","
                    << sp.rand_branches << ","
                    << sp.hybrid_threshold << ","
                    << sp.core_profile << ","
                    << sp.cfg.release_jitter_max << ","
                    << (sp.admission_enabled ? 1 : 0) << ","
                    << offered_jobs << ","
                    << admission_rate << ","
                    << goodput << ","
                    << sp.alpha_param << ","
                    << (sp.deadline_policy == DeadlinePolicy::AbortOnMiss ? "AbortOnMiss" : "ContinueOnMiss") << ","
                    << pol_name << ","
                    << res.metrics.total_jobs << ","
                    << res.metrics.deadline_misses << ","
                    << res.metrics.deadline_miss_ratio << ","
                    << res.metrics.weighted_deadline_miss_ratio << ","
                    << res.metrics.mean_tardiness_us << ","
                    << res.metrics.weighted_mean_tardiness_us << ","
                    << res.metrics.p95_tardiness_us << ","
                    << res.metrics.p99_tardiness_us << ","
                    << res.metrics.max_observed_tardiness_us << ","
                    << mean_lat << ","
                    << max_lat << ","
                    << res.makespan_us << ","
                    << cpu_util << ","
                    << res.network_metrics.network_utilization << ","
                    << res.network_metrics.mean_queue_wait_us << ","
                    << res.metrics.cpu_energy_units << ","
                    << res.metrics.net_energy_units << ","
                    << res.metrics.total_energy_units << ","
                    << res.metrics.cpu_schedule_decisions << ","
                    << res.metrics.net_schedule_decisions << ","
                    << res.metrics.branch_recomputes << ","
                    << res.metrics.cpu_preemptions << ","
                    << res.metrics.total_context_switch_us << ","
                    << wall_us << "\n";
            }
        }
    }

    write_gantt_trace(gantt_csv);
    const std::string bounds_csv =
        (out_parent.empty() ? std::filesystem::path("bound_tightness.csv")
                            : out_parent / "bound_tightness.csv")
            .string();
    write_bound_tightness(bounds_csv);
    std::cout << "Done. Wrote " << out_csv << ", " << gantt_csv << ", and "
              << bounds_csv << "\n";
    return 0;
}
