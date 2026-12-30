# realtime-cdag-cosched-sim

[![C++17 Build & CTest](https://github.com/JosephJonathanFernandes/realtime-cdag-cosched-sim/actions/workflows/ci.yml/badge.svg)](https://github.com/JosephJonathanFernandes/realtime-cdag-cosched-sim/actions/workflows/ci.yml)

Discrete-event C++17 simulator for investigating real-time co-scheduling and branch-adaptive reprioritization of computational tasks and network messages in conditional Directed Acyclic Graphs (c-DAGs) under shared-channel contention.

> **Research Status:** Independent undergraduate research project inspired by the problem of co-scheduling tasks and messages in conditional DAGs under real-time constraints. Not a formal schedulability proof engine â€” results are empirical simulation measurements across paired-seed workloads.

## Roadmap

- [x] **Phase 1â€“3.1:** Problem formulation, verified literature review (12 peer-reviewed papers), mathematical specification, and correctness test gates.
- [x] **Milestone 1 (Phase 4):** Basic DAG model, static validation (Kahn acyclicity), task-first edge construction, timestamp overflow guards, non-preemptive multi-core `CPUResourceManager` with ownership checks, deterministic Two-Phase `EventQueue`/`SimulationEngine`, `ICPUScheduler` + `FIFOScheduler`, and 27 GoogleTest correctness tests.
- [x] **Milestone 2:** Deadlines (`D_k`, `d_k = R_k + D_k` with overflow checks), tardiness & DMR metrics, continue-on-miss execution, `GlobalEDFScheduler` baseline, and 10 GoogleTest correctness tests.
- [x] **Milestone 3:** Pipelined shared network channel (`T_ser = ceil(M * 1e6 / B)` + propagation latency `L`), bandwidth validation (`B > 0`), `NetworkResourceManager`, `INetworkScheduler` + `FIFONetworkScheduler`, network metrics, and 13 GoogleTest correctness tests.
- [x] **Milestone 4:** Conditional DAGs, conjunctive guard predicates, causal/OR-group validation, `ConditionalBranchManager`, pre-sampled paired-seed outcomes, AND/OR joins, deferred correlated edges, branch pruning, and 9 GoogleTest correctness tests.
- [x] **Milestone 5:** Backward-propagated urgencies (`W_rem`, `W_after`, `LCT`, `LST`, `LMD`, `LMS`), worked-example verification tests, baseline schedulers (B2â€“B5), `P1-Core` (`alpha = 0`), and `P1-Backlog` (`alpha > 0`).
- [x] **Milestone 6:** Seeded conditional DAG workload generator, paired-seed experiment CLI runner (`exp_runner`), Python/Matplotlib/NetworkX analysis pipeline (`analysis/analyze_results.py`), 10 figures, and empirical summary report.
- [x] **Extensions & Phase 10:** `CommMode::LocalityAware` (`pinned_core`), `ExecMode::Preemptive` with `context_switch_us`, `actual_exec_time_us <= WCET`, `P2-Hybrid` congestion-adaptive co-scheduler, `O(log N)` versioned heaps, multi-way nested random c-DAG generator, GitHub Actions CI, and [Technical Report](docs/TECHNICAL_REPORT.md).
- [x] **Milestone 9:** Channel-normalized `P2-Hybrid` with hysteresis & `O(log N)` dual heaps, preemptive network-view refresh, isolated single-DAG analytical response-time bounds (`schedulability.hpp/.cpp`), `M_HybridThreshold` ablation, stressed `L_RandomCDAG`, paired Wilcoxon signed-rank `p`-values, **14 figures**, **10,350** simulation runs, and **88 GoogleTests**.
- [x] **Milestone 10:** `P3-TimeHybrid` backlog-time hysteresis, heterogeneous core speeds, graduated multi-way random c-DAGs, bound-tightness export, **16 figures**, **12,500** runs, **94 GoogleTests**.
- [x] **Milestone 11:** `select_core` heterogeneous dispatch hook (`P4-Hetero`), `p95`/`p99` tardiness percentiles, configurable `release_jitter_max` (`O_ReleaseJitter`), **17 figures**, **14,850** runs, **98 GoogleTests**.
- [x] **Milestone 12:** Cubic CMOS energy model, work-conserving `P4-Hetero`, `P_Bandwidth` scaling sweep, **19 figures**, **15,950** runs, **101 GoogleTests**.
- [x] **Milestone 13:** `P5-Energy` slack-reclaiming co-scheduler, `Q_ScaleUp` (30..240 jobs), Python `unittest` suite + CI, **20 figures**, **18,600** runs, **103 GoogleTests** + **5 Python tests**.

## Build & Test (Windows 11 + MSYS2 UCRT64)

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=C:/msys64/ucrt64/bin/gcc.exe -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe
cmake --build build
ctest --test-dir build --output-on-failure
```

## Run Experiments & Generate Plots

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"
.\build\exp_runner.exe --seeds 30 --jobs 60 --out results\sweep_results.csv --gantt results\gantt_trace.csv
python analysis\analyze_results.py
```

## Documentation

- [Technical Report (Phase 10 + M9 Synthesis)](docs/TECHNICAL_REPORT.md)
- [Specification Notes (M1â€“M9 Decisions)](docs/SPEC_NOTES.md)
- [Empirical Experiment Summary (Sweeps Aâ€“M, Wilcoxon p-values)](results/summary_report.md)




