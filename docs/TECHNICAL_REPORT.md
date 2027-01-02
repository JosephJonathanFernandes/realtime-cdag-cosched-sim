# Technical Report: Real-Time Co-Scheduling of Tasks and Messages in Conditional DAGs

> **Scope & Honesty Statement:** This is an independent undergraduate systems-research project inspired by the problem of co-scheduling computational tasks and communication messages in conditional Directed Acyclic Graphs (c-DAGs) under real-time constraints. All performance figures below are **empirical discrete-event simulation measurements** across synthetic paired-seed workloads â€” they do **not** constitute formal mathematical schedulability proofs, worst-case bounds, or claims of theoretical optimality or proven novelty.

---

## 1. Research Problem & Questions

Real-time parallel applications modeled as conditional DAGs couple three constraints:
1. **Computeâ€“Communication Coupling:** Tasks exchange messages over shared, bandwidth-limited channels. A downstream task cannot start until all required incoming messages finish transmitting and propagating.
2. **Conditional Execution (c-DAGs):** Runtime branch decisions select mutually exclusive paths and prune unselected subgraphs so they consume neither CPU nor network capacity.
3. **Priority Staleness Under Branching:** Before a branch resolves, communication-aware effective deadlines must conservatively assume the worst-case branch. When a shorter/lighter branch executes at runtime, static priorities become stale.

### Research Questions
- **RQ1 (Comparative Interaction Study):** When multiple c-DAGs compete for `m` CPU cores and `q` shared pipelined communication channels, how do decoupled CPU and network policies interact across compute-bound vs. communication-bound (CCR) regimes, core counts, and channel counts?
- **RQ2 (Branch-Adaptive Co-Scheduling Hypothesis):** Does dynamically recalculating communication-aware task and message urgencies upon runtime conditional branch resolution (`P1-Core`, `alpha = 0`) â€” and optionally adjusting for network backlog (`P1-Backlog`, `alpha > 0`) â€” measurably reduce Deadline Miss Ratio (DMR) and tardiness compared to static communication-aware co-scheduling (`B5`) and decoupled baselines (`B1`â€“`B4`), and in which regimes does it tie or regress?

---

## 2. Literature Grounding (Verified Bibliography)

Twelve peer-reviewed/archival publications informed our model and novelty boundary (full discussion in project Phase 2 notes):

- **Conditional DAG scheduling:** Melani et al. (ECRTS 2015, [10.1109/ECRTS.2015.26](https://doi.org/10.1109/ECRTS.2015.26)), Baruah et al. (ECRTS 2015, [10.1109/ECRTS.2015.27](https://doi.org/10.1109/ECRTS.2015.27)), Zahaf et al. (2019, [10.48550/arXiv.1901.02450](https://doi.org/10.48550/arXiv.1901.02450)), Baruah (RTNS 2021, [10.1145/3486166.3486184](https://doi.org/10.1145/3486166.3486184)), He et al. (IEEE TCAD 2023, [10.1109/TCAD.2023.3241221](https://doi.org/10.1109/TCAD.2023.3241221)).
- **Multiprocessor DAG scheduling:** Saifullah et al. (RTSJ 2013, [10.1007/s11241-012-9166-9](https://doi.org/10.1007/s11241-012-9166-9)), Li et al. (ECRTS 2014, [10.1109/ECRTS.2014.23](https://doi.org/10.1109/ECRTS.2014.23)).
- **Communication-aware scheduling:** Topcuoglu, Hariri, & Wu (IEEE TPDS 2002, [10.1109/71.993206](https://doi.org/10.1109/71.993206)).
- **Taskâ€“message co-scheduling:** Craciunas et al. (RTSJ 2016, [10.1007/s11241-015-9244-x](https://doi.org/10.1007/s11241-015-9244-x)), Minaeva et al. (IEEE TC 2018, [10.1109/TC.2017.2722443](https://doi.org/10.1109/TC.2017.2722443)), **SAFLA** â€” Roy, Devaraj, & Sarkar (IEEE TC 2023, [10.1109/TC.2022.3191970](https://doi.org/10.1109/TC.2022.3191970)).
- **Runtime resource reclamation:** He et al. (RTSJ 2024, [10.1007/s11241-024-09421-9](https://doi.org/10.1007/s11241-024-09421-9)).

**Novelty Boundary:** Joint taskâ€“message scheduling under shared-bus contention (SAFLA, 2023), intra-task c-DAG priority assignment (He et al., 2023), and CPU-only runtime slack reclamation (He et al., 2024) are **already established** in the literature. Our working hypothesis focuses strictly on **branch-adaptive reprioritization of coupled CPU and network urgencies** after runtime conditional branch resolution.

---

## 3. System Model, Equations & Engine Guarantees

- **Simulation clock:** Integer `TimeUs = std::int64_t` microseconds (zero floating point in timestamps or durations).
- **Network model:** `q >= 1` shared channels, strictly positive bandwidth `B > 0` bps, message size `M_e >= 0` bits, propagation latency `L_e >= 0` Âµs. Serialization time uses portable overflow-safe binary long division:
  $$T_{\text{ser}}(e) = \left\lceil \frac{M_e \times 10^6}{B} \right\rceil$$
  Channels are occupied only during `[start, start + T_ser)`; propagation `[start + T_ser, start + T_ser + L_e)` does **not** block the next queued message.
- **Zero-size & locality edges:**
  - `M_e = 0, L_e = 0`: pure precedence edge delivering at `now_us` inside the same Phase 1 drain.
  - `M_e = 0, L_e > 0`: zero-serialization delayed edge bypassing channel occupancy.
  - `CommMode::LocalityAware`: same-core `pinned_core` edges bypass the channel (`t_tx = 0`).
- **Two-Phase Timestamp Drain:** Every event at `now_us` is drained in strict total order `(timestamp, rank, job_id, task_id, dst_task_id, seq_id)` with ranks `JobRelease=1`, `TaskComplete=2`, `MsgChannelFree=3`, `MsgDelivered=4`, before Phase 2 dispatches ready tasks/messages.
- **Continue-on-miss:** Jobs execute to completion even after missing `d_k = R_k + D_k`; `F_k <= d_k` is on-time (`tardiness = 0`), `F_k > d_k` is a miss (`tardiness = F_k - d_k`).
- **Priority Estimates (Zero-Contention):** For active (unpruned) edges in reverse topological order:
  - $W_{\text{rem}}(v) = C_v + W_{\text{after}}(v)$
  - $LCT(v) = d_k - W_{\text{after}}(v)$, $\quad LST(v) = d_k - W_{\text{rem}}(v)$
  - $LMD(u,v) = LST(v)$, $\quad LMS(u,v) = LMD(u,v) - T_{\text{tx}}(u,v)$
  - `P1-Core` (`alpha = 0`): exact integer `LST^dyn(v)` and `LMS^dyn(e)`.
  - `P1-Backlog` (`alpha > 0`): $\text{Key}_{\text{CPU}}(v, t) = LST^{\text{dyn}}(v) - \alpha \cdot \hat{Q}_{\text{net}}(t, v)$, with $\hat{Q}_{\text{net}} = 0$ for sinks.
- **Preemption (Opt-in):** `ExecMode::Preemptive` allows strictly higher-priority ready tasks to preempt running tasks via lazy `generation` cancellation of stale `TaskComplete` events.

---

## 4. Verification Summary

| Suite | Scope | Tests | Status |
| :--- | :--- | :---: | :---: |
| `m1_tests` | DAG validation, task-first `add_edge()`, Kahn acyclicity, CPU ownership/overlap, overflow, Two-Phase drain | 27 | **Passed** |
| `m2_tests` | Relative/absolute deadlines, exact-boundary on-time, continue-on-miss, tardiness/DMR, Global EDF | 10 | **Passed** |
| `m3_tests` | Overflow-safe `T_ser`, pipelined channel reuse, zero-size bypass, AND-join readiness, network metrics | 13 | **Passed** |
| `m4_tests` | Conditional guards, causal/OR-group validation, nested & correlated branches, deferred edges, pruning | 9 | **Passed** |
| `m5_tests` | Worked Examples 1 & 2, CPF/HLF/EDF-Net, `P1-Backlog` regression test, determinism across all policies | 5 | **Passed** |
| `m6_tests` | Workload generator validation, determinism, zero-CCR, `LocalityAware` vs. `AlwaysNetwork` | 7 | **Passed** |
| `m7_tests` | Preemptive execution, branch-adaptive preemption, multi-channel (`q = 2`) concurrent & queued transfers | 5 | **Passed** |
| `m8_tests` | `P2-Hybrid` threshold/hysteresis, `context_switch_us`, `actual_exec_time_us <= WCET`, random c-DAGs, heap scaling | 6 | **Passed** |
| `m9_tests` | Channel-normalized `P2-Hybrid` hysteresis & dual heaps, preemptive view refresh, analytical isolated-DAG bounds | 6 | **Passed** |
| `m10_tests` | Graduated multi-way c-DAG arms, `P3-TimeHybrid` backlog-time hysteresis, heterogeneous core speeds, bound tightness | 6 | **Passed** |
| `m11_tests` | `P4-Hetero` `select_core` hook, big-core preservation, `p95`/`p99` tardiness percentiles, `release_jitter_max` | 4 | **Passed** |
| `m12_tests` | Cubic CMOS energy model, work-conserving `P4-Hetero` empty-queue guard, monotonic bandwidth scaling | 3 | **Passed** |
| `m13_tests` | `P5-Energy` slack-reclaiming energy savings & tight-task big-core fallback | 2 | **Passed** |
| `m14_tests` | `AdmissionController` isolated-bound rejection, overload shedding, config validation | 3 | **Passed** |
| `m15_tests` | Perfetto/`chrome://tracing` JSON exporter event & error-handling tests | 2 | **Passed** |
| `m16_tests` | DAG priority weights, weighted DMR/tardiness, `P6-Weighted` CPU & network priority | 3 | **Passed** |
| `m17_tests` | `DeadlinePolicy::AbortOnMiss` rank-5 `DeadlineCheck`, exact-boundary survival, core/network cleanup | 3 | **Passed** |
| `m19_tests` | Benchmark `dag_io` round-trip, preemptive heterogeneous speed-scaling, multi-job RTA bound | 4 | **Passed** |
| **Total** | `ctest --test-dir build --output-on-failure` (`-Wall -Wextra -Wpedantic -Werror`) | **118** | **118/118 Passed** |

---

## 5. Experimental Evaluation (9 Sweeps, 28 Configs Ã— 30 Paired Seeds Ã— 8 Policies = 6,720 Runs)

Full raw tables are in [summary_report.md](../results/summary_report.md) and [sweep_results.csv](../results/sweep_results.csv). All comparisons use identical pre-sampled workloads and branch outcomes per seed (`1000..1029`, `60` jobs/run).

### Key Empirical Findings

1. **Single-Channel Saturation Drives Deadline Misses (`A_CCR`, `B_Utilization`, `D_Cores`):**
   - At `CCR = 0.1` (`Net Util = 0.253`), `B3`, `B5`, `P1-Core`, and `P1-Backlog` achieve `0.00%` DMR.
   - Once `CCR >= 1.0` with `m = 4` cores and `q = 1` channel, network utilization saturates at `0.988â€“0.999`, driving DMR to `94â€“100%` even at `U_CPU = 0.40`.
   - Figures: [fig1_dmr_vs_ccr.png](../results/fig1_dmr_vs_ccr.png), [fig2_dmr_vs_utilization.png](../results/fig2_dmr_vs_utilization.png), [fig4_core_scaling.png](../results/fig4_core_scaling.png).

2. **Sharp Crossover Between Saturated and Unsaturated Networks (`F_ModerateCCR`, `H_Channels`):**
   - **Saturated single channel (`CCR >= 0.55`, `q = 1`):** Job-level `B2 (G-EDF+EDFNet)` beats sub-deadline heuristics (`B5`, `P1-Core`) because strict job-deadline ordering avoids cross-job interleaving on a saturated bottleneck.
   - **Unsaturated / multi-channel regime (`F_ModerateCCR` at `CCR = 0.40`; `H_Channels` at `q = 4`):** Sub-deadline and branch-adaptive policies **dramatically outperform** `B2` and `B1`:
     - At `CCR = 0.40` (`slack = 1.60`): **`P1-Core` `9.17%`** vs. `B5` `9.94%`, `B2` `11.11%`, `B1` `28.06%`, `B3` `40.28%`.
     - At `q = 4` (`CCR = 1.5, Net Util â‰ˆ 0.89`): **`P1-Backlog (a=0.5)` `4.28%`**, **`P1-Core` `4.33%`** (`3.4 us` mean tardiness), `B5` `5.11%`, vs. `B2` **`12.06%`**, `B1` **`21.61%`**, `B3` **`28.72%`**!
   - Figures: [fig7_moderate_congestion.png](../results/fig7_moderate_congestion.png), [fig9_multi_channel.png](../results/fig9_multi_channel.png).

3. **When Branch-Adaptive Reprioritization (`P1-Core`) Helps, Ties, or Adds Overhead (`C_Asymmetry`, `E_Topology`):**
   - **Symmetric branches (`rho = 1.0`):** Exact tie vs. `B5_StaticCAE` (`+0.00 pp`, `30/30` ties) with extra overhead (`7,851` vs. `6,005 us`).
   - **Simple if-else (`correlated = 0`):** Exact tie vs. `B5_StaticCAE` (`+0.00 pp`, `30/30` ties) â€” no upstream parallel task remains queued with stale priorities after resolution.
   - **Asymmetric correlated c-DAGs:** Consistent gains over `B5_StaticCAE`, peaking at `CCR = 0.70` (`-1.22 pp Â± 0.56 pp`, `15W/15T/0L`), `q = 2` (`-0.89 pp Â± 0.46 pp`, `12W/18T/0L`), and `I_Preemption` (`-1.61 pp Â± 0.88 pp`, `17W/11T/2L`).
   - Figures: [fig3_dmr_vs_asymmetry.png](../results/fig3_dmr_vs_asymmetry.png), [fig5_gantt_comparison.png](../results/fig5_gantt_comparison.png), [fig6_cdag_topology.png](../results/fig6_cdag_topology.png).

4. **Impact of Locality-Aware Affinity (`G_Locality`):**
   - Pinning the critical chain (`A -> X -> H/L -> J`) to a single core under `LocalityAware` dropped DMR from `~97.6â€“100%` to `~66.7â€“69.2%` and reduced mean tardiness **~22Ã—** (e.g., `P1-Core`: `7,651.5 us` â†’ `339.4 us`).
   - Under `LocalityAware`, `P1-Backlog (alpha = 1.0)` **regressed** slightly vs. `P1-Core` (`69.61%` vs. `69.17%`), confirming the predicted producer-boosting hazard.
   - Figure: [fig8_locality_comparison.png](../results/fig8_locality_comparison.png).

5. **Preemption Amplifies Branch Adaptation (`I_Preemption`):**
   - Enabling `ExecMode::Preemptive` lowered `P1-Core` DMR from `42.17%` to `41.56%` and widened its paired advantage over `B5_StaticCAE` from `-1.22 pp` (`15W/10T/5L`) to **`-1.61 pp` (`17W/11T/2L`)**, because newly resolved priority changes can immediately displace stale running work.
   - Figure: [fig10_preemption_comparison.png](../results/fig10_preemption_comparison.png).

6. **Overhead Trade-off:**
   - `P1-Core` incurs roughly `1.3â€“1.4Ã—` the wall-clock runtime of `B5_StaticCAE` and `2.5â€“3.0Ã—` that of `B1/B2`, largely from reverse-topological recomputation and `O(N)` ready-queue scans.

---

## 6. Limitations & Threats to Validity

1. **Empirical â‰  Formal Guarantee:** Even `0.00%` DMR across 30 synthetic seeds does not prove hard real-time schedulability.
2. **Synthetic Topologies:** Fixed 4-node and 7-node templates capture correlated branching and hybrid AND+OR joins cleanly, but do not cover arbitrary industrial DAG sizes or heterogeneous CPU cores.
3. **Zero Context-Switch & Migration Cost:** `ExecMode::Preemptive` charges zero overhead for preemption and cross-core migration; real RTOS overheads would narrow preemption gains.
4. **Literature Adaptations:** `B1`â€“`B5` are non-preemptive (or preemptive in Sweep I) shared-channel adaptations, not exact reproductions of original preemptive/offline SMT papers.
5. **Unverified Exhaustive Novelty:** The 12-paper literature survey supports our research hypothesis, but does not exhaustively prove that no prior work studied a similar online heuristic.

---

## 7. Follow-Up Extensions & New Findings (Sweeps Jâ€“L, `P2-Hybrid`, CI & `O(log N)` Heaps)

All 6 follow-up engineering and research features are implemented and verified (**82/82 CTest tests passing**, `8,550` paired-seed runs across `38` configs Ã— `25` seeds Ã— `9` policies, CI workflow in [ci.yml](../.github/workflows/ci.yml)).

1. **`P2-Hybrid` (Congestion-Adaptive Co-Scheduler, threshold = 4 queued messages):**
   - **Best overall DMR across moderate-congestion and early-execution regimes:**
     - `I_Preemption (NonPreemptive)`: **`40.13%`** vs. `B2` `41.40%`, `P1-Core` `42.93%`, `B5` `43.80%`.
     - `I_Preemption (Preemptive)`: **`39.73%`** (lowest of all 9 policies).
     - `J_CtxSwitch`: lowest DMR at **every** overhead level (`0, 5, 15, 30 us`: `39.73%`, `40.20%`, `40.73%`, `44.67%`).
     - `K_EarlyExec (actual_min_ratio = 0.7)`: **`35.80%`** vs. `B2` `38.00%`, `P1-Core` `39.33%`, `B5` `40.87%`.
   - **Honest limitation (fixed threshold):** In `H_Channels` at `q = 4`, `P2-Hybrid` (`10.80%`) trailed `P1-Core` (`5.13%`) because a fixed threshold of `4` queued messages switches to job-level EDF too early when 4 channels are available. Normalizing the threshold by `num_channels` is a natural next refinement.
2. **Preemption Context-Switch Break-Even (`J_CtxSwitch`, [fig11_ctx_switch.png](../results/fig11_ctx_switch.png)):**
   - Empirical break-even between `Preemptive` and `NonPreemptive` lies between **`5 us` and `15 us`**: at `5 us`, `Preemptive` `P1-Core` (`42.67%`) and `B2` (`41.07%`) still slightly beat `NonPreemptive` (`42.93%`, `41.40%`); at `15 us`, `NonPreemptive` wins across all policies; at `30 us`, preemption degrades `B2` by `+5.07 pp`.
3. **Early Task Completion (`K_EarlyExec`, [fig12_early_exec.png](../results/fig12_early_exec.png)):**
   - When tasks finish below WCET (`actual_min_ratio = 0.5, 0.7`), `P1-Core` widens its paired advantage over `B5_StaticCAE` from `-0.87 pp` (`12W/8T/5L`) to **`-1.53 pp` with zero losses** (`14W/11T/0L` at `0.7`, `12W/13T/0L` at `0.5`).
4. **Random Multi-Way Nested c-DAGs (`L_RandomCDAG`, [fig13_random_cdag.png](../results/fig13_random_cdag.png)):**
   - All 9 policies completed 2-, 3-, and 4-way nested random c-DAGs cleanly with `0.00%` DMR (`Net Util = 0.559` at `q = 2, CCR = 0.55`); tighter slack or `q = 1` is needed to induce deadline pressure in this sweep.
5. **Engineering:** GitHub Actions CI added ([ci.yml](../.github/workflows/ci.yml)), and static schedulers + `P1-Core` + `BranchAdaptiveNetworkScheduler` upgraded to `O(log N)` versioned binary heaps with scheduler-local `local_versions_`.

---

## 8. Milestone 9 Extensions (Channel-Normalized Hysteresis, Analytical Bounds & Wilcoxon Stats)

Verified across **88/88 CTest tests** (`17.08 sec`, strict `-Wall -Wextra -Wpedantic -Werror`) and **10,350** paired-seed runs (`46` configs Ã— `25` seeds Ã— `9` policies; `14` figures in `results/`). Paired two-sided tie-corrected **Wilcoxon signed-rank `p`-values** are reported in [summary_report.md](../results/summary_report.md).

1. **Channel-Normalized `P2-Hybrid` with Hysteresis & `O(log N)` Dual Heaps:**
   - Replaced fixed threshold `4` with `enter_threshold = k * num_channels` and `exit_threshold = max(1, enter / 2)` (default `k = 4`), dual `O(log N)` heaps (`lst_heap_`/`lms_heap_` with `local_versions_` + `edf_heap_`), and preemptive `on_network_state_update` refresh even when all CPU cores are busy.
   - **Fixed the `H_Channels` (`q = 4`) regression:** `P2-Hybrid` dropped from **`10.80%` (M8 fixed threshold) to `5.13%`**, tying `P1-Core` (`25/25` ties, `p = 1.0`) and beating `B2` (`12.80%`) by **`-7.67 pp Â± 2.67 pp` (`21W/3T/1L`, `p = 9.033e-05`)**.
   - At `q = 1`: `P2-Hybrid` (`97.27%`) ties `B2` (`25/25` ties) and beats `P1-Core` (`99.73%`) by **`-2.47 pp Â± 0.50 pp` (`23W/2T/0L`, `p = 2.148e-05`)**.
   - At `q = 2`: `P2-Hybrid` (`91.93%`) beats `B2` (`92.20%`) and `P1-Core` (`95.80%`, **`-3.87 pp`, `25W/0T/0L`, `p = 1.095e-05`**).
   - At `I_Preemption` / `J_CtxSwitch` / `K_EarlyExec`: `P2-Hybrid` achieves `40.67%` (`csw=0`), `40.80%` (`csw=5`), `42.00%` (`csw=15`), and `36.80%` (`actual_min_ratio=0.7`, beating `B2` by `-1.20 pp`, `p = 0.02601`). At `csw = 30 us`, `P1-Core` (`45.20%`) slightly edges `P2-Hybrid` (`46.13%`).
2. **`M_HybridThreshold` Ablation ([fig14_hybrid_threshold.png](../results/fig14_hybrid_threshold.png)):**
   - At `q = 1`: `k = 1, 2, 4` all hold `97.27%` (matching `B2`); `k = 8` drifts slightly to `97.47%`.
   - At `q = 4`: `k = 1` â†’ `11.27%`, `k = 2` â†’ `7.53%`, **`k = 4` â†’ `5.13%`**, `k = 8` â†’ `5.13%` (matching `P1-Core`, beating `B2` by `-7.67 pp`, `p = 9.033e-05`).
   - Thus **`k = 4` per channel** is the empirical knee across both single-channel and 4-channel regimes.
3. **Stressed Multi-Way Nested Random c-DAGs (`L_RandomCDAG`, [fig13_random_cdag.png](../results/fig13_random_cdag.png)):**
   - Tightening to `q = 1, CCR = 0.45, slack = 1.25` induced real deadline pressure: `P1-Core` **`11.20%`** (`P1-Backlog` `11.13%`) beats `B5_StaticCAE` (`12.13%`, **`-0.93 pp Â± 0.66 pp`, `9W/15T/1L`, `p = 0.02437`**), `B2` (`17.33%`), `B3` (`35.80%`), and `B1` (`37.80%`).
   - **Honest regression:** In this stressed unsaturated random c-DAG regime (`Net Util â‰ˆ 0.90`), `P2-Hybrid` (`16.80%`) **regresses** vs. `P1-Core` (`+5.60 pp`, `0W/3T/22L`, `p = 3.926e-05`) because transient queue bursts trip hysteresis into job-level EDF.
   - **Generator note:** Because `generate_random_cdag()` gives all light arms (`b >= 1`) identical execution/message costs and samples `outer_light` from the same RNG stream, `rand_branches = 2, 3, 4` produce identical active workloads (and identical metrics) while testing larger pruned static graphs.
4. **Isolated Single-DAG Analytical Bounds (`include/sim/schedulability.hpp`, `src/schedulability.cpp`):**
   - Exact branch-outcome enumeration (budget `<= 4096` combinations; conservative fallback above) computing integer microsecond `len(G)`, `vol_cpu`, `vol_net`, and Graham-style isolated upper bounds `len + ceil((vol_cpu - cp_cpu)/m) + ceil((vol_net - cp_net)/q)`.
   - Validated in `m9_tests.cpp` against `SimulationEngine::run()` on linear, fork-join, mutually-exclusive diamond, and nested random c-DAGs. Clearly framed as **isolated single-DAG** bounds, not multi-job global schedulability proofs.

---

## 9. Milestone 10 Extensions (`P3-TimeHybrid`, Heterogeneous Cores, Graduated Random c-DAGs, Bound Tightness)

Verified with **94/94 CTest tests** and **12,500** paired-seed runs (50 configs x 25 seeds x 10 policies; 16 figures). Empirical only; not schedulability proofs.

1. **Graduated multi-way arms (`L_RandomCDAG`):** arms 1..n-1 now have distinct costs, so `rand_branches = 2, 3, 4` are no longer identical workloads. `P1-Core` beats `B5` at 2/3/4 branches by -0.93 / -0.47 / -1.33 pp (p = 0.024 / 0.408 / 0.004); the 3-branch gain is not significant. `P2-Hybrid` regresses vs `P1-Core` (+5.60 / +3.27 / +5.20 pp, p < 0.01).
2. **`P3-TimeHybrid` (backlog-time congestion signal, 400 us/channel):** on `L_RandomCDAG` it ties `P1-Core` exactly (25/25 ties) and so avoids `P2-Hybrid`'s regression there (-5.60 / -3.27 / -5.20 pp vs `P2-Hybrid`). The threshold was never tripped in that sweep, so this is "never switches", not proof the signal is better. On `N_Heterogeneous` BigLITTLE at CCR 0.4 it is worse than `P2-Hybrid` (+4.20 pp, 2W/2T/21L, p = 0.0003). No overall winner.
3. **Heterogeneous cores (`N_Heterogeneous`, 400% total capacity):** at CCR 0.4, BigLITTLE (150/150/50/50) hurts static policies (`B5` 43.80% -> 46.67%, `P1-Core` 42.93% -> 45.20%) while `B2` / `P2-Hybrid` stay near 41%. At CCR 1.5 (network-bound) profiles barely matter. Limitation: NonPreemptive only; unpinned tasks go to the fastest idle core, and urgency analysis still uses nominal WCET.
4. **Analytical bound tightness (`bound_tightness.csv`, 15 seeds, heavy branch):** mean lower bound 474 us; observed 476 us; upper bound 618 / 583 / 565 / 529 us for (m,q) = (1,1) / (2,1) / (4,1) / (4,2). No violations (the exporter throws on any). The upper bound is 11-30% above observed in this setup.

---

## 10. Milestone 11 Extensions (`P4-Hetero`, Tail Tardiness `P95/P99`, & Sporadic Release Jitter)

Verified with **98/98 CTest tests** (13.79 sec, -Wall -Wextra -Wpedantic -Werror) and **14,850** paired-seed runs (54 configs × 25 seeds × 11 policies; 17 figures).

1. **Sporadic Release Jitter (`O_ReleaseJitter`, [fig17_release_jitter.png](../results/fig17_release_jitter.png)):**
   - Introducing release jitter ( .0 -> 0.35 -> 0.70 -> 0.95) raises DMR across all policies (e.g., P1-Core: 28.27% -> 42.93% -> 43.07% -> 42.53%) and raises P95 tardiness from 120.8 us to 179.8–182.1 us (B3 reaches 2,730.4 us P95 tardiness).
   - P1-Core consistently beats B5_StaticCAE at every jitter level: -1.93 pp (p = 0.00035) at  .0, -0.87 pp (p = 0.035) at  .35, -0.93 pp (p = 0.013) at  .70, and -1.47 pp (p = 0.00078) at  .95.
2. **`P4-Hetero` Slack-Preserving Heterogeneous Dispatch (N_Heterogeneous, honest negative result under high load):**
   - While P4-Hetero eliminates misses in isolated/light contention (m11_tests), under high multi-job load (U = 0.85, CCR = 0.40, BigLITTLE {150,150,50,50}) it **regresses** vs. greedy fastest-core P1-Core (48.40% vs. 45.20%, +3.20 pp, 5W/5T/15L, p = 0.00535).
   - **Root cause:** Using zero-contention LCT^dyn to steer tasks onto 50% LITTLE cores leaves 150% BIG cores momentarily idle and doubles task duration (2x C_v), sacrificing aggregate throughput when the queue is saturated.

---

## 11. Milestone 12 Extensions (Energy Model, Work-Conserving `P4-Hetero`, & Bandwidth Scaling)

Verified with **101/101 CTest tests** (16.26 sec, -Wall -Wextra -Wpedantic -Werror) and **15,950** paired-seed runs (58 configs × 25 seeds × 11 policies; 19 figures).

1. **Work-Conserving `P4-Hetero` Fix (N_Heterogeneous):**
   - Adding has_ready_tasks() to HeteroAwareCPUScheduler::select_core() eliminated M11's +3.20 pp (p = 0.00535) regression on BigLITTLE (CCR = 0.40): P4-Hetero improved from 48.40% to 45.27%, statistically tying P1-Core (45.20%, +0.07 pp ± 0.89 pp, p = 0.889).
2. **Cubic CMOS Energy Model ([fig18_energy_pareto.png](../results/fig18_energy_pareto.png)):**
   - Under P(s) = (s/100)^3 + 0.05 idle and P_net = 0.5 per channel-us, BigLITTLE {150,150,50,50} consumes ~1.68x more total energy than Homogeneous (~30.2k vs. ~17.9k units at CCR = 0.40) because most tasks run on 150% cores.
3. **Network Bandwidth Scaling (P_Bandwidth, [fig19_bandwidth_scaling.png](../results/fig19_bandwidth_scaling.png)):**
   - Scaling B from  .5 to 4.0 Mbps on a fixed workload drops DMR from 99–100% ( .5 Mbps) to 2.13% (P1-Core, P3-TimeHybrid), 2.33% (B5), 2.60% (B2), 11.53% (B1), and 37.80% (B3) at 4.0 Mbps, reproducing the exact saturated-to-unsaturated policy crossover.

---

## 12. Milestone 13 Extensions (`P5-Energy`, `Q_ScaleUp` 30..240 Jobs, & Python Unit Tests)

Verified with **103/103 CTest tests** (19.89 sec, -Wall -Wextra -Wpedantic -Werror), **5/5** Python unittest tests (	ests/test_analysis.py), and **18,600** paired-seed runs (62 configs × 25 seeds × 12 policies; 20 figures).

1. **`P5-Energy` Slack-Reclaiming Energy-Aware Co-Scheduler (N_Heterogeneous, [fig18_energy_pareto.png](../results/fig18_energy_pareto.png)):**
   - Always places tasks on the slowest idle core meeting LCT^dyn(v), trading slack for cubic energy savings:
     - At CCR = 0.40, BigLITTLE: reduces total energy by **8.5%** (27,622 vs. 30,186 units for P1-Core), at +3.20 pp DMR (48.40% vs. 45.20%, p = 0.00535).
     - At CCR = 1.50, BigLITTLE: reduces total energy by **16.2%** (39,470 vs. 47,115 units) with negligible DMR difference (99.93% vs. 99.73%, +0.20 pp, p = 0.180).
2. **Multi-DAG Scale-Up (Q_ScaleUp, [fig20_scaleup.png](../results/fig20_scaleup.png)):**
   - Scaling from 30 to 240 jobs strengthens P1-Core's paired advantage over B5_StaticCAE: -1.07 pp (30 jobs, p = 0.156) → -0.87 pp (60 jobs, p = 0.035) → **-1.43 pp (120 jobs, 17W/6T/2L, p = 0.00033)** → **-1.55 pp (240 jobs, 20W/4T/1L, p = 0.00011)**.
   - P1-Core wall-clock runtime scales smoothly from 3.59 ms (30 jobs) to 34.70 ms (240 jobs).

---

## 13. Milestone 14 Extensions (Overload Admission Control & Effective Goodput)

Verified with **106/106 CTest tests** (39.48 sec, -Wall -Wextra -Wpedantic -Werror), **5/5** Python unittest tests, and **20,400** paired-seed runs (68 configs × 25 seeds × 12 policies; 21 figures).

1. **`AdmissionController` (include/sim/admission.hpp, src/admission.cpp, [fig21_overload_admission.png](../results/fig21_overload_admission.png)):**
   - Filters offered jobs using compute_cdag_bounds() isolated feasibility and a sliding-window CPU/network utilization cap (max_cpu_util = 0.85, max_net_util = 0.85, window_us = 400).
   - **Prevents overload collapse (R_OverloadAdmission):**
     - At U = 1.15: reduces admitted DMR from 85.33%–88.93% to ** .00%** and **more than doubles** effective goodput (33.1% vs. 11.1%–14.7%).
     - At U = 1.45: reduces admitted DMR from 88.80%–93.00% to ** .00%** and raises effective goodput **2.4x–3.9x** (27.1% vs. 7.0%–11.2%).
     - At U = 0.85: trades goodput (41.6% vs. 57.1%–59.0%) for  .00% admitted DMR.

---

## 14. Milestone 15 Extensions (Perfetto/`chrome://tracing` JSON Export & `S_AlphaAblation`)

Verified with **108/108 CTest tests**, **5/5** Python unittest tests, and **24,000** paired-seed runs (80 configs × 25 seeds × 12 policies; 22 figures).

1. **Perfetto / `chrome://tracing` JSON Exporter (include/sim/trace_export.hpp, src/trace_export.cpp):**
   - Exports cpu_history, 
etwork_history, and ranch_resolutions to esults/schedule_trace.json for interactive microsecond-level inspection.
2. **`S_AlphaAblation` (lpha = 0.0 .. 4.0, [fig22_alpha_ablation.png](../results/fig22_alpha_ablation.png)):**
   - Under AlwaysNetwork (CCR = 0.40), lpha = 0.0 (42.93%) edges lpha in [0.25, 4.0] (43.00%).
   - Under LocalityAware (CCR = 1.50), increasing lpha monotonically **degrades** DMR from 69.40% (lpha = 0.0) to 72.27% (lpha = 4.0, +2.87 pp), empirically confirming the Phase 3.1 producer-boosting hazard and validating lpha = 0.0 (P1-Core) as the core algorithm.

---

## 15. Milestone 16 Extensions (Mixed-Criticality Weights & `P6-Weighted`)

Verified with **111/111 CTest tests** (24.10 sec, -Wall -Wextra -Wpedantic -Werror), **5/5** Python unittest tests, and **26,650** paired-seed runs (82 configs × 25 seeds × 13 policies; 23 figures).

1. **`P6-Weighted` (T_MixedCriticality, 30% w=4, 70% w=1, [fig23_mixed_criticality.png](../results/fig23_mixed_criticality.png)):**
   - **Substantially reduces Weighted Tardiness:** 52.1 us vs. 62.4 us (P1-Core) and 63.4 us (B2) at CCR = 0.40 (**-16.5%**); and 4,477.9 us vs. 7,263.2 us (P1-Core, **-38.4%**) and 6,723.7 us (B2, **-33.4%**) at CCR = 1.50.
   - **Honest trade-off:** P2-Hybrid (38.63% at CCR = 0.40, 94.46% at CCR = 1.50) and B2 retain lower Weighted DMR than P6-Weighted (41.79%, 99.30%) because strict weight-biased slack division can invert job-deadline ordering under heavy contention.

---

## 16. Milestone 17 Extensions (`DeadlinePolicy::AbortOnMiss` & `U_AbortPolicy`)

Verified with **114/114 CTest tests** (16.34 sec, -Wall -Wextra -Wpedantic -Werror), **5/5** Python unittest tests, and **28,600** paired-seed runs (88 configs × 25 seeds × 13 policies; 24 figures).

1. **`DeadlinePolicy::AbortOnMiss` (U_AbortPolicy, [fig24_abort_policy.png](../results/fig24_abort_policy.png)):**
   - Adds rank-5 EventType::DeadlineCheck at d_k (after rank-2 TaskComplete, so F_k == d_k still completes on-time).
   - **Substantially boosts Effective Goodput under moderate/high load:**
     - At U = 0.85: P2-Hybrid improves from 59.0% to **76.5% (+17.5 pp)**, B2 from 58.6% to 75.3%, and P1-Core from 57.1% to 71.3%.
     - At U = 1.15: P2-Hybrid improves from 14.7% to **25.2% (1.71x)**.
     - Under severe overload (U = 1.45), pre-dispatch AdmissionController (27.1% goodput) still outperforms reactive AbortOnMiss (12.9%) because it prevents hopeless jobs from consuming any initial CPU/network capacity.

---

## 17. Milestone 18 Synthesis (`V_CombinedOverload` & Overhead Frontier)

- **`V_CombinedOverload` ([fig25_combined_overload.png](../results/fig25_combined_overload.png)):** Compares `Baseline`, `AbortOnMiss Only`, `Admission Only`, and `Admission + AbortOnMiss` across `U = 0.85, 1.15, 1.45` (`29,575` total runs across `91` configs).
- **Overhead vs. DMR Frontier ([fig26_overhead_frontier.png](../results/fig26_overhead_frontier.png)):** Visualizes wall-clock overhead vs. DMR across all 13 policies at `CCR = 0.40`.

---

## 18. Milestone 19 Extensions (`dag_io`, Preemptive Heterogeneous Cores & Multi-Job RTA)

Verified with **118/118 CTest tests** (19.19 sec, -Wall -Wextra -Wpedantic -Werror) and **5/5** Python unittest tests.

- **Benchmark File I/O (`include/sim/dag_io.hpp`, `src/dag_io.cpp`):** Portable `TASK` / `EDGE` text format for importing external DAGs.
- **Preemptive Heterogeneous Cores (`src/simulation_engine.cpp`):** Tracks nominal work completed on core `c` as `floor(elapsed * speed_pct / 100)` upon preemption and scales remaining work on resume.
- **Multi-Job RTA (`compute_multi_job_rta`):** Extends `compute_cdag_bounds` with interfering CPU/network volume bounds across concurrent DAGs.
