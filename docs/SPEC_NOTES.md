# Specification Notes & Clarifications (Phase 3.1 -> Phase 4)

This document records the two specification clarifications approved before starting Phase 4 (Milestone 1).

## 1. Network Bandwidth Validation & Units (Deferred to Milestone 3)

Whenever network transmission is enabled (Milestone 3 onward):

- **Strict Positivity:** Network bandwidth must satisfy `B > 0`. Zero or negative bandwidth is invalid and must be rejected at configuration/validation time so that serialization time is always well-defined.
- **Units:**
  - Message size `M_e`: **bits** (integer, `M_e >= 0`).
  - Channel bandwidth `B`: **bits per second** (`bps`, strictly positive integer, `B > 0`).
  - Propagation latency `L_e`: **microseconds** (`int64_t`, `L_e >= 0`).
  - Serialization (channel occupancy) time `T_ser(e)`: **integer microseconds** (`int64_t`), rounded **up** (ceiling) to guarantee conservative non-zero channel occupancy for any positive message:

    $$T_{\text{ser}}(e) = \left\lceil \frac{M_e \times 10^6}{B} \right\rceil$$

    (For `M_e == 0`, `T_ser(e) = 0`, representing a zero-cost pure precedence edge when `L_e == 0`.)
- **Overflow-Safe Integer Arithmetic:** Implementation in M3 must avoid `M_e * 1'000'000` overflowing 64-bit integers (e.g., by splitting quotient/remainder `q = M_e / B`, `r = M_e % B`, or using checked arithmetic / `__uint128_t` equivalent helper on MSVC).

## 2. Milestone 1 Scope Boundary

Milestone 1 is deliberately limited to:
- Basic DAG model (`Task`, `Edge`, `DAG`) and static validation (non-empty, unique IDs, `exec_time_us > 0`, `release_time_us >= 0`, valid endpoints, no self-loops, no duplicate edges, acyclicity via Kahn's algorithm).
- `CPUResourceManager` for `m` homogeneous, non-preemptive CPU cores with strict non-overlap invariants.
- `EventQueue` and `SimulationEngine` implementing deterministic **Two-Phase same-timestamp event draining** from the start.
- `ICPUScheduler` interface and a single `FIFOScheduler`.
- Automated GoogleTest verification tests executed through CTest.

Explicitly deferred to later milestones:
- **M2:** Deadlines, tardiness tracking, deadline-boundary checks (`F_k == d_k` on-time vs. `F_k == d_k + 1` miss).
- **M3:** Network resource manager, bandwidth validation, serialization/propagation pipelining, zero-cost message delivery cascades.
- **M4:** Conditional branches, guard predicates, AND/OR joins, branch pruning.
- **M5:** Backward-propagated priority calculations (`W_rem`, `LCT`, `LST`, `LMD`, `LMS`), worked examples, baseline & branch-adaptive scheduling algorithms.
