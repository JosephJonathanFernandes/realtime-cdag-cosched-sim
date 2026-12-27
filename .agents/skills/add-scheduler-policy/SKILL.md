---
name: add-scheduler-policy
description: >-
  Guides adding a new CPU or network scheduling policy behind ICPUScheduler or
  INetworkScheduler without leaking policy logic into SimulationEngine. Use when
  implementing baseline or proposed scheduling algorithms (e.g., CPF, HLF,
  EDF-Net, or branch-adaptive co-scheduling).
---

# Add a Scheduler Policy

## Steps

1. Choose the interface:
   - CPU policy: subclass `sim::ICPUScheduler` in `include/sim/<name>_scheduler.hpp` and implement in `src/<name>_scheduler.cpp` (reference: `include/sim/edf_scheduler.hpp`, `src/edf_scheduler.cpp`).
   - Network policy: subclass `sim::INetworkScheduler` (reference: `include/sim/network_scheduler.hpp`, `src/fifo_network_scheduler.cpp`).
2. Keep `SimulationEngine` policy-agnostic:
   - Only pass neutral state fields through `ReadyTaskRef` / `ReadyMessageRef` (or read-only hooks) if the existing struct lacks a needed input.
   - Never add `if (policy == ...)` branches inside `src/simulation_engine.cpp`.
3. Define a strict, deterministic total order for tie-breaking (ending with `job_id`, task/edge IDs, and `enqueue_seq`) and implement `reset()` cleanly so repeated `SimulationEngine::run()` calls are identical.
4. Register the new `.cpp` file inside `add_library(sim_core STATIC ...)` in `CMakeLists.txt`.
5. Add GoogleTest cases covering:
   - A hand-calculated scenario showing the new policy beats or differs from `FIFOScheduler` / `FIFONetworkScheduler`.
   - Equal-primary-key deterministic tie-breaking across all secondary keys.
   - Repeated-run determinism and `no_cpu_overlaps` / `no_network_overlaps` invariants.
   - A brief note in `docs/SPEC_NOTES.md` labeling whether the policy is a literature-inspired adaptation rather than a faithful reproduction.
6. Run the `build-and-verify` skill to confirm zero warnings and 100% passing tests.
