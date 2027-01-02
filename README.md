# realtime-cdag-cosched-sim

[![C++17 Build & CTest](https://github.com/JosephJonathanFernandes/realtime-cdag-cosched-sim/actions/workflows/ci.yml/badge.svg)](https://github.com/JosephJonathanFernandes/realtime-cdag-cosched-sim/actions/workflows/ci.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)
![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)

A deterministic **C++17 discrete-event simulator** and **Python statistical analysis pipeline** for investigating real-time co-scheduling of computational tasks and network messages in **conditional Directed Acyclic Graphs (c-DAGs)** under shared-channel contention.

> **Research Scope:** Independent undergraduate systems-research project. All reported metrics are empirical discrete-event simulation measurements across paired-seed synthetic workloads (`29,575` runs, `91` configurations × `25` seeds × `12` policies) — **not** formal worst-case schedulability proofs.

---

## Key Capabilities

- **Integer-Microsecond Two-Phase Engine (`TimeUs = int64_t`):** Deterministic event draining (`JobRelease` → `TaskComplete` → `MsgChannelFree` → `MsgDelivered`) with overflow-safe arithmetic and continue-on-miss tardiness accounting (`p95`, `p99`, `max_observed`).
- **Pipelined Shared Network Channels (`q >= 1`):** Overflow-safe ceiling serialization `T_ser = ceil(M * 1e6 / B)` + independent propagation latency `L`, `CommMode::LocalityAware` (`pinned_core`), and zero-size pure precedence edges.
- **Conditional DAGs (c-DAGs):** Conjunctive guard predicates, causal/OR-group static validation, pre-sampled paired-seed branch outcomes, deferred correlated edges, and runtime pruning.
- **Execution & Hardware Extensions:** Opt-in `ExecMode::Preemptive` with `context_switch_us`, `actual_exec_time_us <= WCET`, heterogeneous `big.LITTLE` core speeds, and cubic CMOS energy accounting (`cpu_energy_units`, `net_energy_units`).
- **Analytical Isolated-DAG Bounds:** Exact branch-outcome enumeration (`<= 4096` combinations) computing Graham-style isolated single-DAG lower and upper latency bounds (`schedulability.hpp`).

---

## Implemented Scheduling Policies

| Policy | CPU Priority | Network Priority | Key Feature |
| :--- | :--- | :--- | :--- |
| `B1_GEDF_FIFO` | Global EDF (`d_k`) | FIFO | Decoupled job-deadline baseline |
| `B2_GEDF_EDFNet` | Global EDF (`d_k`) | EDF (`d_k`) | Strong saturated-network baseline |
| `B3_CPF_CPNet` | Critical Path (`W_rem`) | Critical Path (`W_rem`) | Static critical-path baseline |
| `B4_HLF_FIFO` | Highest Level (`hop_level`) | FIFO | Topological-level baseline |
| `B5_StaticCAE` | Static `LST^static(v)` | Static `LMS^static(e)` | Static comm-aware co-scheduling |
| `P1_Core` (`a=0`) | Dynamic `LST^dyn(v)` | Dynamic `LMS^dyn(e)` | Branch-adaptive `O(log N)` heap |
| `P1_Backlog` (`a>0`) | `LST^dyn(v) - a * Q_net` | Dynamic `LMS^dyn(e)` | Network-backlog-aware extension |
| `P2_Hybrid` | `LST^dyn` / `d_k` | `LMS^dyn` / `d_k` | Channel-normalized queue hysteresis |
| `P3_TimeHybrid` | `LST^dyn` / `d_k` | `LMS^dyn` / `d_k` | Backlog-time (`us/ch`) hysteresis |
| `P4_Hetero` | `LST^dyn` + `select_core` | Dynamic `LMS^dyn(e)` | Work-conserving `big.LITTLE` dispatch |
| `P5_Energy` | `LST^dyn` + `select_core` | Dynamic `LMS^dyn(e)` | Slack-reclaiming energy minimization |

---

## Key Empirical Highlights (`29,575` Paired-Seed Runs)

- **Branch Adaptation (`P1-Core` vs. `B5-StaticCAE`):** Consistently reduces DMR on asymmetric correlated c-DAGs under moderate/unsaturated contention, scaling from `-0.87 pp` (`60` jobs, `p = 0.035`) to **`-1.55 pp` (`240` jobs, `20W/4T/1L`, `p = 0.00011`)** (`Q_ScaleUp`).
- **Channel-Normalized `P2-Hybrid`:** Eliminates the `q = 4` multi-channel regression (`5.13%` DMR, tying `P1-Core` and beating `B2` by **`-7.67 pp`**, `p = 9.03e-05`) while matching `B2` under single-channel saturation (`q = 1`).
- **Energy–Deadline Pareto (`P5-Energy`):** Cuts `big.LITTLE` total energy by **8.5%** (`CCR = 0.40`, `+3.20 pp` DMR) and **16.2%** (`CCR = 1.50`, `+0.20 pp` DMR) vs. `P1-Core`.

---

## Quick Start

### Windows 11 (MSYS2 UCRT64 + Ninja)

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=C:/msys64/ucrt64/bin/gcc.exe -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe
cmake --build build
ctest --test-dir build --output-on-failure
```

### Linux / macOS

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

### Experiments, Plots & Python Unit Tests

```powershell
.\build\exp_runner.exe --seeds 25 --jobs 60 --out results\sweep_results.csv --gantt results\gantt_trace.csv
python analysis\analyze_results.py
python -m unittest discover -s tests -p "test_*.py" -v
```

---

## Repository Structure

```text
├── include/sim/          # Public C++17 headers (DAG, Engine, Schedulers, Bounds)
├── src/                  # Core simulator library + exp_runner CLI
├── tests/                # 120 GoogleTests (m1..m13_tests.cpp) + 5 Python unit tests
├── analysis/             # Matplotlib/NetworkX plotting & Wilcoxon analysis
├── results/              # 26 generated figures, CSVs, and summary_report.md
├── docs/                 # Technical Report & Specification Notes (M1–M13)
├── .github/workflows/    # GitHub Actions CI (C++17 strict + CTest + Python)
├── CITATION.cff          # Citation metadata
└── LICENSE               # MIT License
```

## Documentation

- [Technical Report (M1–M13 Synthesis)](docs/TECHNICAL_REPORT.md)
- [Specification Notes (M1–M13 Decisions)](docs/SPEC_NOTES.md)
- [Empirical Experiment Summary (Sweeps A–Q, Wilcoxon p-values)](results/summary_report.md)







