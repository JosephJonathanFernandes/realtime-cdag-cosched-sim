# realtime-cdag-cosched-sim

Discrete-event C++17 simulator for investigating real-time co-scheduling and branch-adaptive reprioritization of computational tasks and network messages in conditional Directed Acyclic Graphs (c-DAGs) under shared-channel contention.

> **Research Status:** Independent undergraduate research project inspired by the problem of co-scheduling tasks and messages in conditional DAGs under real-time constraints. Not a formal schedulability proof engine — results are empirical simulation measurements across paired-seed workloads.

## Roadmap

- [x] **Phase 1–3.1:** Problem formulation, verified literature review (12 peer-reviewed papers), mathematical specification, and correctness test gates.
- [x] **Milestone 1 (Phase 4):** Basic DAG model, static validation (Kahn acyclicity), task-first edge construction, timestamp overflow guards, non-preemptive multi-core `CPUResourceManager` with ownership checks, deterministic Two-Phase `EventQueue`/`SimulationEngine`, `ICPUScheduler` + `FIFOScheduler`, and 27 GoogleTest correctness tests.
- [x] **Milestone 2:** Deadlines (`D_k`, `d_k = R_k + D_k` with overflow checks), tardiness & DMR metrics, continue-on-miss execution, `GlobalEDFScheduler` baseline, and 10 GoogleTest correctness tests.
- [x] **Milestone 3:** Pipelined shared network channel (`T_ser = ceil(M * 1e6 / B)` + propagation latency `L`), bandwidth validation (`B > 0`), `NetworkResourceManager`, `INetworkScheduler` + `FIFONetworkScheduler`, network metrics, and 13 GoogleTest correctness tests.
- [x] **Milestone 4:** Conditional DAGs, conjunctive guard predicates, causal/OR-group validation, `ConditionalBranchManager`, pre-sampled paired-seed outcomes, AND/OR joins, deferred correlated edges, branch pruning, and GoogleTest correctness tests.
- [ ] **Milestone 5:** Backward-propagated urgencies (`W_rem`, `LCT`, `LST`, `LMD`, `LMS`), worked-example tests, `P1-Core` (`alpha = 0`), and `P1-Backlog` (`alpha > 0`).
- [ ] **Milestone 6:** Multi-regime paired-seed experiments, Python/Matplotlib analysis, and technical write-up.

## Build & Test (Windows 11 + MSYS2 UCRT64)

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=C:/msys64/ucrt64/bin/gcc.exe -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe
cmake --build build
ctest --test-dir build --output-on-failure
```

## Documentation

- [Specification Notes (Phase 3.1 Clarifications)](docs/SPEC_NOTES.md)
