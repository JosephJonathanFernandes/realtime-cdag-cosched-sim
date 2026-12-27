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

## 3. Milestone 2 Design Decisions (Deadlines, Tardiness & Global EDF)

- **Completion-Time Accounting vs. Explicit `DeadlineCheck` Events:**
  Because our confirmed baseline policy continues executing jobs to completion after a deadline miss (never aborting or dropping unfinished work), an explicit `DeadlineCheck` event performs no state transition or dispatch action when `t = d_k`. Instead, `SimulationEngine` computes `F_k = max(finish_us)` when a job's final task completes and classifies:
  - **On-time:** `F_k <= d_k`, `tardiness_us = 0`.
  - **Missed:** `F_k > d_k`, `tardiness_us = F_k - d_k`.
  This avoids unnecessary events in the priority queue (especially for M1 backward-compatible default-deadline DAGs with `d_k = INT64_MAX`) while guaranteeing exact deadline-boundary semantics (`F_k == d_k` is always on-time). If a later milestone introduces deadline-abort policies or mid-job miss notifications, an explicit rank-5 `DeadlineCheck` event can be added cleanly.
- **Tardiness Metric Interpretation:**
  `max_observed_tardiness_us` is strictly the maximum observed tardiness across the executed workload — it is **not** a formal mathematical worst-case response-time or tardiness bound.
- **Global EDF Optimality Caveat:**
  `GlobalEDFScheduler` is a standard deadline-aware baseline adapted to non-preemptive DAG execution using the owning job's absolute deadline `d_k`. It is **not** claimed optimal for non-preemptive tasks, multiprocessors, or DAG precedence constraints.

## 4. Milestone 3 Design Decisions (Network Resource Simulation)

- **Pipelined Channel Semantics:**
  For any message with `M > 0` bits on a channel of bandwidth `B > 0` bps and propagation latency `L >= 0` us:
  - Channel occupancy (serialization) is `[start, start + T_ser)` where `T_ser = ceil((M * 1'000'000) / B)`.
  - `MSG_CHANNEL_FREE` fires at `start + T_ser`, making the channel immediately available for the next queued message even while the previous message is still propagating on the wire.
  - `MSG_DELIVERED` fires at `start + T_ser + L`, satisfying that incoming dependency at the destination task.
- **Zero-Size Edge Semantics:**
  - `M == 0 && L == 0` (**pure precedence edge**): bypasses network channel occupancy and schedules `MSG_DELIVERED` at `now_us`. Because Phase 1 drains in a fixed-point loop (`while (!eq.empty() && eq.top().timestamp_us == now_us)`), the delivery is processed at `now_us` before Phase 2 dispatches any CPU task or network message.
  - `M == 0 && L > 0` (**zero-serialization delayed edge**): occupies zero channel serialization time (bypasses the shared channel queue so it does not consume bandwidth or block `M > 0` frames) and schedules `MSG_DELIVERED` at `now_us + L` (overflow-checked).
- **Portable Overflow-Safe Ceiling Math:**
  `compute_serialization_time_us(M, B)` splits `M = q * B + r` (`0 <= r < B`), checks `q <= INT64_MAX / 1'000'000`, and computes `ceil((r * 1'000'000) / B)` via 20-bit binary long division in `uint64_t` with zero floating point and zero compiler extensions.
- **Event Ordering (Phase 1 Ranks):**
  `1. JobRelease`, `2. TaskComplete`, `3. MsgChannelFree`, `4. MsgDelivered`. Ties break deterministically by ascending `(job_id, task_id, dst_task_id, seq_id)`.
- **Network Utilization Definition:**
  `network_utilization = network_busy_time_us / (num_channels * makespan_us)` (when `makespan_us > 0`), counting only serialization occupancy (`T_ser`), not propagation time.
