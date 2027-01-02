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

## 5. Milestone 4 Design Decisions (Conditional DAGs, Guards, AND/OR Joins & Pruning)

- **Guard Predicates & Branch Variables:**
  Each branch task `c` (`num_branches >= 2`) defines a discrete runtime variable `X_c in {0, ..., num_branches - 1}`. Tasks and edges carry conjunctive `GuardPredicate` objects (empty predicate = unconditional `TRUE`). At runtime, `ConditionalBranchManager::evaluate_guard()` returns `False` if any literal contradicts a resolved branch, `True` if all literals match resolved branches, or `Unknown` otherwise.
- **Static Validation Rules (`DAG::validate()`):**
  - Branch nodes must have `num_branches >= 2`; non-branch nodes must have `num_branches == 0`.
  - Guard literals must reference existing branch nodes with valid outcomes and no duplicate/contradictory literals on the same branch variable.
  - Causal validity: no task guard may reference itself or any descendant; no edge guard may reference its destination or any descendant.
  - Endpoint consistency: every edge guard must imply both its source and destination task guards.
  - OR-group validity: edges sharing `(dst, or_group_branch_id)` must carry mutually exclusive, exhaustive literals covering `{0, ..., num_branches - 1}`.
- **Deferred Correlated Edges:**
  When a non-branch task `u` completes while an outgoing edge `e = (u, v)` has guard evaluating to `Unknown` (because a parallel branch node `c` has not yet finished), `e` is held in `deferred_edges[job_id]`. When `c` resolves, `e` is either pruned (zero CPU/network usage) or immediately emitted if its guard evaluates to `True`.
- **AND/OR Readiness & Single-Execution Invariant:**
  A `Pending` task `v` transitions to `Ready` at most once when its guard is `True`, all non-pruned mandatory AND-edges (`or_group_branch_id == nullopt`) are delivered, and for each bound OR-group `(v, c)`, `c` is resolved and the single edge matching `(c, X_c)` is delivered.
- **Pre-Sampled Paired-Seed Outcomes:**
  `sample_branch_outcomes(dag, seed)` pre-samples branch outcomes sorted by ascending `TaskId` via `std::mt19937_64(seed)` so every scheduler sees identical runtime branch realizations for fair comparisons.

## 6. Milestone 5 Design Decisions (Urgency Analysis, Baselines & Branch-Adaptive Co-Scheduling)

- **Priority Estimate Semantics:**
  All backward-propagated quantities (`W_rem`, `W_after`, `LCT`, `LST`, `LMD`, `LMS`) in `src/urgency.cpp` are **zero-contention, critical-path-derived scheduling priority estimates** — they are NOT guaranteed feasible start/completion times under competing jobs or shared CPU/network contention. `TaskUrgency` explicitly separates `w_rem_us` (including `C_v`) from `w_after_us` (`w_rem_us - C_v`).
- **Literature-Inspired Baseline Adaptations (`co_schedulers.hpp`):**
  All baselines (`B1` G-EDF+FIFO, `B2` G-EDF+EDF-Net, `B3` CPF+CP-Net, `B4` HLF+FIFO, `B5` Static-CAE CPU+Net) are standardized to this simulator's non-preemptive, shared-channel execution model rather than claimed as faithful reproductions of preemptive or offline papers.
- **Branch-Adaptive Hypothesis (`P1-Core` vs. `P1-Backlog`):**
  Framed strictly as a testable research hypothesis, not claimed optimal or proven novel:
  - `P1-Core` (`alpha == 0.0`): recomputes active-subgraph `DAGUrgencyTable` upon `on_branch_resolved()` and compares exact integer `LST^dyn(v)` (CPU) and `LMS^dyn(e)` (network).
  - `P1-Backlog` (`alpha > 0.0`): experimental extension ranking ready CPU tasks by `LST^dyn(v) - alpha * Q_net(t, v)`, where `Q_net(t, v) = 0` for sinks and otherwise `min_channel_residual_us(now) + sum(T_ser(e'))` over queued messages with `LMS^dyn(e') <= LMS^dyn(e*(v))`.
- **Policy-Agnostic Engine Hooks:**
  `SimulationEngine` passes neutral notifications (`on_job_registered`, `on_branch_resolved`, `on_network_state_update`) and queries `pending_messages()` without embedding any policy-specific branching.

## 7. Locality-Aware Communication Extension (`CommMode::LocalityAware`)

- **`CommMode::AlwaysNetwork` (default):** Every edge with `M > 0` traverses the shared network channel regardless of task core placement.
- **`CommMode::LocalityAware`:** If both endpoints `src` and `dst` have `pinned_core` set to the exact same `CoreId`, the edge bypasses the network channel (`local_transfer = true`, `t_tx = 0` in `compute_dag_urgency()`, delivered at `now_us` in Phase 1). Cross-core and unpinned edges still traverse the shared channel normally.
- **Pinned Dispatch:** Ready tasks whose `pinned_core` is currently busy are deferred in Phase 2 and re-enqueued into the scheduler without altering their `enqueue_seq`.

## 8. Preemptive CPU Execution & Multi-Channel Extensions (`ExecMode::Preemptive`, `q > 1`)

- **`ExecMode::NonPreemptive` (default):** Tasks run to completion without interruption.
- **`ExecMode::Preemptive` (opt-in):** After Phase 2 fills all idle cores, ready tasks may preempt a strictly lower-priority running task (according to `ICPUScheduler::is_higher_priority()`). Preemption uses zero context-switch overhead, truncates the active `ExecutionInterval` in `CPUResourceManager::history()`, deducts elapsed execution from `remaining_exec_us`, and lazily cancels the victim's old `TaskComplete` event via `task_generation`.
- **Multi-Channel Network (`num_channels = q >= 1`):** `NetworkResourceManager` already supports `q` identical shared channels; Sweep H evaluates `q in {1, 2, 4}` alongside unit tests in `tests/m7_tests.cpp`.

## 9. Milestone 8 Extensions (`P2-Hybrid`, Context-Switch Overhead, Early Execution, Random c-DAGs & `O(log N)` Heaps)

- **`P2-Hybrid` (`HybridCongestionCPUScheduler` / `HybridCongestionNetworkScheduler`):** Switches from dynamic `LST^dyn` / `LMS^dyn` (when queued network messages `< congestion_threshold`) to job-level deadline `d_k` (when `>= congestion_threshold`). Uses a fixed threshold (`4` in `exp_runner.exe`).
- **Context-Switch Overhead (`context_switch_us >= 0`):** On preemption, the victim is truncated at `now_us`, and the preempting task occupies `[now_us, now_us + context_switch_us + remaining_exec_us)`. The task cannot be preempted while inside its context-switch window (`now_us <= work_start_on_core[c]`).
- **Early Execution (`actual_exec_time_us`):** Optional per-task actual duration constrained to `[1, exec_time_us]`. Schedulers and `compute_dag_urgency()` strictly observe `exec_time_us` (WCET) only.
- **`O(log N)` Versioned Heaps:** All static schedulers (B2–B5), `P1-Core` (`alpha == 0`), and `BranchAdaptiveNetworkScheduler` use `std::priority_queue` with scheduler-local `local_versions_` lazy invalidation (preventing shared-state version clobbering between CPU and network instances).

## 10. Milestone 9 Extensions (Channel-Normalized Hysteresis, Analytical Bounds & Wilcoxon Stats)

- **Channel-Normalized `P2-Hybrid` with Hysteresis:**
  `HybridCongestionCPUScheduler` and `HybridCongestionNetworkScheduler` interpret the constructor parameter as `per_channel_threshold` (`k`, default `4`):
  - `enter_threshold = k * max(1, num_channels)`
  - `exit_threshold = (k == 0) ? 0 : max(1, enter_threshold / 2)`
  - Enters congested (job-level EDF) mode when `q_len >= enter_threshold` and exits back to dynamic `LST^dyn` / `LMS^dyn` only when `q_len < exit_threshold` (preventing mode thrashing inside `[exit, enter)`).
  - Both schedulers use dual `O(log N)` priority queues (`lst_heap_`/`lms_heap_` with scheduler-local `local_versions_` + `edf_heap_`).
- **Preemptive Network-View Refresh & Channel Config Hook:**
  `INetworkScheduler::on_network_config(num_channels)` notifies network schedulers of `q` at run start. `NetworkBacklogView::num_channels` carries `q` to CPU schedulers, and Phase 2 refreshes `on_network_state_update()` whenever `scheduler_.has_ready_tasks() && (cpu.has_idle_core() || exec_mode_ == ExecMode::Preemptive)`.
- **Analytical Isolated-DAG Bounds (`schedulability.hpp` / `schedulability.cpp`):**
  Computes overflow-safe integer microsecond isolated single-DAG lower (`len(G)`) and Graham-style upper bounds (`len + ceil(max(0, vol_cpu - cp_cpu) / m) + ceil(max(0, vol_net - cp_net) / q)`). Uses exact branch-outcome enumeration up to `4096` combinations (conservative all-active fallback above). Strictly single-DAG isolated bounds, not multi-job global schedulability proofs.
- **Paired Non-Parametric Statistics (`analysis/analyze_results.py`):**
  Reports two-sided tie-corrected paired Wilcoxon signed-rank `p`-values (`p = 1.0` when all paired differences are `0`) alongside `ΔDMR ± 95% CI` and `W/T/L` counts.

## 11. Milestone 10 Extensions

- **`HybridMetric`:** `QueueCount` (default, P2-Hybrid) or `BacklogTimeUs` (P3-TimeHybrid). For `BacklogTimeUs` the CPU side uses `channel_residual_us + sum(ser_time_us) / q`; the network side tracks queued serialization time via `compute_serialization_time_us`. Enter threshold is in us per channel; exit is `max(1, enter/2)`.
- **Heterogeneous cores:** `set_core_speeds(pct)` (size == cores, all > 0). Duration on core c is `ceil(base*100/speed)` (min 1). Unpinned tasks use the fastest idle core (lowest id on ties). `ExecMode::Preemptive` with non-100 speeds throws `std::invalid_argument`.
- **Graduated arms:** for `num_branches >= 3` intermediate outer arms interpolate from light up to light + 0.55*(heavy - light).

## 12. Milestone 11 Extensions

- **`ICPUScheduler::select_core` & `P4-Hetero`:** Optional hook receiving `(task, idle_cores, core_speeds_pct, now_us)`; returning `std::nullopt` preserves fastest-idle-core fallback. `HeteroAwareCPUScheduler` places tasks on the slowest idle core satisfying `now_us + scaled_exec(C_v, s) <= LCT^dyn(v)`.
- **Tail Tardiness Percentiles:** `SimulationMetrics` records integer nearest-rank `p95_tardiness_us` and `p99_tardiness_us` over completed jobs.
- **Release Jitter:** `WorkloadConfig::release_jitter_max` (default `0.35`, valid in `[0.0, 1.0)`) controls per-job arrival perturbation.

## 13. Milestone 12 Extensions

- **Energy Accounting:** Post-run normalized `cpu_energy_units` (`(s/100)^3` active + `0.05` idle leakage per core-us), `net_energy_units` (`0.5` per channel serialization us), and `total_energy_units` in `SimulationMetrics`.
- **Work-Conserving `P4-Hetero`:** `HeteroAwareCPUScheduler::select_core` returns `std::nullopt` when `!has_ready_tasks()` so fast BIG cores are never left idle.

## 14. Milestone 13 Extensions

- **`P5-Energy` (`EnergyAwareCPUScheduler`):** Always selects the slowest idle core satisfying `now_us + scaled_exec(C_v, s) <= LCT^dyn(v)` (even when `!has_ready_tasks()`), exposing the Energy-DMR Pareto frontier.
- **Python Unit Tests:** `tests/test_analysis.py` (`unittest`) verifies `ci95`, `wilcoxon_signed_rank_p`, and policy metadata consistency in CI.

## 15. Milestone 14 Extensions

- **`AdmissionController` (`filter_workload_admission`):** Standalone pre-dispatch filter checking `isolated_lower_bound_us <= D_k` and sliding-window CPU/network utilization caps over `window_us`, preventing domino-effect deadline misses under overload.

## 16. Milestone 15 Extensions

- **`write_chrome_trace_json` (`trace_export.hpp/.cpp`):** Exports CPU intervals (pid 1), network serialization intervals (pid 2), and branch-resolution instants to Perfetto-compatible JSON.

## 17. Milestone 16 Extensions

- **Job Weights (`DAG::set_weight`):** Positive integer `weight >= 1` (default `1`) propagated to `ReadyTaskRef`, `ReadyMessageRef`, `JobRecord`, and `SimulationMetrics` (`weighted_deadline_miss_ratio`, `weighted_mean_tardiness_us`).
- **`P6-Weighted`:** Ranks ready tasks/messages by `(urgency_us - now_us) / w` when non-negative and `(urgency_us - now_us) * w` when negative.

## 18. Milestone 17 Extensions

- **`DeadlinePolicy::AbortOnMiss`:** Opt-in policy scheduling rank-5 `EventType::DeadlineCheck` at `d_k`. Unfinished jobs at `d_k` are aborted (cores released via `cpu.preempt`, remaining tasks/edges pruned, stale queue entries lazily skipped).

## 19. Milestone 19 Extensions

- **`dag_io`:** Portable `TASK <id> <exec_us>` / `EDGE <src> <dst> <bits> <prop_us>` loader/saver.
- **Preemptive Heterogeneous Cores:** Speed-scaled preemption deducts `floor(elapsed * speed_pct / 100)` nominal work.
- **Multi-Job RTA:** `compute_multi_job_rta` adds `ceil(sum_cpu / m) + ceil(sum_net / q)` interference to `isolated_comm_upper_bound_us`.
