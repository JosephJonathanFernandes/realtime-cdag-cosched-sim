# AGENTS.md â€” `realtime-cdag-cosched-sim`

C++17 discrete-event simulator for real-time task and message co-scheduling in conditional DAGs under shared-channel contention.

## Build, Check & Test (Windows 11 + MSYS2 UCRT64 + Ninja)

Prepend `C:\msys64\ucrt64\bin` to `PATH` so CMake uses GCC 16.2.0 and test binaries locate runtime DLLs (`libstdc++-6.dll`).

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"
# Configure (first time or after clean)
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=C:/msys64/ucrt64/bin/gcc.exe -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe
# Build
cmake --build build
# Full CTest suite (m1_tests..m20_tests, 120 tests total)
ctest --test-dir build --output-on-failure
# Standalone strict compiler check (no CMake/GoogleTest needed)
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude -fsyntax-only src/dag.cpp src/branch_manager.cpp src/cpu_manager.cpp src/network_manager.cpp src/urgency.cpp src/schedulability.cpp src/workload_generator.cpp src/fifo_scheduler.cpp src/fifo_network_scheduler.cpp src/edf_scheduler.cpp src/co_schedulers.cpp src/simulation_engine.cpp
```

## Toolchain Gotchas

- Do **not** use `C:\MinGW\bin\g++.exe` (GCC 6.3.0, pre-C++17) or `Visual Studio 16 2019` (incomplete install on this host).
- `CMakeLists.txt` fetches GoogleTest `v1.15.2` via `FetchContent`; offline clean configures fail unless `build/_deps` is already populated.
- No separate linter, formatter, or Python test suite exists yet â€” do not invent commands for them.

## Repository Map

| Path | Responsibility |
| :--- | :--- |
| `include/sim/types.hpp` | `TimeUs` (`int64_t`), `Bits`, `BitsPerSec`, IDs, `TaskState`, `Task`, `Edge` |
| `include/sim/dag.hpp`, `src/dag.cpp` | `DAG` model, task-first `add_edge()`, Kahn acyclicity, deadline & guard/OR-group validation |
| `include/sim/branch_manager.hpp`, `src/branch_manager.cpp` | `ConditionalBranchManager`, guard evaluation, `sample_branch_outcomes()` |
| `include/sim/cpu_manager.hpp`, `src/cpu_manager.cpp` | Non-preemptive multi-core allocation, ownership checks, overlap verification |
| `include/sim/network_manager.hpp`, `src/network_manager.cpp` | Overflow-safe `compute_serialization_time_us()`, pipelined channel manager |
| `include/sim/urgency.hpp`, `src/urgency.cpp` | Backward-propagated `W_rem`, `W_after`, `LCT`, `LST`, `LMD`, `LMS`, `hop_level` |
| `include/sim/schedulability.hpp`, `src/schedulability.cpp` | Isolated single-DAG analytical bounds (exact branch enumeration `<= 4096`) |
| `include/sim/admission.hpp`, `src/admission.cpp` | Overload admission controller (isolated bound + sliding-window utilization) |
| `include/sim/trace_export.hpp`, `src/trace_export.cpp` | Perfetto / `chrome://tracing` JSON exporter |
| `include/sim/dag_io.hpp`, `src/dag_io.cpp` | Portable `TASK`/`EDGE` benchmark file loader & saver |
| `include/sim/workload_generator.hpp`, `src/workload_generator.cpp` | Seeded c-DAG generator (CCR, load, asymmetry, topology) |
| `src/experiment_runner.cpp` | Paired-seed sweep CLI (`exp_runner.exe`) & Gantt trace exporter |
| `analysis/analyze_results.py` | Matplotlib/NetworkX plots & empirical `summary_report.md` |
| `include/sim/event.hpp` | Deterministic min-heap `EventQueue` (ranks `1..4`) |
| `include/sim/cpu_scheduler.hpp`, `src/fifo_scheduler.cpp` | `ICPUScheduler` interface & `FIFOScheduler` |
| `include/sim/edf_scheduler.hpp`, `src/edf_scheduler.cpp` | `GlobalEDFScheduler` baseline (5-key tie-breaking) |
| `include/sim/network_scheduler.hpp`, `src/fifo_network_scheduler.cpp` | `INetworkScheduler` interface & `FIFONetworkScheduler` |
| `include/sim/co_schedulers.hpp`, `src/co_schedulers.cpp` | `O(log N)` baselines (B2â€“B5), `P1-Core`, `P1-Backlog`, and channel-normalized hysteresis dual-heap `P2-Hybrid` |
| `include/sim/simulation_engine.hpp`, `src/simulation_engine.cpp` | Two-Phase timestamp drain engine, job/message/network metrics |
| `tests/m1_tests.cpp`..`m9_tests.cpp` | GoogleTest suites for M1â€“M9 (88 tests total) |
| `docs/SPEC_NOTES.md` | Authoritative design decisions for M1â€“M9 |

## Non-Negotiable Invariants

- **Integer clock only:** `TimeUs = std::int64_t` microseconds; never use floating point for event timestamps or durations.
- **Task-first DAG construction:** `DAG::add_edge()` requires both endpoints to exist via `add_task()`.
- **Positive parameters:** `exec_time_us > 0`, `relative_deadline_us > 0`, `network_bandwidth_bps > 0`; `message_size_bits >= 0`, `prop_latency_us >= 0`, `release_time_us >= 0`.
- **Two-Phase timestamp drain:** Drain all events at `now_us` in rank order (`JobRelease=1`, `TaskComplete=2`, `MsgChannelFree=3`, `MsgDelivered=4`), including newly emitted `now_us` events, before dispatching resources.
- **Policy-agnostic engine:** Never embed scheduler-specific priority logic inside `SimulationEngine`; extend via `ICPUScheduler` or `INetworkScheduler`.
- **Continue-on-miss:** Never abort jobs when `t > d_k`; `F_k <= d_k` is on-time, `F_k > d_k` is a miss.
- `ExecMode::Preemptive` is opt-in (default `NonPreemptive`); preempted `TaskComplete` events are lazily cancelled via `Event::generation`.
- **Never claim unexecuted tests passed:** Report exact command output verbatim.

## Where Detailed Workflows Live

- Build & verification procedure: `.agents/skills/build-and-verify/SKILL.md`
- Adding CPU/network schedulers: `.agents/skills/add-scheduler-policy/SKILL.md`
- Packaging review ZIPs: `.agents/skills/package-milestone-review/SKILL.md`
- Scoped rules: `.agents/rules/` | Custom reviewer agents: `.agents/agents/reviewer/agent.md`, `.opencode/agents/reviewer.md`










