"""Analysis and visualization script for Milestone 6 experiments.

Reads results/sweep_results.csv and results/gantt_trace.csv produced by
exp_runner.exe, computes mean +/- 95% confidence intervals and paired per-seed
differences (P1 - B5), writes results/summary_report.md, and generates 6
Matplotlib/NetworkX figures under results/.
"""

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
}


def ci95(series: pd.Series) -> float:
    n = len(series)
    if n <= 1:
        return 0.0
    return float(1.96 * series.std(ddof=1) / np.sqrt(n))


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
        "# Milestone 6 Empirical Experiment Summary",
        "",
        "> **Methodological Note:** All results below are empirical simulation measurements across",
        "> synthetic paired-seed workloads (not formal schedulability guarantees). `max_obs_tardiness_us`",
        "> is the maximum observed tardiness, not a proven worst-case bound.",
        "",
    ]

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
    }

    for sweep, x_col in sweep_x.items():
        sub = df[df["sweep"] == sweep]
        lines.append(f"## {sweep} (varying `{x_col}`)")
        lines.append("")
        lines.append("| " + x_col + " | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |")
        lines.append("| :---: | :--- | :---: | :---: | :---: | :---: |")
        for xval in sorted(sub[x_col].unique()):
            sx = sub[sub[x_col] == xval]
            for pol in ["B1_GEDF_FIFO", "B2_GEDF_EDFNet", "B3_CPF_CPNet",
                        "B5_StaticCAE", "P1_Core_a0", "P1_Backlog_a05",
                        "P1_Backlog_a10", "P2_Hybrid"]:
                sp = sx[sx["policy"] == pol]
                if sp.empty:
                    continue
                dmr_m = sp["dmr"].mean() * 100.0
                dmr_ci = ci95(sp["dmr"]) * 100.0
                tard_m = sp["mean_tardiness_us"].mean()
                nutil = sp["net_util"].mean()
                wall = sp["wall_time_us"].mean()
                lines.append(
                    f"| {xval} | {POLICY_LABELS[pol]} | {dmr_m:.2f} ± {dmr_ci:.2f} "
                    f"| {tard_m:.1f} | {nutil:.3f} | {wall:.0f} |"
                )
        # Paired per-seed delta: P1_Core - B5_StaticCAE
        lines.append("")
        lines.append(f"**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = P1 better):**")
        for xval in sorted(sub[x_col].unique()):
            sx = sub[sub[x_col] == xval]
            p1 = sx[sx["policy"] == "P1_Core_a0"].set_index("seed")["dmr"]
            b5 = sx[sx["policy"] == "B5_StaticCAE"].set_index("seed")["dmr"]
            delta = (p1 - b5).dropna() * 100.0
            lines.append(
                f"- `{x_col}={xval}`: {delta.mean():+.2f} pp ± {ci95(delta):.2f} pp "
                f"(wins={int((delta < 0).sum())}, ties={int((delta == 0).sum())}, "
                f"losses={int((delta > 0).sum())})"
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
               "DMR on Nested Multi-Way Random c-DAGs (q=2, CCR=0.55)",
               res_dir / "fig13_random_cdag.png")
    write_summary(df, res_dir / "summary_report.md")
    print("Generated 13 figures and results/summary_report.md.")


if __name__ == "__main__":
    main()
