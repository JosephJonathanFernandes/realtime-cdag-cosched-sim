"""Analysis and visualization script for Milestone 6 experiments.

Reads results/sweep_results.csv and results/gantt_trace.csv produced by
exp_runner.exe, computes mean +/- 95% confidence intervals and paired per-seed
differences (P1 - B5), writes results/summary_report.md, and generates 6
Matplotlib/NetworkX figures under results/.
"""

import math
from pathlib import Path
import numpy as np
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import networkx as nx

POLICY_ORDER = [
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
    "P6_Weighted",
]

POLICY_LABELS = {
    "B1_GEDF_FIFO": "B1: G-EDF+FIFO",
    "B2_GEDF_EDFNet": "B2: G-EDF+EDFNet",
    "B3_CPF_CPNet": "B3: CPF+CPNet",
    "B4_HLF_FIFO": "B4: HLF+FIFO",
    "B5_StaticCAE": "B5: Static-CAE",
    "P1_Core_a0": "P1-Core (a=0)",
    "P1_Backlog_a05": "P1-Backlog (a=0.5)",
    "P1_Backlog_a10": "P1-Backlog (a=1.0)",
    "P2_Hybrid": "P2-Hybrid",
    "P3_TimeHybrid": "P3-TimeHybrid",
    "P4_Hetero": "P4-Hetero",
    "P5_Energy": "P5-Energy",
    "P6_Weighted": "P6-Weighted",
}

COLORS = {
    "B1_GEDF_FIFO": "#7f7f7f",
    "B2_GEDF_EDFNet": "#9467bd",
    "B3_CPF_CPNet": "#8c564b",
    "B4_HLF_FIFO": "#bcbd22",
    "B5_StaticCAE": "#1f77b4",
    "P1_Core_a0": "#2ca02c",
    "P1_Backlog_a05": "#ff7f0e",
    "P1_Backlog_a10": "#d62728",
    "P2_Hybrid": "#17becf",
    "P3_TimeHybrid": "#e377c2",
    "P4_Hetero": "#393b79",
    "P5_Energy": "#1b9e77",
    "P6_Weighted": "#e7298a",
}


def ci95(series: pd.Series) -> float:
    n = len(series)
    if n <= 1:
        return 0.0
    return float(1.96 * series.std(ddof=1) / np.sqrt(n))


def wilcoxon_signed_rank_p(diffs: pd.Series) -> float:
    """Two-sided paired Wilcoxon signed-rank p-value (normal approx with tie correction)."""
    nz = np.asarray([float(d) for d in diffs if d != 0.0], dtype=float)
    n = len(nz)
    if n == 0:
        return 1.0
    abs_d = np.abs(nz)
    order = np.argsort(abs_d, kind="mergesort")
    sorted_abs = abs_d[order]
    ranks = np.empty(n, dtype=float)
    tie_sum = 0.0
    i = 0
    while i < n:
        j = i + 1
        while j < n and sorted_abs[j] == sorted_abs[i]:
            j += 1
        avg_rank = 0.5 * ((i + 1) + j)
        ranks[order[i:j]] = avg_rank
        t = j - i
        if t > 1:
            tie_sum += float(t * t * t - t)
        i = j
    w_pos = float(ranks[nz > 0.0].sum())
    mean_w = 0.25 * n * (n + 1.0)
    var_w = (n * (n + 1.0) * (2.0 * n + 1.0) - 0.5 * tie_sum) / 24.0
    if var_w <= 0.0:
        return 1.0
    z = (w_pos - mean_w) / math.sqrt(var_w)
    return float(math.erfc(abs(z) / math.sqrt(2.0)))


def plot_sweep(df: pd.DataFrame, sweep: str, x_col: str, xlabel: str,
               title: str, out_path: Path, policies=None) -> None:
    sub = df[df["sweep"] == sweep]
    use_policies = policies if policies else POLICY_ORDER
    fig, ax = plt.subplots(figsize=(8.2, 4.8))
    for pol in use_policies:
        p = sub[sub["policy"] == pol]
        if p.empty:
            continue
        grp = p.groupby(x_col)["dmr"].agg(["mean", ci95]).reset_index()
        ls = "--" if pol.startswith("P1_Backlog") else "-"
        lw = 2.4 if pol in ("B5_StaticCAE", "P1_Core_a0") else 1.6
        ax.errorbar(
            grp[x_col], grp["mean"] * 100.0, yerr=grp["ci95"] * 100.0,
            label=POLICY_LABELS.get(pol, pol),
            color=COLORS.get(pol, "#333333"),
            marker="o", capsize=3, linestyle=ls, linewidth=lw,
        )
    ax.set_xlabel(xlabel)
    ax.set_ylabel("Deadline Miss Ratio (%)")
    ax.set_title(title)
    ax.grid(True, alpha=0.3)
    ax.legend(fontsize=8, ncol=2, loc="best")
    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def plot_gantt(gantt_csv: Path, out_path: Path) -> None:
    gdf = pd.read_csv(gantt_csv)
    policies = ["B5_StaticCAE", "P1_Core_a0"]
    fig, axes = plt.subplots(len(policies), 1, figsize=(10.5, 5.2), sharex=True)
    job_colors = {1: "#1f77b4", 2: "#ff7f0e", 3: "#2ca02c", 4: "#d62728"}
    for ax, pol in zip(axes, policies):
        sub = gdf[gdf["policy"] == pol]
        rows = []
        for rtype in ["CPU", "NET"]:
            for rid in sorted(sub[sub["resource_type"] == rtype]["resource_id"].unique()):
                rows.append((rtype, rid))
        ymap = {key: i for i, key in enumerate(rows)}
        for _, row in sub.iterrows():
            y = ymap[(row["resource_type"], row["resource_id"])]
            dur = row["end_us"] - row["start_us"]
            c = job_colors.get(int(row["job_id"]), "#7f7f7f")
            hatch = "///" if row["resource_type"] == "NET" else None
            ax.barh(y, dur, left=row["start_us"], height=0.62, color=c,
                    edgecolor="black", linewidth=0.5, alpha=0.88, hatch=hatch)
            if dur >= 22:
                ax.text(row["start_us"] + dur / 2.0, y, row["label"],
                        ha="center", va="center", fontsize=6.5, color="white",
                        fontweight="bold")
        ax.set_yticks(list(ymap.values()))
        ax.set_yticklabels([f"{rt}{rid}" for rt, rid in rows])
        ax.set_title(f"{POLICY_LABELS.get(pol, pol)} — CPU & Network Serialization Schedule")
        ax.grid(True, axis="x", alpha=0.3)
    axes[-1].set_xlabel("Simulation Time (us)")
    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def plot_topology(out_path: Path) -> None:
    G = nx.DiGraph()
    nodes = {
        "A (1)": (0.0, 1.0, "#1f77b4"),
        "C1 (2)\n[branch]": (1.5, 2.0, "#ff7f0e"),
        "X (3)": (1.5, 0.8, "#1f77b4"),
        "P (7)": (1.5, -0.3, "#1f77b4"),
        "H (4)\n[X_2=0]": (3.2, 1.4, "#d62728"),
        "L (5)\n[X_2=1]": (3.2, 0.3, "#2ca02c"),
        "J (6)\n[AND+OR]": (4.8, 0.6, "#9467bd"),
    }
    pos = {k: (v[0], v[1]) for k, v in nodes.items()}
    colors = [v[2] for v in nodes.values()]
    for k in nodes:
        G.add_node(k)
    edges = [
        ("A (1)", "C1 (2)\n[branch]", "M=0"),
        ("A (1)", "X (3)", "15%"),
        ("A (1)", "P (7)", "15%"),
        ("X (3)", "H (4)\n[X_2=0]", "35% (H)"),
        ("X (3)", "L (5)\n[X_2=1]", "L"),
        ("H (4)\n[X_2=0]", "J (6)\n[AND+OR]", "OR:25%"),
        ("L (5)\n[X_2=1]", "J (6)\n[AND+OR]", "OR:L"),
        ("P (7)", "J (6)\n[AND+OR]", "AND:10%"),
    ]
    for u, v, lbl in edges:
        G.add_edge(u, v, label=lbl)

    fig, ax = plt.subplots(figsize=(9.0, 4.4))
    nx.draw_networkx_nodes(G, pos, node_color=colors, node_size=2400,
                           edgecolors="black", linewidths=1.0, ax=ax)
    nx.draw_networkx_labels(G, pos, font_size=8, font_color="white",
                            font_weight="bold", ax=ax)
    nx.draw_networkx_edges(G, pos, arrowstyle="-|>", arrowsize=16,
                           width=1.6, edge_color="#333333", ax=ax,
                           min_source_margin=24, min_target_margin=24)
    edge_labels = {(u, v): lbl for u, v, lbl in edges}
    nx.draw_networkx_edge_labels(G, pos, edge_labels=edge_labels, font_size=7.5, ax=ax)
    ax.set_title("Correlated Conditional DAG Template (Hybrid AND+OR Join)")
    ax.axis("off")
    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def write_summary(df: pd.DataFrame, out_path: Path) -> None:
    lines = [
        "# Milestone 9 Empirical Experiment Summary",
        "",
        "> **Methodological Note:** All results below are empirical simulation measurements across",
        "> synthetic paired-seed workloads (not formal schedulability guarantees). `max_obs_tardiness_us`",
        "> is the maximum observed tardiness, not a proven worst-case bound. Paired Wilcoxon signed-rank",
        "> p-values use a two-sided tie-corrected normal approximation (`p = 1.0` when all paired diffs are 0).",
        "",
    ]

    def append_paired_block(sx_groups, lhs_pol: str, rhs_pol: str, label: str) -> None:
        lines.append("")
        lines.append(f"**Paired `{label}` ΔDMR (negative = first better):**")
        for key_label, sx in sx_groups:
            a = sx[sx["policy"] == lhs_pol].set_index("seed")["dmr"]
            b = sx[sx["policy"] == rhs_pol].set_index("seed")["dmr"]
            delta = (a - b).dropna() * 100.0
            pval = wilcoxon_signed_rank_p(delta)
            lines.append(
                f"- `{key_label}`: {delta.mean():+.2f} pp ± {ci95(delta):.2f} pp "
                f"(wins={int((delta < 0).sum())}, ties={int((delta == 0).sum())}, "
                f"losses={int((delta > 0).sum())}, p={pval:.4g})"
            )

    sweep_x = {
        "A_CCR": "target_ccr",
        "B_Utilization": "target_u",
        "C_Asymmetry": "branch_asymmetry",
        "D_Cores": "num_cores",
        "E_Topology": "correlated",
        "F_ModerateCCR": "target_ccr",
        "G_Locality": "comm_mode",
        "H_Channels": "num_channels",
        "I_Preemption": "exec_mode",
        "J_CtxSwitch": "ctx_switch_us",
        "K_EarlyExec": "actual_min_ratio",
        "L_RandomCDAG": "rand_branches",
        "O_ReleaseJitter": "release_jitter_max",
        "P_Bandwidth": "bandwidth_bps",
        "Q_ScaleUp": "total_jobs",
    }

    for sweep, x_col in sweep_x.items():
        sub = df[df["sweep"] == sweep]
        lines.append(f"## {sweep} (varying `{x_col}`)")
        lines.append("")
        lines.append("| " + x_col + " | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |")
        lines.append("| :---: | :--- | :---: | :---: | :---: | :---: | :---: |")
        sx_groups = []
        for xval in sorted(sub[x_col].unique()):
            sx = sub[sub[x_col] == xval]
            sx_groups.append((f"{x_col}={xval}", sx))
            for pol in ["B1_GEDF_FIFO", "B2_GEDF_EDFNet", "B3_CPF_CPNet",
                        "B5_StaticCAE", "P1_Core_a0", "P1_Backlog_a05",
                        "P1_Backlog_a10", "P2_Hybrid", "P3_TimeHybrid"]:
                sp = sx[sx["policy"] == pol]
                if sp.empty:
                    continue
                dmr_m = sp["dmr"].mean() * 100.0
                dmr_ci = ci95(sp["dmr"]) * 100.0
                tard_m = sp["mean_tardiness_us"].mean()
                p95_m = sp["p95_tardiness_us"].mean()
                nutil = sp["net_util"].mean()
                wall = sp["wall_time_us"].mean()
                lines.append(
                    f"| {xval} | {POLICY_LABELS[pol]} | {dmr_m:.2f} ± {dmr_ci:.2f} "
                    f"| {tard_m:.1f} | {p95_m:.1f} | {nutil:.3f} | {wall:.0f} |"
                )
        append_paired_block(sx_groups, "P1_Core_a0", "B5_StaticCAE", "P1-Core - B5_StaticCAE")
        append_paired_block(sx_groups, "P2_Hybrid", "B2_GEDF_EDFNet", "P2-Hybrid - B2_GEDF_EDFNet")
        append_paired_block(sx_groups, "P2_Hybrid", "P1_Core_a0", "P2-Hybrid - P1-Core")
        append_paired_block(sx_groups, "P3_TimeHybrid", "P1_Core_a0", "P3-TimeHybrid - P1-Core")
        append_paired_block(sx_groups, "P3_TimeHybrid", "P2_Hybrid", "P3-TimeHybrid - P2-Hybrid")
        lines.append("")

    msub = df[df["sweep"] == "M_HybridThreshold"]
    if not msub.empty:
        lines.append("## M_HybridThreshold (varying `num_channels`, `hybrid_threshold`)")
        lines.append("")
        lines.append("| q | k/ch | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |")
        lines.append("| :---: | :---: | :--- | :---: | :---: | :---: | :---: |")
        mgroups = []
        for qval in sorted(msub["num_channels"].unique()):
            for thr in sorted(msub[msub["num_channels"] == qval]["hybrid_threshold"].unique()):
                sx = msub[(msub["num_channels"] == qval) & (msub["hybrid_threshold"] == thr)]
                mgroups.append((f"q={qval},k={thr}", sx))
                for pol in ["B2_GEDF_EDFNet", "P1_Core_a0", "P2_Hybrid"]:
                    sp = sx[sx["policy"] == pol]
                    if sp.empty:
                        continue
                    lines.append(
                        f"| {qval} | {thr} | {POLICY_LABELS[pol]} "
                        f"| {sp['dmr'].mean() * 100.0:.2f} ± {ci95(sp['dmr']) * 100.0:.2f} "
                        f"| {sp['mean_tardiness_us'].mean():.1f} "
                        f"| {sp['net_util'].mean():.3f} | {sp['wall_time_us'].mean():.0f} |"
                    )
        append_paired_block(mgroups, "P2_Hybrid", "B2_GEDF_EDFNet", "P2-Hybrid - B2_GEDF_EDFNet")
        append_paired_block(mgroups, "P2_Hybrid", "P1_Core_a0", "P2-Hybrid - P1-Core")
        lines.append("")

    nsub = df[df["sweep"] == "N_Heterogeneous"]
    if not nsub.empty:
        lines.append("## N_Heterogeneous (varying `target_ccr`, `core_profile`)")
        lines.append("")
        lines.append("| CCR | Profile | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Energy |")
        lines.append("| :---: | :---: | :--- | :---: | :---: | :---: | :---: |")
        ngroups = []
        for ccr in sorted(nsub["target_ccr"].unique()):
            for prof in ["Homogeneous", "BigLITTLE"]:
                sx = nsub[(nsub["target_ccr"] == ccr) & (nsub["core_profile"] == prof)]
                if sx.empty:
                    continue
                ngroups.append((f"CCR={ccr},{prof}", sx))
                for pol in ["B1_GEDF_FIFO", "B2_GEDF_EDFNet", "B5_StaticCAE",
                            "P1_Core_a0", "P2_Hybrid", "P3_TimeHybrid",
                            "P4_Hetero", "P5_Energy"]:
                    sp = sx[sx["policy"] == pol]
                    if sp.empty:
                        continue
                    lines.append(
                        f"| {ccr} | {prof} | {POLICY_LABELS[pol]} "
                        f"| {sp['dmr'].mean() * 100.0:.2f} ± {ci95(sp['dmr']) * 100.0:.2f} "
                        f"| {sp['mean_tardiness_us'].mean():.1f} "
                        f"| {sp['net_util'].mean():.3f} | {sp['total_energy_units'].mean():.0f} |"
                    )
        append_paired_block(ngroups, "P1_Core_a0", "B5_StaticCAE", "P1-Core - B5_StaticCAE")
        append_paired_block(ngroups, "P4_Hetero", "P1_Core_a0", "P4-Hetero - P1-Core")
        append_paired_block(ngroups, "P5_Energy", "P1_Core_a0", "P5-Energy - P1-Core")
        append_paired_block(ngroups, "P3_TimeHybrid", "P2_Hybrid", "P3-TimeHybrid - P2-Hybrid")
        lines.append("")

    rsub = df[df["sweep"] == "R_OverloadAdmission"]
    if not rsub.empty:
        lines.append("## R_OverloadAdmission (varying `target_u`, `admission_enabled`)")
        lines.append("")
        lines.append("| target_u | Adm | Policy | Admitted DMR (%) ±95% CI | Admit Rate (%) | Goodput (%) |")
        lines.append("| :---: | :---: | :--- | :---: | :---: | :---: |")
        for uval in sorted(rsub["target_u"].unique()):
            for adm in [0, 1]:
                sx = rsub[(rsub["target_u"] == uval) & (rsub["admission_enabled"] == adm)]
                for pol in ["B2_GEDF_EDFNet", "P1_Core_a0", "P2_Hybrid"]:
                    sp = sx[sx["policy"] == pol]
                    if sp.empty:
                        continue
                    lines.append(
                        f"| {uval} | {adm} | {POLICY_LABELS[pol]} "
                        f"| {sp['dmr'].mean() * 100.0:.2f} ± {ci95(sp['dmr']) * 100.0:.2f} "
                        f"| {sp['admission_rate'].mean() * 100.0:.1f} "
                        f"| {sp['goodput'].mean() * 100.0:.1f} |"
                    )
        lines.append("")

    ssub = df[df["sweep"] == "S_AlphaAblation"]
    if not ssub.empty:
        lines.append("## S_AlphaAblation (varying `comm_mode`, `alpha_param`)")
        lines.append("")
        lines.append("| comm_mode | alpha | DMR (%) ±95% CI | Mean Tard. (us) | Net Util |")
        lines.append("| :---: | :---: | :---: | :---: | :---: |")
        for cm in ["AlwaysNetwork", "LocalityAware"]:
            sc = ssub[ssub["comm_mode"] == cm]
            for a in sorted(sc["alpha_param"].unique()):
                sa = sc[sc["alpha_param"] == a]
                lines.append(
                    f"| {cm} | {a} | {sa['dmr'].mean() * 100.0:.2f} ± {ci95(sa['dmr']) * 100.0:.2f} "
                    f"| {sa['mean_tardiness_us'].mean():.1f} | {sa['net_util'].mean():.3f} |"
                )
        lines.append("")

    tsub = df[df["sweep"] == "T_MixedCriticality"]
    if not tsub.empty:
        lines.append("## T_MixedCriticality (30% w=4, 70% w=1)")
        lines.append("")
        lines.append("| CCR | Policy | Unweighted DMR (%) | Weighted DMR (%) ±95% CI | Weighted Tard. (us) |")
        lines.append("| :---: | :--- | :---: | :---: | :---: |")
        for ccr in sorted(tsub["target_ccr"].unique()):
            sc = tsub[tsub["target_ccr"] == ccr]
            for pol in ["B2_GEDF_EDFNet", "B5_StaticCAE", "P1_Core_a0", "P2_Hybrid", "P6_Weighted"]:
                sp = sc[sc["policy"] == pol]
                if sp.empty:
                    continue
                lines.append(
                    f"| {ccr} | {POLICY_LABELS[pol]} "
                    f"| {sp['dmr'].mean() * 100.0:.2f} "
                    f"| {sp['weighted_dmr'].mean() * 100.0:.2f} ± {ci95(sp['weighted_dmr']) * 100.0:.2f} "
                    f"| {sp['weighted_mean_tardiness_us'].mean():.1f} |"
                )
        lines.append("")

    usub = df[df["sweep"] == "U_AbortPolicy"]
    if not usub.empty:
        lines.append("## U_AbortPolicy (ContinueOnMiss vs. AbortOnMiss)")
        lines.append("")
        lines.append("| target_u | DeadlinePolicy | Policy | DMR (%) ±95% CI | Goodput (%) |")
        lines.append("| :---: | :---: | :--- | :---: | :---: |")
        for uval in sorted(usub["target_u"].unique()):
            for dp in ["ContinueOnMiss", "AbortOnMiss"]:
                sx = usub[(usub["target_u"] == uval) & (usub["deadline_policy"] == dp)]
                for pol in ["B2_GEDF_EDFNet", "P1_Core_a0", "P2_Hybrid"]:
                    sp = sx[sx["policy"] == pol]
                    if sp.empty:
                        continue
                    lines.append(
                        f"| {uval} | {dp} | {POLICY_LABELS[pol]} "
                        f"| {sp['dmr'].mean() * 100.0:.2f} ± {ci95(sp['dmr']) * 100.0:.2f} "
                        f"| {sp['goodput'].mean() * 100.0:.1f} |"
                    )
        lines.append("")

    vsub = df[df["sweep"] == "V_CombinedOverload"]
    if not vsub.empty:
        lines.append("## V_CombinedOverload (AdmissionControl + AbortOnMiss)")
        lines.append("")
        lines.append("| target_u | Policy | Admitted DMR (%) ±95% CI | Admit Rate (%) | Goodput (%) |")
        lines.append("| :---: | :--- | :---: | :---: | :---: |")
        for uval in sorted(vsub["target_u"].unique()):
            sx = vsub[vsub["target_u"] == uval]
            for pol in ["B2_GEDF_EDFNet", "P1_Core_a0", "P2_Hybrid"]:
                sp = sx[sx["policy"] == pol]
                if sp.empty:
                    continue
                lines.append(
                    f"| {uval} | {POLICY_LABELS[pol]} "
                    f"| {sp['dmr'].mean() * 100.0:.2f} ± {ci95(sp['dmr']) * 100.0:.2f} "
                    f"| {sp['admission_rate'].mean() * 100.0:.1f} "
                    f"| {sp['goodput'].mean() * 100.0:.1f} |"
                )
        lines.append("")

    out_path.write_text("\n".join(lines), encoding="utf-8")


def plot_locality(df: pd.DataFrame, out_path: Path) -> None:
    sub = df[df["sweep"] == "G_Locality"]
    if sub.empty:
        return
    pols = ["B1_GEDF_FIFO", "B2_GEDF_EDFNet", "B3_CPF_CPNet", "B5_StaticCAE", "P1_Core_a0", "P2_Hybrid"]
    x = np.arange(len(pols))
    width = 0.36
    fig, ax = plt.subplots(figsize=(8.6, 4.6))
    for i, mode in enumerate(["AlwaysNetwork", "LocalityAware"]):
        means, errs = [], []
        for pol in pols:
            s = sub[(sub["comm_mode"] == mode) & (sub["policy"] == pol)]["dmr"]
            means.append(s.mean() * 100.0)
            errs.append(ci95(s) * 100.0)
        offset = -width / 2.0 if i == 0 else width / 2.0
        color = "#1f77b4" if i == 0 else "#2ca02c"
        ax.bar(x + offset, means, width, yerr=errs, capsize=3, label=mode, color=color, alpha=0.88)
    ax.set_xticks(x)
    ax.set_xticklabels([POLICY_LABELS[p] for p in pols], fontsize=8)
    ax.set_ylabel("Deadline Miss Ratio (%)")
    ax.set_title("Always-Network vs. Locality-Aware (Critical-Chain Core Affinity, CCR=1.5)")
    ax.grid(True, axis="y", alpha=0.3)
    ax.legend()
    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def plot_grouped_bar(df: pd.DataFrame, sweep: str, group_col: str, groups,
                     ylabel: str, title: str, out_path: Path) -> None:
    sub = df[df["sweep"] == sweep]
    if sub.empty:
        return
    pols = ["B1_GEDF_FIFO", "B2_GEDF_EDFNet", "B3_CPF_CPNet", "B5_StaticCAE", "P1_Core_a0", "P2_Hybrid"]
    x = np.arange(len(pols))
    width = 0.36
    palette = ["#1f77b4", "#2ca02c", "#ff7f0e"]
    fig, ax = plt.subplots(figsize=(8.6, 4.6))
    for i, grp in enumerate(groups):
        means, errs = [], []
        for pol in pols:
            s = sub[(sub[group_col] == grp) & (sub["policy"] == pol)]["dmr"]
            means.append(s.mean() * 100.0)
            errs.append(ci95(s) * 100.0)
        offset = -width / 2.0 if i == 0 else width / 2.0
        ax.bar(x + offset, means, width, yerr=errs, capsize=3,
               label=str(grp), color=palette[i % len(palette)], alpha=0.88)
    ax.set_xticks(x)
    ax.set_xticklabels([POLICY_LABELS[p] for p in pols], fontsize=8)
    ax.set_ylabel(ylabel)
    ax.set_title(title)
    ax.grid(True, axis="y", alpha=0.3)
    ax.legend()
    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def plot_hybrid_threshold(df: pd.DataFrame, out_path: Path) -> None:
    sub = df[df["sweep"] == "M_HybridThreshold"]
    if sub.empty:
        return
    qvals = sorted(sub["num_channels"].unique())
    fig, axes = plt.subplots(1, len(qvals), figsize=(10.2, 4.4), sharey=False)
    if len(qvals) == 1:
        axes = [axes]
    for ax, qval in zip(axes, qvals):
        sq = sub[sub["num_channels"] == qval]
        grp = sq[sq["policy"] == "P2_Hybrid"].groupby("hybrid_threshold")["dmr"].agg(["mean", ci95]).reset_index()
        ax.errorbar(
            grp["hybrid_threshold"], grp["mean"] * 100.0, yerr=grp["ci95"] * 100.0,
            label=POLICY_LABELS["P2_Hybrid"], color=COLORS["P2_Hybrid"],
            marker="o", capsize=3, linewidth=2.2,
        )
        for ref_pol, ls in [("B2_GEDF_EDFNet", "--"), ("P1_Core_a0", ":")]:
            ref_mean = sq[sq["policy"] == ref_pol]["dmr"].mean() * 100.0
            ax.axhline(ref_mean, color=COLORS[ref_pol], linestyle=ls, linewidth=1.6,
                       label=f"{POLICY_LABELS[ref_pol]} ({ref_mean:.2f}%)")
        ax.set_xlabel("Per-Channel Enter Threshold (k / channel)")
        ax.set_ylabel("Deadline Miss Ratio (%)")
        ax.set_title(f"P2-Hybrid Threshold Ablation (q = {qval}, CCR=1.5)")
        ax.set_xticks(sorted(sq["hybrid_threshold"].unique()))
        ax.grid(True, alpha=0.3)
        ax.legend(fontsize=8, loc="best")
    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def plot_heterogeneous(df: pd.DataFrame, out_path: Path) -> None:
    sub = df[df["sweep"] == "N_Heterogeneous"]
    if sub.empty:
        return
    ccrs = sorted(sub["target_ccr"].unique())
    pols = ["B1_GEDF_FIFO", "B2_GEDF_EDFNet", "B5_StaticCAE",
            "P1_Core_a0", "P2_Hybrid", "P3_TimeHybrid", "P4_Hetero", "P5_Energy"]
    fig, axes = plt.subplots(1, len(ccrs), figsize=(11.0, 4.6), sharey=False)
    if len(ccrs) == 1:
        axes = [axes]
    x = np.arange(len(pols))
    width = 0.36
    for ax, ccr in zip(axes, ccrs):
        sc = sub[sub["target_ccr"] == ccr]
        for i, (prof, col) in enumerate([("Homogeneous", "#1f77b4"), ("BigLITTLE", "#ff7f0e")]):
            means, errs = [], []
            for pol in pols:
                s = sc[(sc["core_profile"] == prof) & (sc["policy"] == pol)]["dmr"]
                means.append(s.mean() * 100.0)
                errs.append(ci95(s) * 100.0)
            offset = -width / 2.0 if i == 0 else width / 2.0
            ax.bar(x + offset, means, width, yerr=errs, capsize=3,
                   label=prof, color=col, alpha=0.88)
        ax.set_xticks(x)
        ax.set_xticklabels([POLICY_LABELS[p] for p in pols], fontsize=7.5, rotation=15)
        ax.set_ylabel("Deadline Miss Ratio (%)")
        ax.set_title(f"Homogeneous vs. big.LITTLE (CCR={ccr}, 400% cap.)")
        ax.grid(True, axis="y", alpha=0.3)
        ax.legend(fontsize=8)
    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def plot_bound_tightness(bounds_csv: Path, out_path: Path) -> None:
    if not bounds_csv.exists():
        return
    bdf = pd.read_csv(bounds_csv)
    bdf["cfg"] = bdf.apply(lambda r: f"m={int(r['num_cores'])}, q={int(r['num_channels'])}", axis=1)
    cfgs = ["m=1, q=1", "m=2, q=1", "m=4, q=1", "m=4, q=2"]
    x = np.arange(len(cfgs))
    width = 0.25
    fig, ax = plt.subplots(figsize=(8.8, 4.7))
    for i, (col_name, lbl, color) in enumerate([
        ("isolated_lb_us", "Lower Bound (len G)", "#2ca02c"),
        ("observed_latency_us", "Observed (P1-Core)", "#1f77b4"),
        ("isolated_comm_ub_us", "Comm Upper Bound", "#d62728"),
    ]):
        means = [bdf[bdf["cfg"] == c][col_name].mean() for c in cfgs]
        errs = [ci95(bdf[bdf["cfg"] == c][col_name]) for c in cfgs]
        ax.bar(x + (i - 1) * width, means, width, yerr=errs, capsize=3,
               label=lbl, color=color, alpha=0.88)
    ax.set_xticks(x)
    ax.set_xticklabels(cfgs)
    ax.set_ylabel("Isolated Single-DAG Latency (us)")
    ax.set_title("Analytical Bounds vs. Observed Isolated c-DAG Latency (Heavy Branch, 15 Seeds)")
    ax.grid(True, axis="y", alpha=0.3)
    ax.legend(fontsize=8.5)
    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def plot_energy_pareto(df: pd.DataFrame, out_path: Path) -> None:
    sub = df[(df["sweep"] == "N_Heterogeneous") & (df["target_ccr"] == 0.40)]
    if sub.empty:
        return
    pols = ["B1_GEDF_FIFO", "B2_GEDF_EDFNet", "B5_StaticCAE",
            "P1_Core_a0", "P2_Hybrid", "P4_Hetero", "P5_Energy"]
    fig, ax = plt.subplots(figsize=(8.4, 4.8))
    for prof, marker in [("Homogeneous", "o"), ("BigLITTLE", "^")]:
        for pol in pols:
            s = sub[(sub["core_profile"] == prof) & (sub["policy"] == pol)]
            if s.empty:
                continue
            ax.scatter(
                s["total_energy_units"].mean() / 1000.0,
                s["dmr"].mean() * 100.0,
                color=COLORS.get(pol, "#333333"),
                marker=marker, s=80, edgecolors="black", linewidths=0.6,
                label=f"{POLICY_LABELS[pol]} ({prof})",
            )
    ax.set_xlabel("Mean Total Energy (k-units)")
    ax.set_ylabel("Deadline Miss Ratio (%)")
    ax.set_title("Energy vs. Deadline Miss Ratio (Homogeneous vs. big.LITTLE, CCR=0.40)")
    ax.grid(True, alpha=0.3)
    ax.legend(fontsize=6.8, ncol=2, loc="best")
    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def plot_scaleup(df: pd.DataFrame, out_path: Path) -> None:
    sub = df[df["sweep"] == "Q_ScaleUp"]
    if sub.empty:
        return
    pols = ["B2_GEDF_EDFNet", "B5_StaticCAE", "P1_Core_a0", "P2_Hybrid"]
    fig, axes = plt.subplots(1, 2, figsize=(10.5, 4.4))
    for pol in pols:
        p = sub[sub["policy"] == pol]
        if p.empty:
            continue
        gd = p.groupby("total_jobs")["dmr"].agg(["mean", ci95]).reset_index()
        gw = p.groupby("total_jobs")["wall_time_us"].agg(["mean", ci95]).reset_index()
        axes[0].errorbar(gd["total_jobs"], gd["mean"] * 100.0, yerr=gd["ci95"] * 100.0,
                         label=POLICY_LABELS[pol], color=COLORS[pol], marker="o", capsize=3)
        axes[1].errorbar(gw["total_jobs"], gw["mean"] / 1000.0, yerr=gw["ci95"] / 1000.0,
                         label=POLICY_LABELS[pol], color=COLORS[pol], marker="o", capsize=3)
    axes[0].set_xlabel("Jobs per Run")
    axes[0].set_ylabel("Deadline Miss Ratio (%)")
    axes[0].set_title("DMR vs. Workload Scale (30..240 Jobs)")
    axes[0].grid(True, alpha=0.3)
    axes[0].legend(fontsize=8)
    axes[1].set_xlabel("Jobs per Run")
    axes[1].set_ylabel("Simulator Wall-Clock Time (ms)")
    axes[1].set_title("O(log N) Heap Wall-Clock Scaling (30..240 Jobs)")
    axes[1].grid(True, alpha=0.3)
    axes[1].legend(fontsize=8)
    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def plot_overload_admission(df: pd.DataFrame, out_path: Path) -> None:
    sub = df[df["sweep"] == "R_OverloadAdmission"]
    if sub.empty:
        return
    pols = ["B2_GEDF_EDFNet", "P1_Core_a0", "P2_Hybrid"]
    fig, axes = plt.subplots(1, 2, figsize=(10.5, 4.4))
    for adm, ls, tag in [(0, "--", "NoAdm"), (1, "-", "AdmCtrl")]:
        sa = sub[sub["admission_enabled"] == adm]
        for pol in pols:
            p = sa[sa["policy"] == pol]
            if p.empty:
                continue
            gd = p.groupby("target_u")["dmr"].agg(["mean", ci95]).reset_index()
            gg = p.groupby("target_u")["goodput"].agg(["mean", ci95]).reset_index()
            lbl = f"{POLICY_LABELS[pol]} ({tag})"
            axes[0].errorbar(gd["target_u"], gd["mean"] * 100.0, yerr=gd["ci95"] * 100.0,
                             label=lbl, color=COLORS[pol], linestyle=ls, marker="o", capsize=3)
            axes[1].errorbar(gg["target_u"], gg["mean"] * 100.0, yerr=gg["ci95"] * 100.0,
                             label=lbl, color=COLORS[pol], linestyle=ls, marker="o", capsize=3)
    axes[0].set_xlabel("Offered CPU Utilization")
    axes[0].set_ylabel("Admitted Deadline Miss Ratio (%)")
    axes[0].set_title("Admitted DMR vs. Overload (Admission Control)")
    axes[0].grid(True, alpha=0.3)
    axes[0].legend(fontsize=7)
    axes[1].set_xlabel("Offered CPU Utilization")
    axes[1].set_ylabel("Effective Goodput (% On-Time / Offered)")
    axes[1].set_title("Effective Goodput vs. Overload")
    axes[1].grid(True, alpha=0.3)
    axes[1].legend(fontsize=7)
    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def plot_alpha_ablation(df: pd.DataFrame, out_path: Path) -> None:
    sub = df[df["sweep"] == "S_AlphaAblation"]
    if sub.empty:
        return
    fig, ax = plt.subplots(figsize=(8.2, 4.6))
    for cm, col, lbl in [
        ("AlwaysNetwork", "#1f77b4", "AlwaysNetwork (CCR=0.40)"),
        ("LocalityAware", "#d62728", "LocalityAware (CCR=1.50)"),
    ]:
        sc = sub[sub["comm_mode"] == cm]
        grp = sc.groupby("alpha_param")["dmr"].agg(["mean", ci95]).reset_index()
        ax.errorbar(grp["alpha_param"], grp["mean"] * 100.0, yerr=grp["ci95"] * 100.0,
                    label=lbl, color=col, marker="o", capsize=3, linewidth=2.0)
    ax.set_xlabel("Backlog Weight (alpha)")
    ax.set_ylabel("Deadline Miss Ratio (%)")
    ax.set_title("P1-Backlog Alpha Ablation (0.0 .. 4.0)")
    ax.grid(True, alpha=0.3)
    ax.legend(fontsize=8.5)
    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def plot_mixed_criticality(df: pd.DataFrame, out_path: Path) -> None:
    sub = df[df["sweep"] == "T_MixedCriticality"]
    if sub.empty:
        return
    pols = ["B2_GEDF_EDFNet", "B5_StaticCAE", "P1_Core_a0", "P2_Hybrid", "P6_Weighted"]
    ccrs = sorted(sub["target_ccr"].unique())
    fig, axes = plt.subplots(1, len(ccrs), figsize=(10.2, 4.4))
    if len(ccrs) == 1:
        axes = [axes]
    x = np.arange(len(pols))
    width = 0.36
    for ax, ccr in zip(axes, ccrs):
        sc = sub[sub["target_ccr"] == ccr]
        u_m = [sc[sc["policy"] == p]["dmr"].mean() * 100.0 for p in pols]
        w_m = [sc[sc["policy"] == p]["weighted_dmr"].mean() * 100.0 for p in pols]
        ax.bar(x - width / 2.0, u_m, width, label="Unweighted DMR", color="#7f7f7f", alpha=0.85)
        ax.bar(x + width / 2.0, w_m, width, label="Weighted DMR (30% w=4)", color="#e7298a", alpha=0.88)
        ax.set_xticks(x)
        ax.set_xticklabels([POLICY_LABELS[p] for p in pols], fontsize=7.5, rotation=15)
        ax.set_ylabel("Deadline Miss Ratio (%)")
        ax.set_title(f"Mixed-Criticality (CCR={ccr})")
        ax.grid(True, axis="y", alpha=0.3)
        ax.legend(fontsize=8)
    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def plot_abort_policy(df: pd.DataFrame, out_path: Path) -> None:
    sub = df[df["sweep"] == "U_AbortPolicy"]
    if sub.empty:
        return
    pols = ["B2_GEDF_EDFNet", "P1_Core_a0", "P2_Hybrid"]
    fig, ax = plt.subplots(figsize=(8.6, 4.6))
    for dp, ls in [("ContinueOnMiss", "--"), ("AbortOnMiss", "-")]:
        sd = sub[sub["deadline_policy"] == dp]
        for pol in pols:
            p = sd[sd["policy"] == pol]
            if p.empty:
                continue
            gg = p.groupby("target_u")["goodput"].agg(["mean", ci95]).reset_index()
            ax.errorbar(gg["target_u"], gg["mean"] * 100.0, yerr=gg["ci95"] * 100.0,
                        label=f"{POLICY_LABELS[pol]} ({dp})", color=COLORS[pol],
                        linestyle=ls, marker="o", capsize=3)
    ax.set_xlabel("Offered CPU Utilization")
    ax.set_ylabel("Effective Goodput (% On-Time / Offered)")
    ax.set_title("ContinueOnMiss vs. AbortOnMiss Under Overload (CCR=0.40)")
    ax.grid(True, alpha=0.3)
    ax.legend(fontsize=7.5, ncol=2)
    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def plot_combined_overload(df: pd.DataFrame, out_path: Path) -> None:
    u_sub = df[df["sweep"] == "U_AbortPolicy"]
    r_sub = df[df["sweep"] == "R_OverloadAdmission"]
    v_sub = df[df["sweep"] == "V_CombinedOverload"]
    if u_sub.empty or r_sub.empty or v_sub.empty:
        return
    pol = "P2_Hybrid"
    fig, ax = plt.subplots(figsize=(8.4, 4.6))
    series = [
        ("Baseline (Continue)", u_sub[(u_sub["deadline_policy"] == "ContinueOnMiss") & (u_sub["policy"] == pol)], "#7f7f7f", "--"),
        ("AbortOnMiss Only", u_sub[(u_sub["deadline_policy"] == "AbortOnMiss") & (u_sub["policy"] == pol)], "#1f77b4", "-"),
        ("Admission Only", r_sub[(r_sub["admission_enabled"] == 1) & (r_sub["policy"] == pol)], "#2ca02c", "-"),
        ("Admission + AbortOnMiss", v_sub[v_sub["policy"] == pol], "#d62728", "-."),
    ]
    for lbl, sub, col, ls in series:
        grp = sub.groupby("target_u")["goodput"].agg(["mean", ci95]).reset_index()
        ax.errorbar(grp["target_u"], grp["mean"] * 100.0, yerr=grp["ci95"] * 100.0,
                    label=lbl, color=col, linestyle=ls, marker="o", capsize=3, linewidth=2.0)
    ax.set_xlabel("Offered CPU Utilization")
    ax.set_ylabel("Effective Goodput (% On-Time / Offered)")
    ax.set_title("Overload Mitigation Comparison (P2-Hybrid, CCR=0.40)")
    ax.grid(True, alpha=0.3)
    ax.legend(fontsize=8.5)
    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def plot_overhead_frontier(df: pd.DataFrame, out_path: Path) -> None:
    sub = df[(df["sweep"] == "F_ModerateCCR") & (df["target_ccr"] == 0.40)]
    if sub.empty:
        return
    fig, ax = plt.subplots(figsize=(8.4, 4.8))
    for pol in POLICY_ORDER:
        p = sub[sub["policy"] == pol]
        if p.empty:
            continue
        ax.scatter(
            p["wall_time_us"].mean() / 1000.0,
            p["dmr"].mean() * 100.0,
            color=COLORS.get(pol, "#333333"),
            s=85, edgecolors="black", linewidths=0.6,
            label=POLICY_LABELS.get(pol, pol),
        )
    ax.set_xlabel("Mean Simulator Wall-Clock Time (ms)")
    ax.set_ylabel("Deadline Miss Ratio (%)")
    ax.set_title("Scheduler Overhead vs. DMR Frontier (Moderate CCR=0.40, slack=1.60)")
    ax.grid(True, alpha=0.3)
    ax.legend(fontsize=7.5, ncol=2, loc="best")
    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def main() -> None:
    root = Path(__file__).resolve().parent.parent
    res_dir = root / "results"
    sweep_csv = res_dir / "sweep_results.csv"
    gantt_csv = res_dir / "gantt_trace.csv"
    df = pd.read_csv(sweep_csv)

    plot_sweep(df, "A_CCR", "target_ccr", "Target CCR (Comm / Compute)",
               "DMR vs. Communication-to-Computation Ratio (U=0.85, m=4)",
               res_dir / "fig1_dmr_vs_ccr.png")
    plot_sweep(df, "B_Utilization", "target_u", "Nominal Worst-Case CPU Utilization",
               "DMR vs. System Load & Overload (CCR=1.5, m=4)",
               res_dir / "fig2_dmr_vs_utilization.png")
    plot_sweep(df, "C_Asymmetry", "branch_asymmetry", "Branch Asymmetry Ratio (Heavy / Light)",
               "DMR vs. Conditional Branch Asymmetry (U=0.85, CCR=1.5, m=4)",
               res_dir / "fig3_dmr_vs_asymmetry.png")
    plot_sweep(df, "D_Cores", "num_cores", "CPU Core Count (m)",
               "DMR vs. CPU Core Scaling (U=0.85, CCR=1.5, 1 Network Channel)",
               res_dir / "fig4_core_scaling.png")
    plot_gantt(gantt_csv, res_dir / "fig5_gantt_comparison.png")
    plot_topology(res_dir / "fig6_cdag_topology.png")
    plot_sweep(df, "F_ModerateCCR", "target_ccr", "Target CCR (Moderate-Congestion Window)",
               "DMR vs. Moderate CCR (U=0.80, slack=1.60, m=4)",
               res_dir / "fig7_moderate_congestion.png")
    plot_locality(df, res_dir / "fig8_locality_comparison.png")
    plot_sweep(df, "H_Channels", "num_channels", "Shared Network Channel Count (q)",
               "DMR vs. Multi-Channel Scaling (U=0.85, CCR=1.5, m=4)",
               res_dir / "fig9_multi_channel.png")
    plot_grouped_bar(df, "I_Preemption", "exec_mode", ["NonPreemptive", "Preemptive"],
                     "Deadline Miss Ratio (%)",
                     "Non-Preemptive vs. Preemptive CPU Execution (CCR=0.40, slack=1.45)",
                     res_dir / "fig10_preemption_comparison.png")
    plot_sweep(df, "J_CtxSwitch", "ctx_switch_us", "Preemption Context-Switch Overhead (us)",
               "DMR vs. Context-Switch Overhead (Preemptive, CCR=0.40, slack=1.45)",
               res_dir / "fig11_ctx_switch.png")
    plot_sweep(df, "K_EarlyExec", "actual_min_ratio", "Min Actual / WCET Ratio",
               "DMR vs. Early Task Completion (Actual <= WCET, CCR=0.40)",
               res_dir / "fig12_early_exec.png")
    plot_sweep(df, "L_RandomCDAG", "rand_branches", "Outer Multi-Way Branch Count",
               "DMR on Graduated Nested Multi-Way Random c-DAGs (q=1, CCR=0.45, slack=1.25)",
               res_dir / "fig13_random_cdag.png")
    plot_hybrid_threshold(df, res_dir / "fig14_hybrid_threshold.png")
    plot_heterogeneous(df, res_dir / "fig15_heterogeneous.png")
    plot_bound_tightness(res_dir / "bound_tightness.csv", res_dir / "fig16_bound_tightness.png")
    plot_sweep(df, "O_ReleaseJitter", "release_jitter_max", "Max Release Jitter Ratio",
               "DMR vs. Sporadic Release Jitter (U=0.85, CCR=0.40, slack=1.45)",
               res_dir / "fig17_release_jitter.png")
    plot_energy_pareto(df, res_dir / "fig18_energy_pareto.png")
    plot_sweep(df, "P_Bandwidth", "bandwidth_bps", "Network Bandwidth (bps)",
               "DMR vs. Network Bandwidth Scaling (Fixed 1 Mbps Workload)",
               res_dir / "fig19_bandwidth_scaling.png")
    plot_scaleup(df, res_dir / "fig20_scaleup.png")
    plot_overload_admission(df, res_dir / "fig21_overload_admission.png")
    plot_alpha_ablation(df, res_dir / "fig22_alpha_ablation.png")
    plot_mixed_criticality(df, res_dir / "fig23_mixed_criticality.png")
    plot_abort_policy(df, res_dir / "fig24_abort_policy.png")
    plot_combined_overload(df, res_dir / "fig25_combined_overload.png")
    plot_overhead_frontier(df, res_dir / "fig26_overhead_frontier.png")
    write_summary(df, res_dir / "summary_report.md")
    print("Generated 26 figures and results/summary_report.md.")


if __name__ == "__main__":
    main()
