# realtime-cdag-cosched-sim

[![C++17 Build & CTest](https://github.com/JosephJonathanFernandes/realtime-cdag-cosched-sim/actions/workflows/ci.yml/badge.svg)](https://github.com/JosephJonathanFernandes/realtime-cdag-cosched-sim/actions/workflows/ci.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)
![Tests](https://img.shields.io/badge/Tests-120%20GoogleTests%20%2B%205%20Python-brightgreen.svg)
![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)

A deterministic **C++17 discrete-event simulator** and **Python statistical analysis pipeline** for real-time task–message co-scheduling in **conditional Directed Acyclic Graphs (c-DAGs)** under shared-channel contention.

> **TL;DR:** Models CPU cores (`m`), pipelined network channels (`q`), runtime conditional branching/pruning, heterogeneous `big.LITTLE` speeds, cubic CMOS energy, overload admission control, and deadline-abort policies — evaluated across **29,575** paired-seed runs (`91` configs × `25` seeds × `13` policies) with **120** C++ GoogleTests (`-Wall -Wextra -Wpedantic -Werror`) and **5** Python unit tests.

---

## Visual Highlights

| Conditional DAG Model | CPU & Network Co-Schedule | Overload Mitigation |
| :---: | :---: | :---: |
| ![c-DAG Topology](results/fig6_cdag_topology.png) | ![Gantt Comparison](results/fig5_gantt_comparison.png) | ![Overload Mitigation](results/fig25_combined_overload.png) |

---

## Key Engineering & Research Highlights

- **Deterministic Integer-Microsecond Engine (`TimeUs = int64_t`):** Two-phase event draining (`JobRelease` → `TaskComplete` → `MsgChannelFree` → `MsgDelivered` → `DeadlineCheck`) with overflow-safe arithmetic and zero floating-point timestamps.
- **Branch-Adaptive Co-Scheduling (`P1-Core` vs. `B5-StaticCAE`):** Dynamically recomputes active-subgraph urgencies on branch resolution using `O(log N)` versioned heaps — reducing DMR by **`-1.55 pp` (`20W/4T/1L`, `p = 0.00011`)** at `240` jobs (`Q_ScaleUp`).
- **Channel-Normalized `P2-Hybrid`:** Switches between dynamic `LST^dyn`/`LMS^dyn` and job-level `d_k` with hysteresis (`4 * q`), beating `B2` by **`-7.67 pp` (`p = 9.03e-05`)** at `q = 4` channels while matching `B2` under single-channel saturation.
- **Overload Protection (`AdmissionController` & `AbortOnMiss`):** Pre-dispatch admission shedding achieves **`0.00%` admitted DMR** and **`2.4x–3.9x` higher effective goodput** at `U = 1.45`; `AbortOnMiss` boosts `P2-Hybrid` goodput by **`+17.5 pp`** at `U = 0.85`.
- **Hardware & System Realism:** Supports `ExecMode::Preemptive` with `context_switch_us`, `CommMode::LocalityAware`, heterogeneous `big.LITTLE` cores (both `NonPreemptive` and `Preemptive`), cubic CMOS energy accounting, multi-hop `Edge::hop_count` switch delays, isolated & multi-job RTA bounds, portable `dag_io` benchmark loading, and **Perfetto / `chrome://tracing` JSON** export (`results/schedule_trace.json`).

---

## Implemented Scheduling Policies (`13`)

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
| `P6_Weighted` | `(LST^dyn - t) / w` | `(LMS^dyn - t) / w` | Mixed-criticality weight scaling |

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
├── include/sim/          # Public C++17 headers (DAG, Engine, Schedulers, Bounds, Admission, I/O)
├── src/                  # Core simulator library + exp_runner CLI
├── tests/                # 120 GoogleTests (m1..m20_tests.cpp) + 5 Python unit tests
├── analysis/             # Matplotlib/NetworkX plotting & paired Wilcoxon analysis
├── results/              # 26 generated figures, CSVs, Perfetto JSON trace, summary_report.md
├── docs/                 # Technical Report & Specification Notes (M1–M20)
├── .github/workflows/    # GitHub Actions CI (C++17 strict + CTest + Python)
├── CITATION.cff          # Citation metadata
└── LICENSE               # MIT License
```

## Documentation

- [Technical Report (M1–M20 Synthesis)](docs/TECHNICAL_REPORT.md)
- [Specification Notes (M1–M20 Decisions)](docs/SPEC_NOTES.md)
- [Empirical Experiment Summary (Sweeps A–V, Wilcoxon p-values)](results/summary_report.md)
