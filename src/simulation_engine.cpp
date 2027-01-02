#include "sim/simulation_engine.hpp"

#include <algorithm>
#include <limits>
#include <memory>
#include <set>
#include <stdexcept>
#include <string>

namespace sim {

namespace {

TimeUs checked_add_time(TimeUs base, TimeUs delta, const std::string& context) {
    if (delta < 0) {
        throw std::invalid_argument("Negative duration in " + context + ".");
    }
    if (delta > std::numeric_limits<TimeUs>::max() - base) {
        throw std::overflow_error(
            "Timestamp overflow in " + context + ": base=" + std::to_string(base) +
            " + delta=" + std::to_string(delta) + ".");
    }
    return base + delta;
}

enum class EdgeStatus : std::uint8_t {
    Pending = 0,
    Deferred = 1,
    Emitted = 2,
    Delivered = 3,
    Pruned = 4
};

}  // namespace

SimulationEngine::SimulationEngine(std::uint32_t num_cores, ICPUScheduler& scheduler)
    : num_cores_(num_cores),
      scheduler_(scheduler),
      core_speeds_pct_(num_cores, 100u) {
    if (num_cores_ == 0) {
        throw std::invalid_argument("SimulationEngine requires at least 1 CPU core.");
    }
}

SimulationEngine::SimulationEngine(std::uint32_t num_cores, ICPUScheduler& scheduler,
                                   BitsPerSec network_bandwidth_bps,
                                   INetworkScheduler& net_scheduler,
                                   std::uint32_t num_channels)
    : num_cores_(num_cores),
      scheduler_(scheduler),
      network_enabled_(true),
      network_bandwidth_bps_(network_bandwidth_bps),
      num_channels_(num_channels),
      net_scheduler_(&net_scheduler),
      core_speeds_pct_(num_cores, 100u) {
    if (num_cores_ == 0) {
        throw std::invalid_argument("SimulationEngine requires at least 1 CPU core.");
    }
    if (num_channels_ == 0) {
        throw std::invalid_argument(
            "SimulationEngine requires at least 1 network channel.");
    }
    if (network_bandwidth_bps_ <= 0) {
        throw std::invalid_argument(
            "SimulationEngine network bandwidth must be strictly positive (> 0), got: " +
            std::to_string(network_bandwidth_bps_));
    }
}

void SimulationEngine::set_context_switch_us(TimeUs overhead_us) {
    if (overhead_us < 0) {
        throw std::invalid_argument(
            "Context-switch overhead must be non-negative (>= 0), got: " +
            std::to_string(overhead_us));
    }
    context_switch_us_ = overhead_us;
}

void SimulationEngine::set_per_hop_switch_delay_us(TimeUs delay_us) {
    if (delay_us < 0) {
        throw std::invalid_argument(
            "Per-hop switch delay must be non-negative (>= 0), got: " +
            std::to_string(delay_us));
    }
    per_hop_switch_delay_us_ = delay_us;
}

void SimulationEngine::set_core_speeds(const std::vector<std::uint32_t>& speeds_pct) {
    if (speeds_pct.size() != static_cast<std::size_t>(num_cores_)) {
        throw std::invalid_argument(
            "set_core_speeds: expected " + std::to_string(num_cores_) +
            " entries, got " + std::to_string(speeds_pct.size()) + ".");
    }
    for (std::uint32_t s : speeds_pct) {
        if (s == 0) {
            throw std::invalid_argument(
                "set_core_speeds: all core speeds must be strictly positive (> 0).");
        }
    }
    core_speeds_pct_ = speeds_pct;
}

void SimulationEngine::add_dag(const DAG& dag) {
    const ValidationResult vr = dag.validate();
    if (!vr.ok) {
        throw std::invalid_argument("Cannot add invalid DAG (job " +
                                    std::to_string(dag.job_id()) + "): " + vr.error);
    }
    if (dag.has_branch_nodes()) {
        throw std::invalid_argument(
            "Conditional DAG (job " + std::to_string(dag.job_id()) +
            ") contains branch nodes; use add_dag(dag, branch_outcomes).");
    }
    if (dags_.find(dag.job_id()) != dags_.end()) {
        throw std::invalid_argument("Duplicate job_id: " + std::to_string(dag.job_id()));
    }
    for (const Task& t : dag.tasks()) {
        if (t.pinned_core.has_value() && *t.pinned_core >= num_cores_) {
            throw std::invalid_argument(
                "Task " + std::to_string(t.id) + " in job " +
                std::to_string(dag.job_id()) + " pinned to invalid core " +
                std::to_string(*t.pinned_core) + " (num_cores=" +
                std::to_string(num_cores_) + ").");
        }
    }
    if (!network_enabled_) {
        for (const Edge& e : dag.edges()) {
            if (e.message_size_bits > 0 || e.prop_latency_us > 0) {
                throw std::invalid_argument(
                    "DAG (job " + std::to_string(dag.job_id()) + ") edge " +
                    std::to_string(e.src) + " -> " + std::to_string(e.dst) +
                    " has network cost, but SimulationEngine is in CPU-only mode.");
            }
        }
    }
    dags_.emplace(dag.job_id(), dag);
}

void SimulationEngine::add_dag(const DAG& dag, const BranchOutcomeMap& branch_outcomes) {
    const ValidationResult vr = dag.validate();
    if (!vr.ok) {
        throw std::invalid_argument("Cannot add invalid DAG (job " +
                                    std::to_string(dag.job_id()) + "): " + vr.error);
    }
    if (dags_.find(dag.job_id()) != dags_.end()) {
        throw std::invalid_argument("Duplicate job_id: " + std::to_string(dag.job_id()));
    }
    for (const Task& t : dag.tasks()) {
        if (t.pinned_core.has_value() && *t.pinned_core >= num_cores_) {
            throw std::invalid_argument(
                "Task " + std::to_string(t.id) + " in job " +
                std::to_string(dag.job_id()) + " pinned to invalid core " +
                std::to_string(*t.pinned_core) + " (num_cores=" +
                std::to_string(num_cores_) + ").");
        }
    }
    if (!network_enabled_) {
        for (const Edge& e : dag.edges()) {
            if (e.message_size_bits > 0 || e.prop_latency_us > 0) {
                throw std::invalid_argument(
                    "DAG (job " + std::to_string(dag.job_id()) + ") edge " +
                    std::to_string(e.src) + " -> " + std::to_string(e.dst) +
                    " has network cost, but SimulationEngine is in CPU-only mode.");
            }
        }
    }
    branch_mgr_.register_job(dag.job_id(), dag, branch_outcomes);
    dags_.emplace(dag.job_id(), dag);
}

SimulationResult SimulationEngine::run() {
    // Heterogeneous core speeds are supported in both NonPreemptive and Preemptive modes.

    auto scale_exec_for_core = [&](TimeUs base_us, CoreId c) -> TimeUs {
        const std::uint32_t sp = core_speeds_pct_.at(c);
        if (sp == 100u) {
            return base_us;
        }
        const std::uint64_t b = static_cast<std::uint64_t>(base_us);
        const std::uint64_t s = static_cast<std::uint64_t>(sp);
        const std::uint64_t kMaxTime =
            static_cast<std::uint64_t>(std::numeric_limits<TimeUs>::max());
        const std::uint64_t q = b / s;
        const std::uint64_t r = b % s;
        if (q > kMaxTime / 100ULL) {
            throw std::overflow_error("Scaled execution time overflow on heterogeneous core.");
        }
        const std::uint64_t whole = q * 100ULL;
        const std::uint64_t frac = (r == 0ULL) ? 0ULL : ((r * 100ULL - 1ULL) / s + 1ULL);
        if (frac > kMaxTime - whole) {
            throw std::overflow_error("Scaled execution time overflow on heterogeneous core.");
        }
        const std::uint64_t scaled = whole + frac;
        return static_cast<TimeUs>(scaled > 0ULL ? scaled : 1ULL);
    };

    SimulationResult result;
    CPUResourceManager cpu(num_cores_);
    std::unique_ptr<NetworkResourceManager> net;
    EventQueue eq;
    scheduler_.reset();
    branch_mgr_.reset_runtime_state();

    if (network_enabled_) {
        net = std::make_unique<NetworkResourceManager>(num_channels_,
                                                       network_bandwidth_bps_);
        net_scheduler_->reset();
        net_scheduler_->on_network_config(num_channels_);
    }

    std::map<std::pair<JobId, TaskId>, std::size_t> remaining_deps;
    std::map<std::pair<JobId, TaskId>, TimeUs> remaining_exec_us;
    std::map<std::pair<JobId, TaskId>, std::uint64_t> task_generation;
    std::vector<std::optional<ReadyTaskRef>> running_on_core(num_cores_);
    std::vector<TimeUs> work_start_on_core(num_cores_, 0);
    std::map<JobId, std::size_t> remaining_job_tasks;
    std::map<MessageKey, EdgeStatus> edge_status;
    std::map<JobId, std::vector<Edge>> deferred_edges;
    std::map<JobId, std::set<TaskId>> job_pruned_tasks;
    std::map<JobId, std::set<std::pair<TaskId, TaskId>>> job_pruned_edges;
    std::set<JobId> aborted_job_set;
    std::uint64_t next_task_enqueue_seq = 0;
    std::uint64_t next_msg_enqueue_seq = 0;
    std::size_t cpu_decisions = 0;
    std::size_t net_decisions = 0;
    std::size_t branch_recomputes = 0;
    std::size_t cpu_preemptions = 0;
    TimeUs total_ctx_switch = 0;

    // Initialize task/job/message records, dependency counts, and JobRelease events.
    for (const auto& kv : dags_) {
        const JobId job_id = kv.first;
        const DAG& dag = kv.second;
        const BitsPerSec bw = network_enabled_ ? network_bandwidth_bps_ : 0;
        scheduler_.on_job_registered(dag, bw, comm_mode_);
        if (network_enabled_) {
            net_scheduler_->on_job_registered(dag, bw, comm_mode_);
        }
        result.job_records[job_id] = JobRecord{
            job_id,
            dag.release_time_us(),
            dag.relative_deadline_us(),
            dag.absolute_deadline_us(),
            0,
            0,
            0,
            0,
            dag.weight(),
            false,
            false
        };
        remaining_job_tasks[job_id] = dag.tasks().size();

        for (const Task& t : dag.tasks()) {
            const auto key = std::make_pair(job_id, t.id);
            result.task_records[key] = TaskRecord{
                job_id, t.id, 0, 0, 0, 0, TaskState::Pending
            };
            remaining_deps[key] = dag.in_degree(t.id);
            remaining_exec_us[key] = t.actual_exec_time_us.value_or(t.exec_time_us);
            task_generation[key] = 0;
        }
        for (const Edge& e : dag.edges()) {
            const MessageKey mkey{job_id, e.src, e.dst};
            edge_status[mkey] = EdgeStatus::Pending;
            if (network_enabled_) {
                result.message_records[mkey] = MessageRecord{
                    job_id, e.src, e.dst, e.message_size_bits, e.prop_latency_us,
                    0, 0, 0, 0, 0, 0, 0, false, false, false, false
                };
            }
        }
        eq.push(Event{dag.release_time_us(), EventType::JobRelease, job_id, 0, 0, 0, 0, 0, 0});
        if (deadline_policy_ == DeadlinePolicy::AbortOnMiss) {
            eq.push(Event{dag.absolute_deadline_us(), EventType::DeadlineCheck,
                          job_id, 0, 0, 0, 0, 0, 0});
        }
    }

    auto finalize_job_if_done = [&](JobId job_id) {
        if (remaining_job_tasks.at(job_id) != 0) {
            return;
        }
        JobRecord& jrec = result.job_records.at(job_id);
        if (jrec.completed) {
            return;
        }
        jrec.completed = true;
        if (jrec.completion_time_us > jrec.absolute_deadline_us) {
            jrec.missed_deadline = true;
            jrec.tardiness_us = jrec.completion_time_us - jrec.absolute_deadline_us;
        } else {
            jrec.missed_deadline = false;
            jrec.tardiness_us = 0;
        }
    };

    auto mark_ready = [&](JobId job_id, TaskId task_id, TimeUs now_us) {
        const auto key = std::make_pair(job_id, task_id);
        TaskRecord& rec = result.task_records.at(key);
        if (rec.state != TaskState::Pending) {
            throw std::logic_error("Task (" + std::to_string(job_id) + ", " +
                                   std::to_string(task_id) +
                                   ") attempted duplicate Ready transition.");
        }
        rec.state = TaskState::Ready;
        rec.ready_time_us = now_us;
        const TimeUs job_deadline = result.job_records.at(job_id).absolute_deadline_us;
        scheduler_.on_task_ready(
            ReadyTaskRef{job_id, task_id, job_deadline, now_us, next_task_enqueue_seq++,
                         dags_.at(job_id).weight()});
    };

    auto is_conditional_task_ready = [&](JobId job_id, TaskId task_id) -> bool {
        const DAG& dag = dags_.at(job_id);
        const Task& task = dag.task(task_id);
        if (result.task_records.at({job_id, task_id}).state != TaskState::Pending) {
            return false;
        }
        if (branch_mgr_.evaluate_guard(job_id, task.guard) != GuardEval::True) {
            return false;
        }
        std::map<TaskId, bool> or_group_satisfied;
        for (const Edge& e : dag.incoming_edges(task_id)) {
            const MessageKey mkey{job_id, e.src, e.dst};
            const EdgeStatus st = edge_status.at(mkey);
            if (!e.or_group_branch_id.has_value()) {
                // Mandatory AND-edge: must be delivered unless pruned.
                if (st != EdgeStatus::Pruned && st != EdgeStatus::Delivered) {
                    return false;
                }
            } else {
                const TaskId bid = *e.or_group_branch_id;
                if (or_group_satisfied.find(bid) == or_group_satisfied.end()) {
                    or_group_satisfied[bid] = false;
                }
                if (branch_mgr_.is_resolved(job_id, bid)) {
                    const BranchOutcome chosen = branch_mgr_.resolved_outcome(job_id, bid);
                    for (const GuardLiteral& lit : e.guard.literals) {
                        if (lit.branch_task_id == bid &&
                            lit.expected_outcome == chosen &&
                            st == EdgeStatus::Delivered) {
                            or_group_satisfied[bid] = true;
                        }
                    }
                }
            }
        }
        for (const auto& kv : or_group_satisfied) {
            if (!kv.second) {
                return false;
            }
        }
        return true;
    };

    auto try_mark_ready_conditional = [&](JobId job_id, TaskId task_id, TimeUs now_us) {
        if (is_conditional_task_ready(job_id, task_id)) {
            mark_ready(job_id, task_id, now_us);
        }
    };

    auto emit_edge = [&](JobId job_id, const Edge& e, TimeUs now_us) {
        const MessageKey mkey{job_id, e.src, e.dst};
        EdgeStatus& st = edge_status.at(mkey);
        if (st == EdgeStatus::Pruned || st == EdgeStatus::Emitted ||
            st == EdgeStatus::Delivered) {
            return;
        }
        const DAG& dag = dags_.at(job_id);
        if (!network_enabled_) {
            st = EdgeStatus::Delivered;
            if (!dag.has_branch_nodes()) {
                const auto dst_key = std::make_pair(job_id, e.dst);
                if (remaining_deps.at(dst_key) == 0) {
                    throw std::logic_error("Dependency count underflow.");
                }
                if (--remaining_deps[dst_key] == 0) {
                    mark_ready(job_id, e.dst, now_us);
                }
            } else {
                try_mark_ready_conditional(job_id, e.dst, now_us);
            }
        } else {
            MessageRecord& mrec = result.message_records.at(mkey);
            mrec.ready_time_us = now_us;
            st = EdgeStatus::Emitted;
            const Task& src_t = dag.task(e.src);
            const Task& dst_t = dag.task(e.dst);
            const bool is_local_transfer =
                (comm_mode_ == CommMode::LocalityAware &&
                 src_t.pinned_core.has_value() &&
                 dst_t.pinned_core.has_value() &&
                 *src_t.pinned_core == *dst_t.pinned_core);
            if (is_local_transfer) {
                mrec.bypassed_channel = true;
                mrec.local_transfer = true;
                mrec.serialization_time_us = 0;
                mrec.tx_start_us = now_us;
                mrec.ser_end_us = now_us;
                mrec.queue_wait_us = 0;
                eq.push(Event{now_us, EventType::MsgDelivered, job_id,
                              e.src, e.dst, 0, 0, 0, 0});
            } else if (e.message_size_bits == 0) {
                // Zero-size message: zero serialization occupancy, bypasses channel.
                // If L == 0, delivered at now_us and drained in the same Phase 1 loop.
                mrec.bypassed_channel = true;
                mrec.serialization_time_us = 0;
                mrec.tx_start_us = now_us;
                mrec.ser_end_us = now_us;
                mrec.queue_wait_us = 0;
                const TimeUs deliver_at = checked_add_time(
                    now_us, e.prop_latency_us,
                    "zero-size message delivery for job " + std::to_string(job_id) +
                        ", edge " + std::to_string(e.src) + "->" +
                        std::to_string(e.dst));
                eq.push(Event{deliver_at, EventType::MsgDelivered, job_id,
                              e.src, e.dst, 0, 0, 0, 0});
            } else {
                const TimeUs job_deadline =
                    result.job_records.at(job_id).absolute_deadline_us;
                const TimeUs hop_extra =
                    (e.hop_count > 1 && per_hop_switch_delay_us_ > 0)
                        ? static_cast<TimeUs>(e.hop_count - 1) * per_hop_switch_delay_us_
                        : 0;
                const TimeUs eff_prop = checked_add_time(
                    e.prop_latency_us, hop_extra, "multi-hop propagation latency");
                net_scheduler_->on_message_ready(ReadyMessageRef{
                    job_id, e.src, e.dst, e.message_size_bits,
                    eff_prop, job_deadline, now_us, next_msg_enqueue_seq++,
                    dags_.at(job_id).weight()});
            }
        }
    };

    // Two-Phase Timestamp Drain:
    // Phase 1 drains all state-transition events at timestamp `now_us` in strict
    // (timestamp, type, job_id, task_id, dst_task_id, seq_id) order:
    //   1. JobRelease
    //   2. TaskComplete
    //   3. MsgChannelFree
    //   4. MsgDelivered
    // Including newly generated same-timestamp events (e.g., M=0, L=0 deliveries).
    // Phase 2 dispatches ready CPU tasks and ready network messages once settled.
    while (!eq.empty()) {
        const TimeUs now_us = eq.top().timestamp_us;
        std::size_t drained = 0;

        // Phase 1: Drain all events at now_us.
        while (!eq.empty() && eq.top().timestamp_us == now_us) {
            const Event ev = eq.pop();
            if (ev.type == EventType::TaskComplete &&
                ev.generation != task_generation.at({ev.job_id, ev.task_id})) {
                continue;  // Ignore lazily cancelled completion from a preempted slice.
            }
            result.processed_events.push_back(ev);
            ++drained;

            if (ev.type == EventType::JobRelease) {
                const DAG& dag = dags_.at(ev.job_id);
                std::vector<TaskId> entry_tasks;
                for (const Task& t : dag.tasks()) {
                    if (dag.in_degree(t.id) == 0) {
                        entry_tasks.push_back(t.id);
                    }
                }
                std::sort(entry_tasks.begin(), entry_tasks.end());
                for (TaskId tid : entry_tasks) {
                    if (!dag.has_branch_nodes()) {
                        mark_ready(ev.job_id, tid, now_us);
                    } else {
                        try_mark_ready_conditional(ev.job_id, tid, now_us);
                    }
                }
            } else if (ev.type == EventType::TaskComplete) {
                if (aborted_job_set.find(ev.job_id) != aborted_job_set.end()) {
                    continue;
                }
                cpu.release(ev.core_id, ev.job_id, ev.task_id, now_us);
                running_on_core[ev.core_id] = std::nullopt;
                const auto key = std::make_pair(ev.job_id, ev.task_id);
                remaining_exec_us[key] = 0;
                TaskRecord& rec = result.task_records.at(key);
                if (rec.state != TaskState::Running) {
                    throw std::logic_error("Completing task that is not Running.");
                }
                rec.state = TaskState::Completed;
                rec.finish_us = now_us;
                result.makespan_us = std::max(result.makespan_us, now_us);

                JobRecord& jrec = result.job_records.at(ev.job_id);
                jrec.completion_time_us = std::max(jrec.completion_time_us, now_us);
                ++jrec.active_tasks;
                if (remaining_job_tasks.at(ev.job_id) == 0) {
                    throw std::logic_error("Job task counter underflow.");
                }
                --remaining_job_tasks[ev.job_id];

                const DAG& dag = dags_.at(ev.job_id);
                const Task& completed_task = dag.task(ev.task_id);

                // Resolve conditional branch BEFORE emitting outgoing edges or
                // pruning/releasing correlated subgraphs.
                if (completed_task.is_branch_node) {
                    const BranchOutcome outcome =
                        branch_mgr_.resolve_branch(ev.job_id, ev.task_id);
                    std::size_t pruned_tasks_count = 0;
                    std::size_t pruned_edges_count = 0;

                    // Prune tasks whose guard is now False.
                    std::vector<TaskId> pending_ids;
                    for (const Task& t : dag.tasks()) {
                        TaskRecord& trec = result.task_records.at({ev.job_id, t.id});
                        if (trec.state != TaskState::Pending) {
                            continue;
                        }
                        if (branch_mgr_.evaluate_guard(ev.job_id, t.guard) ==
                            GuardEval::False) {
                            trec.state = TaskState::Pruned;
                            if (remaining_job_tasks.at(ev.job_id) == 0) {
                                throw std::logic_error(
                                    "Job task counter underflow during pruning.");
                            }
                            --remaining_job_tasks[ev.job_id];
                            ++jrec.pruned_tasks;
                            ++pruned_tasks_count;
                            job_pruned_tasks[ev.job_id].insert(t.id);
                        } else {
                            pending_ids.push_back(t.id);
                        }
                    }

                    // Prune edges whose guard is now False (never emitted or transmitted).
                    for (const Edge& e : dag.edges()) {
                        const MessageKey mkey{ev.job_id, e.src, e.dst};
                        EdgeStatus& st = edge_status.at(mkey);
                        if (st == EdgeStatus::Pruned || st == EdgeStatus::Delivered) {
                            continue;
                        }
                        if (branch_mgr_.evaluate_guard(ev.job_id, e.guard) ==
                            GuardEval::False) {
                            if (st == EdgeStatus::Emitted) {
                                throw std::logic_error(
                                    "Cannot prune edge that was already emitted.");
                            }
                            st = EdgeStatus::Pruned;
                            ++pruned_edges_count;
                            job_pruned_edges[ev.job_id].insert({e.src, e.dst});
                            if (network_enabled_) {
                                result.message_records.at(mkey).pruned = true;
                            }
                        }
                    }

                    result.branch_resolutions.push_back(BranchResolutionRecord{
                        ev.job_id, ev.task_id, outcome, now_us,
                        pruned_tasks_count, pruned_edges_count
                    });

                    // Notify policy-agnostic schedulers of the resolved branch & pruned sets.
                    const BitsPerSec bw = network_enabled_ ? network_bandwidth_bps_ : 0;
                    scheduler_.on_branch_resolved(
                        ev.job_id, dag, bw,
                        job_pruned_edges[ev.job_id], job_pruned_tasks[ev.job_id],
                        comm_mode_);
                    if (network_enabled_) {
                        net_scheduler_->on_branch_resolved(
                            ev.job_id, dag, bw,
                            job_pruned_edges[ev.job_id], job_pruned_tasks[ev.job_id],
                            comm_mode_);
                    }
                    ++branch_recomputes;

                    // Release any previously deferred outgoing edges whose guards
                    // just evaluated to True.
                    std::vector<Edge> still_deferred;
                    std::vector<Edge> ready_to_emit;
                    for (const Edge& e : deferred_edges[ev.job_id]) {
                        const MessageKey mkey{ev.job_id, e.src, e.dst};
                        if (edge_status.at(mkey) == EdgeStatus::Pruned) {
                            continue;
                        }
                        const GuardEval ge =
                            branch_mgr_.evaluate_guard(ev.job_id, e.guard);
                        if (ge == GuardEval::True) {
                            ready_to_emit.push_back(e);
                        } else if (ge == GuardEval::Unknown) {
                            still_deferred.push_back(e);
                        }
                    }
                    deferred_edges[ev.job_id] = std::move(still_deferred);
                    std::sort(ready_to_emit.begin(), ready_to_emit.end(),
                              [](const Edge& a, const Edge& b) {
                                  if (a.src != b.src) {
                                      return a.src < b.src;
                                  }
                                  return a.dst < b.dst;
                              });
                    for (const Edge& e : ready_to_emit) {
                        emit_edge(ev.job_id, e, now_us);
                    }

                    // Re-check readiness for remaining Pending tasks (e.g., OR-joins
                    // whose branch variable just resolved).
                    std::sort(pending_ids.begin(), pending_ids.end());
                    for (TaskId pid : pending_ids) {
                        try_mark_ready_conditional(ev.job_id, pid, now_us);
                    }
                }

                // Process outgoing edges of the completing task in ascending dst order.
                std::vector<Edge> out = dag.outgoing_edges(ev.task_id);
                std::sort(out.begin(), out.end(),
                          [](const Edge& a, const Edge& b) { return a.dst < b.dst; });
                for (const Edge& e : out) {
                    const MessageKey mkey{ev.job_id, e.src, e.dst};
                    if (edge_status.at(mkey) == EdgeStatus::Pruned) {
                        continue;
                    }
                    const GuardEval ge =
                        dag.has_branch_nodes()
                            ? branch_mgr_.evaluate_guard(ev.job_id, e.guard)
                            : GuardEval::True;
                    if (ge == GuardEval::False) {
                        edge_status[mkey] = EdgeStatus::Pruned;
                        if (network_enabled_) {
                            result.message_records.at(mkey).pruned = true;
                        }
                    } else if (ge == GuardEval::Unknown) {
                        edge_status[mkey] = EdgeStatus::Deferred;
                        deferred_edges[ev.job_id].push_back(e);
                    } else {
                        emit_edge(ev.job_id, e, now_us);
                    }
                }

                finalize_job_if_done(ev.job_id);
            } else if (ev.type == EventType::MsgChannelFree) {
                if (!net) {
                    throw std::logic_error("MsgChannelFree event in CPU-only mode.");
                }
                net->release(ev.channel_id, ev.job_id, ev.task_id, ev.dst_task_id, now_us);
            } else if (ev.type == EventType::MsgDelivered) {
                if (!network_enabled_) {
                    throw std::logic_error("MsgDelivered event in CPU-only mode.");
                }
                if (aborted_job_set.find(ev.job_id) != aborted_job_set.end()) {
                    continue;
                }
                const MessageKey mkey{ev.job_id, ev.task_id, ev.dst_task_id};
                MessageRecord& mrec = result.message_records.at(mkey);
                if (mrec.pruned) {
                    throw std::logic_error("Pruned message unexpectedly delivered for job " +
                                           std::to_string(ev.job_id) + ", edge " +
                                           std::to_string(ev.task_id) + "->" +
                                           std::to_string(ev.dst_task_id) + ".");
                }
                if (mrec.delivered) {
                    throw std::logic_error("Duplicate message delivery for job " +
                                           std::to_string(ev.job_id) + ", edge " +
                                           std::to_string(ev.task_id) + "->" +
                                           std::to_string(ev.dst_task_id) + ".");
                }
                mrec.delivered = true;
                mrec.delivery_us = now_us;
                edge_status[mkey] = EdgeStatus::Delivered;

                const DAG& dag = dags_.at(ev.job_id);
                if (!dag.has_branch_nodes()) {
                    const auto dst_key = std::make_pair(ev.job_id, ev.dst_task_id);
                    if (remaining_deps.at(dst_key) == 0) {
                        throw std::logic_error(
                            "Dependency count underflow on message delivery.");
                    }
                    if (--remaining_deps[dst_key] == 0) {
                        mark_ready(ev.job_id, ev.dst_task_id, now_us);
                    }
                } else {
                    try_mark_ready_conditional(ev.job_id, ev.dst_task_id, now_us);
                }
            } else if (ev.type == EventType::DeadlineCheck) {
                JobRecord& jrec = result.job_records.at(ev.job_id);
                if (!jrec.completed &&
                    aborted_job_set.find(ev.job_id) == aborted_job_set.end()) {
                    aborted_job_set.insert(ev.job_id);
                    jrec.aborted = true;
                    jrec.missed_deadline = true;
                    jrec.completed = true;
                    jrec.completion_time_us = now_us;
                    jrec.tardiness_us = 0;

                    for (CoreId c = 0; c < num_cores_; ++c) {
                        if (running_on_core[c].has_value() &&
                            running_on_core[c]->job_id == ev.job_id) {
                            cpu.preempt(c, ev.job_id, running_on_core[c]->task_id, now_us);
                            running_on_core[c].reset();
                        }
                    }
                    const DAG& dag = dags_.at(ev.job_id);
                    for (const Task& t : dag.tasks()) {
                        TaskRecord& trec = result.task_records.at({ev.job_id, t.id});
                        if (trec.state == TaskState::Pending ||
                            trec.state == TaskState::Ready ||
                            trec.state == TaskState::Running) {
                            trec.state = TaskState::Pruned;
                        }
                    }
                    remaining_job_tasks[ev.job_id] = 0;
                    for (const Edge& e : dag.edges()) {
                        const MessageKey mkey{ev.job_id, e.src, e.dst};
                        if (edge_status.at(mkey) != EdgeStatus::Delivered) {
                            edge_status[mkey] = EdgeStatus::Pruned;
                            if (network_enabled_) {
                                result.message_records.at(mkey).pruned = true;
                            }
                        }
                    }
                }
            }
        }

        // Phase 2: Dispatch ready CPU tasks and ready network messages.
        if (network_enabled_ && scheduler_.has_ready_tasks() &&
            (cpu.has_idle_core() || exec_mode_ == ExecMode::Preemptive)) {
            NetworkBacklogView view;
            view.channel_residual_us = net->min_channel_residual_us(now_us);
            view.num_channels = num_channels_;
            for (const ReadyMessageRef& qm : net_scheduler_->pending_messages()) {
                const TimeUs t_ser = compute_serialization_time_us(
                    qm.size_bits, network_bandwidth_bps_);
                view.queued_messages.push_back(QueuedMessageInfo{
                    qm.job_id, qm.src_task_id, qm.dst_task_id, t_ser});
            }
            scheduler_.on_network_state_update(view);
        }

        DispatchSnapshot snapshot;
        snapshot.timestamp_us = now_us;
        snapshot.drained_event_count = drained;

        std::vector<ReadyTaskRef> deferred_pinned;
        while (cpu.has_idle_core() && scheduler_.has_ready_tasks()) {
            const auto maybe_task = scheduler_.select_next_task(now_us);
            if (!maybe_task.has_value()) {
                break;
            }
            const ReadyTaskRef ref = *maybe_task;
            if (aborted_job_set.find(ref.job_id) != aborted_job_set.end()) {
                continue;
            }
            const DAG& dag = dags_.at(ref.job_id);
            const Task& task = dag.task(ref.task_id);

            CoreId core_id = 0;
            if (task.pinned_core.has_value()) {
                if (!cpu.is_core_idle(*task.pinned_core)) {
                    deferred_pinned.push_back(ref);
                    continue;
                }
                core_id = *task.pinned_core;
            } else {
                std::vector<CoreId> idle_cores;
                idle_cores.reserve(num_cores_);
                std::optional<CoreId> fastest_core;
                for (CoreId c = 0; c < num_cores_; ++c) {
                    if (!cpu.is_core_idle(c)) {
                        continue;
                    }
                    idle_cores.push_back(c);
                    if (!fastest_core.has_value() ||
                        core_speeds_pct_[c] > core_speeds_pct_[*fastest_core]) {
                        fastest_core = c;
                    }
                }
                if (idle_cores.empty()) {
                    deferred_pinned.push_back(ref);
                    break;
                }
                const auto chosen_core =
                    scheduler_.select_core(ref, idle_cores, core_speeds_pct_, now_us);
                if (chosen_core.has_value() && *chosen_core < num_cores_ &&
                    cpu.is_core_idle(*chosen_core)) {
                    core_id = *chosen_core;
                } else {
                    core_id = *fastest_core;
                }
            }
            const auto key = std::make_pair(ref.job_id, ref.task_id);
            const TimeUs exec_time = scale_exec_for_core(remaining_exec_us.at(key), core_id);
            ++cpu_decisions;
            const TimeUs finish_us = checked_add_time(
                now_us, exec_time,
                "finish time for job " + std::to_string(ref.job_id) + ", task " +
                    std::to_string(ref.task_id));

            TaskRecord& rec = result.task_records.at(key);
            if (rec.state != TaskState::Ready) {
                throw std::logic_error("Selected task is not in Ready state.");
            }

            cpu.assign(core_id, ref.job_id, ref.task_id, now_us, finish_us);
            running_on_core[core_id] = ref;
            work_start_on_core[core_id] = now_us;
            rec.state = TaskState::Running;
            rec.start_us = now_us;
            rec.core_id = core_id;

            eq.push(Event{finish_us, EventType::TaskComplete, ref.job_id, ref.task_id,
                          0, core_id, 0, 0, task_generation.at(key)});
            snapshot.dispatched_tasks.emplace_back(ref.job_id, ref.task_id);
        }
        for (const ReadyTaskRef& def : deferred_pinned) {
            scheduler_.on_task_ready(def);
        }

        // Preemptive CPU replacement pass (only when all eligible cores are busy).
        if (exec_mode_ == ExecMode::Preemptive) {
            std::vector<ReadyTaskRef> unpreemptable;
            while (scheduler_.has_ready_tasks()) {
                const auto maybe_cand = scheduler_.select_next_task(now_us);
                if (!maybe_cand.has_value()) {
                    break;
                }
                const ReadyTaskRef cand = *maybe_cand;
                const Task& cand_task = dags_.at(cand.job_id).task(cand.task_id);

                std::optional<CoreId> victim_core;
                for (CoreId c = 0; c < num_cores_; ++c) {
                    if (cand_task.pinned_core.has_value() && c != *cand_task.pinned_core) {
                        continue;
                    }
                    if (!running_on_core[c].has_value()) {
                        continue;
                    }
                    const ReadyTaskRef& vref = *running_on_core[c];
                    if (now_us <= work_start_on_core[c]) {
                        continue;  // Still starting or inside context-switch window.
                    }
                    if (!scheduler_.is_higher_priority(cand, vref)) {
                        continue;
                    }
                    if (!victim_core.has_value() ||
                        scheduler_.is_higher_priority(*running_on_core[*victim_core], vref)) {
                        victim_core = c;
                    }
                }

                if (!victim_core.has_value()) {
                    unpreemptable.push_back(cand);
                    if (!cand_task.pinned_core.has_value()) {
                        break;
                    }
                    continue;
                }

                const CoreId vc = *victim_core;
                const ReadyTaskRef vref = *running_on_core[vc];
                const auto vkey = std::make_pair(vref.job_id, vref.task_id);
                TaskRecord& vrec = result.task_records.at(vkey);
                const TimeUs elapsed = now_us - work_start_on_core[vc];
                const std::uint32_t sp = core_speeds_pct_[vc];
                const TimeUs completed_nominal =
                    (sp == 100u)
                        ? elapsed
                        : static_cast<TimeUs>(
                              (static_cast<std::uint64_t>(elapsed) *
                               static_cast<std::uint64_t>(sp)) /
                              100ULL);

                cpu.preempt(vc, vref.job_id, vref.task_id, now_us);
                running_on_core[vc] = std::nullopt;
                remaining_exec_us[vkey] =
                    std::max<TimeUs>(1, remaining_exec_us.at(vkey) - completed_nominal);
                ++task_generation[vkey];
                vrec.state = TaskState::Ready;
                scheduler_.on_task_ready(vref);
                ++cpu_preemptions;

                const auto ckey = std::make_pair(cand.job_id, cand.task_id);
                const TimeUs c_rem = scale_exec_for_core(remaining_exec_us.at(ckey), vc);
                const TimeUs c_work_start = checked_add_time(
                    now_us, context_switch_us_,
                    "context-switch start for job " + std::to_string(cand.job_id) +
                        ", task " + std::to_string(cand.task_id));
                const TimeUs c_finish = checked_add_time(
                    c_work_start, c_rem,
                    "preempt finish time for job " + std::to_string(cand.job_id) +
                        ", task " + std::to_string(cand.task_id));
                total_ctx_switch = checked_add_time(
                    total_ctx_switch, context_switch_us_, "total context switch");
                TaskRecord& crec = result.task_records.at(ckey);
                cpu.assign(vc, cand.job_id, cand.task_id, now_us, c_finish);
                running_on_core[vc] = cand;
                work_start_on_core[vc] = c_work_start;
                crec.state = TaskState::Running;
                crec.start_us = c_work_start;
                crec.core_id = vc;
                ++cpu_decisions;
                eq.push(Event{c_finish, EventType::TaskComplete, cand.job_id, cand.task_id,
                              0, vc, 0, 0, task_generation.at(ckey)});
                snapshot.dispatched_tasks.emplace_back(cand.job_id, cand.task_id);
            }
            for (const ReadyTaskRef& u : unpreemptable) {
                scheduler_.on_task_ready(u);
            }
        }

        if (network_enabled_) {
            while (net->has_idle_channel() && net_scheduler_->has_ready_messages()) {
                const auto maybe_ch = net->find_idle_channel();
                const auto maybe_msg = net_scheduler_->select_next_message(now_us);
                if (!maybe_ch.has_value() || !maybe_msg.has_value()) {
                    break;
                }
                const ReadyMessageRef mref = *maybe_msg;
                if (aborted_job_set.find(mref.job_id) != aborted_job_set.end()) {
                    continue;
                }
                ++net_decisions;
                const ChannelId ch_id = *maybe_ch;
                const MessageKey mkey{mref.job_id, mref.src_task_id, mref.dst_task_id};
                MessageRecord& mrec = result.message_records.at(mkey);
                if (mrec.pruned) {
                    throw std::logic_error("Pruned message dispatched to network channel.");
                }

                const TimeUs t_ser = compute_serialization_time_us(
                    mref.size_bits, network_bandwidth_bps_);
                const TimeUs ser_end = checked_add_time(
                    now_us, t_ser,
                    "serialization end for job " + std::to_string(mref.job_id) +
                        ", edge " + std::to_string(mref.src_task_id) + "->" +
                        std::to_string(mref.dst_task_id));
                const TimeUs delivery = checked_add_time(
                    ser_end, mref.prop_latency_us,
                    "message delivery for job " + std::to_string(mref.job_id) +
                        ", edge " + std::to_string(mref.src_task_id) + "->" +
                        std::to_string(mref.dst_task_id));

                net->assign(ch_id, mref.job_id, mref.src_task_id, mref.dst_task_id,
                            now_us, ser_end, delivery, mref.size_bits);

                mrec.serialization_time_us = t_ser;
                mrec.tx_start_us = now_us;
                mrec.ser_end_us = ser_end;
                mrec.queue_wait_us = now_us - mref.ready_time_us;
                mrec.channel_id = ch_id;

                eq.push(Event{ser_end, EventType::MsgChannelFree, mref.job_id,
                              mref.src_task_id, mref.dst_task_id, 0, ch_id, 0, 0});
                eq.push(Event{delivery, EventType::MsgDelivered, mref.job_id,
                              mref.src_task_id, mref.dst_task_id, 0, ch_id, 0, 0});
                snapshot.dispatched_messages.push_back(mkey);
            }
        }

        if (!snapshot.dispatched_tasks.empty() || !snapshot.dispatched_messages.empty()) {
            result.dispatch_snapshots.push_back(std::move(snapshot));
        }
    }

    // Post-run correctness invariants: every task must end Completed or Pruned.
    result.all_tasks_completed = true;
    for (const auto& kv : result.task_records) {
        if (kv.second.state != TaskState::Completed &&
            kv.second.state != TaskState::Pruned) {
            result.all_tasks_completed = false;
            break;
        }
    }
    result.no_cpu_overlaps = cpu.verify_no_overlaps();
    result.cpu_history = cpu.history();

    if (network_enabled_) {
        result.no_network_overlaps = net->verify_no_overlaps();
        result.network_history = net->history();

        NetworkMetrics nm;
        nm.total_messages = result.message_records.size();
        nm.network_busy_time_us = net->total_busy_time_us();
        long double wait_sum = 0.0L;
        for (const auto& kv : result.message_records) {
            const MessageRecord& mrec = kv.second;
            if (mrec.pruned) {
                ++nm.pruned_messages;
            } else if (mrec.local_transfer && mrec.delivered) {
                ++nm.local_transfers;
            } else if (!mrec.bypassed_channel && mrec.delivered) {
                ++nm.channel_transmitted_messages;
                if (mrec.size_bits >
                    std::numeric_limits<Bits>::max() - nm.total_transmitted_bits) {
                    throw std::overflow_error("Total transmitted bits overflow.");
                }
                nm.total_transmitted_bits += mrec.size_bits;
                wait_sum += static_cast<long double>(mrec.queue_wait_us);
            }
        }
        if (nm.channel_transmitted_messages > 0) {
            nm.mean_queue_wait_us =
                static_cast<double>(wait_sum /
                                    static_cast<long double>(nm.channel_transmitted_messages));
        }
        if (result.makespan_us > 0 && num_channels_ > 0) {
            const long double capacity =
                static_cast<long double>(num_channels_) *
                static_cast<long double>(result.makespan_us);
            nm.network_utilization =
                static_cast<double>(static_cast<long double>(nm.network_busy_time_us) /
                                    capacity);
        }
        result.network_metrics = nm;
    }

    // Aggregate job-level deadline and tardiness metrics.
    SimulationMetrics metrics;
    metrics.total_jobs = result.job_records.size();
    long double tardiness_sum = 0.0L;
    long double weight_sum = 0.0L;
    long double weighted_miss_sum = 0.0L;
    long double weighted_tard_sum = 0.0L;
    std::vector<TimeUs> completed_tardiness;
    completed_tardiness.reserve(metrics.total_jobs);
    for (const auto& kv : result.job_records) {
        const JobRecord& jrec = kv.second;
        if (jrec.completed) {
            ++metrics.completed_jobs;
            completed_tardiness.push_back(jrec.tardiness_us);
            tardiness_sum += static_cast<long double>(jrec.tardiness_us);
            const long double w = static_cast<long double>(jrec.weight);
            weight_sum += w;
            weighted_tard_sum += w * static_cast<long double>(jrec.tardiness_us);
            if (jrec.tardiness_us > metrics.max_observed_tardiness_us) {
                metrics.max_observed_tardiness_us = jrec.tardiness_us;
            }
            if (jrec.missed_deadline) {
                ++metrics.deadline_misses;
                weighted_miss_sum += w;
            }
            if (jrec.aborted) {
                ++metrics.aborted_jobs;
            }
        }
    }
    if (!completed_tardiness.empty()) {
        std::sort(completed_tardiness.begin(), completed_tardiness.end());
        const std::size_t n = completed_tardiness.size();
        const std::size_t idx95 = std::min(n - 1, (95 * n + 99) / 100 - 1);
        const std::size_t idx99 = std::min(n - 1, (99 * n + 99) / 100 - 1);
        metrics.p95_tardiness_us = completed_tardiness[idx95];
        metrics.p99_tardiness_us = completed_tardiness[idx99];
    }
    if (metrics.total_jobs > 0) {
        metrics.deadline_miss_ratio =
            static_cast<double>(metrics.deadline_misses) /
            static_cast<double>(metrics.total_jobs);
    }
    if (metrics.completed_jobs > 0) {
        metrics.mean_tardiness_us =
            static_cast<double>(tardiness_sum /
                                static_cast<long double>(metrics.completed_jobs));
    }
    if (weight_sum > 0.0L) {
        metrics.weighted_deadline_miss_ratio =
            static_cast<double>(weighted_miss_sum / weight_sum);
        metrics.weighted_mean_tardiness_us =
            static_cast<double>(weighted_tard_sum / weight_sum);
    }
    metrics.cpu_schedule_decisions = cpu_decisions;
    metrics.net_schedule_decisions = net_decisions;
    metrics.branch_recomputes = branch_recomputes;
    metrics.cpu_preemptions = cpu_preemptions;
    metrics.total_context_switch_us = total_ctx_switch;

    // Normalized energy accounting (post-run, zero impact on integer timestamps):
    // Active CPU power P(s) = (s / 100)^3 per us; idle CPU leakage = 0.05 per us.
    // Network active serialization power = 0.5 per occupied channel-us.
    std::vector<TimeUs> core_busy_us(num_cores_, 0);
    double active_cpu_energy = 0.0;
    for (const ExecutionInterval& iv : result.cpu_history) {
        const TimeUs dur = iv.end_us - iv.start_us;
        if (dur <= 0) {
            continue;
        }
        core_busy_us[iv.core_id] += dur;
        const double ratio = static_cast<double>(core_speeds_pct_[iv.core_id]) / 100.0;
        active_cpu_energy += static_cast<double>(dur) * (ratio * ratio * ratio);
    }
    double idle_cpu_energy = 0.0;
    for (CoreId c = 0; c < num_cores_; ++c) {
        const TimeUs idle_us =
            (result.makespan_us > core_busy_us[c]) ? (result.makespan_us - core_busy_us[c]) : 0;
        idle_cpu_energy += 0.05 * static_cast<double>(idle_us);
    }
    metrics.cpu_energy_units = active_cpu_energy + idle_cpu_energy;
    metrics.net_energy_units =
        network_enabled_ ? (0.5 * static_cast<double>(result.network_metrics.network_busy_time_us))
                         : 0.0;
    metrics.total_energy_units = metrics.cpu_energy_units + metrics.net_energy_units;

    result.metrics = metrics;

    return result;
}

}  // namespace sim
