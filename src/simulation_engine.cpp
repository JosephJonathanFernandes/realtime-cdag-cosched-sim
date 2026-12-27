#include "sim/simulation_engine.hpp"

#include <algorithm>
#include <limits>
#include <memory>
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

}  // namespace

SimulationEngine::SimulationEngine(std::uint32_t num_cores, ICPUScheduler& scheduler)
    : num_cores_(num_cores), scheduler_(scheduler) {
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
      net_scheduler_(&net_scheduler) {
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

void SimulationEngine::add_dag(const DAG& dag) {
    const ValidationResult vr = dag.validate();
    if (!vr.ok) {
        throw std::invalid_argument("Cannot add invalid DAG (job " +
                                    std::to_string(dag.job_id()) + "): " + vr.error);
    }
    if (dags_.find(dag.job_id()) != dags_.end()) {
        throw std::invalid_argument("Duplicate job_id: " + std::to_string(dag.job_id()));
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

SimulationResult SimulationEngine::run() {
    SimulationResult result;
    CPUResourceManager cpu(num_cores_);
    std::unique_ptr<NetworkResourceManager> net;
    EventQueue eq;
    scheduler_.reset();

    if (network_enabled_) {
        net = std::make_unique<NetworkResourceManager>(num_channels_,
                                                       network_bandwidth_bps_);
        net_scheduler_->reset();
    }

    std::map<std::pair<JobId, TaskId>, std::size_t> remaining_deps;
    std::map<JobId, std::size_t> remaining_job_tasks;
    std::uint64_t next_task_enqueue_seq = 0;
    std::uint64_t next_msg_enqueue_seq = 0;

    // Initialize task/job/message records, dependency counts, and JobRelease events.
    for (const auto& kv : dags_) {
        const JobId job_id = kv.first;
        const DAG& dag = kv.second;
        result.job_records[job_id] = JobRecord{
            job_id,
            dag.release_time_us(),
            dag.relative_deadline_us(),
            dag.absolute_deadline_us(),
            0,
            0,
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
        }
        if (network_enabled_) {
            for (const Edge& e : dag.edges()) {
                const MessageKey mkey{job_id, e.src, e.dst};
                result.message_records[mkey] = MessageRecord{
                    job_id, e.src, e.dst, e.message_size_bits, e.prop_latency_us,
                    0, 0, 0, 0, 0, 0, 0, false, false
                };
            }
        }
        eq.push(Event{dag.release_time_us(), EventType::JobRelease, job_id, 0, 0, 0, 0, 0});
    }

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
            ReadyTaskRef{job_id, task_id, job_deadline, now_us, next_task_enqueue_seq++});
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
                    mark_ready(ev.job_id, tid, now_us);
                }
            } else if (ev.type == EventType::TaskComplete) {
                cpu.release(ev.core_id, ev.job_id, ev.task_id, now_us);
                const auto key = std::make_pair(ev.job_id, ev.task_id);
                TaskRecord& rec = result.task_records.at(key);
                if (rec.state != TaskState::Running) {
                    throw std::logic_error("Completing task that is not Running.");
                }
                rec.state = TaskState::Completed;
                rec.finish_us = now_us;
                result.makespan_us = std::max(result.makespan_us, now_us);

                // Completion-time deadline accounting: jobs continue running after a
                // deadline miss, so F_k = max(finish_us) is known when the final task
                // of job k completes. F_k <= d_k is on-time; F_k > d_k is a miss.
                JobRecord& jrec = result.job_records.at(ev.job_id);
                jrec.completion_time_us = std::max(jrec.completion_time_us, now_us);
                if (remaining_job_tasks.at(ev.job_id) == 0) {
                    throw std::logic_error("Job task counter underflow.");
                }
                if (--remaining_job_tasks[ev.job_id] == 0) {
                    jrec.completed = true;
                    if (jrec.completion_time_us > jrec.absolute_deadline_us) {
                        jrec.missed_deadline = true;
                        jrec.tardiness_us =
                            jrec.completion_time_us - jrec.absolute_deadline_us;
                    } else {
                        jrec.missed_deadline = false;
                        jrec.tardiness_us = 0;
                    }
                }

                const DAG& dag = dags_.at(ev.job_id);
                if (!network_enabled_) {
                    std::vector<TaskId> succs = dag.successors(ev.task_id);
                    std::sort(succs.begin(), succs.end());
                    for (TaskId dst : succs) {
                        const auto dst_key = std::make_pair(ev.job_id, dst);
                        if (remaining_deps.at(dst_key) == 0) {
                            throw std::logic_error("Dependency count underflow.");
                        }
                        if (--remaining_deps[dst_key] == 0) {
                            mark_ready(ev.job_id, dst, now_us);
                        }
                    }
                } else {
                    std::vector<Edge> out = dag.outgoing_edges(ev.task_id);
                    std::sort(out.begin(), out.end(),
                              [](const Edge& a, const Edge& b) { return a.dst < b.dst; });
                    for (const Edge& e : out) {
                        const MessageKey mkey{ev.job_id, e.src, e.dst};
                        MessageRecord& mrec = result.message_records.at(mkey);
                        mrec.ready_time_us = now_us;

                        if (e.message_size_bits == 0) {
                            // Zero-size message: zero serialization occupancy, bypasses
                            // the network channel. If L == 0, delivered at now_us and
                            // drained in the same Phase 1 loop before dispatch.
                            mrec.bypassed_channel = true;
                            mrec.serialization_time_us = 0;
                            mrec.tx_start_us = now_us;
                            mrec.ser_end_us = now_us;
                            mrec.queue_wait_us = 0;
                            const TimeUs deliver_at = checked_add_time(
                                now_us, e.prop_latency_us,
                                "zero-size message delivery for job " +
                                    std::to_string(ev.job_id) + ", edge " +
                                    std::to_string(e.src) + "->" + std::to_string(e.dst));
                            eq.push(Event{deliver_at, EventType::MsgDelivered, ev.job_id,
                                          e.src, e.dst, 0, 0, 0});
                        } else {
                            net_scheduler_->on_message_ready(ReadyMessageRef{
                                ev.job_id, e.src, e.dst, e.message_size_bits,
                                e.prop_latency_us, now_us, next_msg_enqueue_seq++});
                        }
                    }
                }
            } else if (ev.type == EventType::MsgChannelFree) {
                if (!net) {
                    throw std::logic_error("MsgChannelFree event in CPU-only mode.");
                }
                net->release(ev.channel_id, ev.job_id, ev.task_id, ev.dst_task_id, now_us);
            } else if (ev.type == EventType::MsgDelivered) {
                if (!network_enabled_) {
                    throw std::logic_error("MsgDelivered event in CPU-only mode.");
                }
                const MessageKey mkey{ev.job_id, ev.task_id, ev.dst_task_id};
                MessageRecord& mrec = result.message_records.at(mkey);
                if (mrec.delivered) {
                    throw std::logic_error("Duplicate message delivery for job " +
                                           std::to_string(ev.job_id) + ", edge " +
                                           std::to_string(ev.task_id) + "->" +
                                           std::to_string(ev.dst_task_id) + ".");
                }
                mrec.delivered = true;
                mrec.delivery_us = now_us;

                const auto dst_key = std::make_pair(ev.job_id, ev.dst_task_id);
                if (remaining_deps.at(dst_key) == 0) {
                    throw std::logic_error("Dependency count underflow on message delivery.");
                }
                if (--remaining_deps[dst_key] == 0) {
                    mark_ready(ev.job_id, ev.dst_task_id, now_us);
                }
            }
        }

        // Phase 2: Dispatch ready CPU tasks and ready network messages.
        DispatchSnapshot snapshot;
        snapshot.timestamp_us = now_us;
        snapshot.drained_event_count = drained;

        while (cpu.has_idle_core() && scheduler_.has_ready_tasks()) {
            const auto maybe_core = cpu.find_idle_core();
            const auto maybe_task = scheduler_.select_next_task(now_us);
            if (!maybe_core.has_value() || !maybe_task.has_value()) {
                break;
            }
            const CoreId core_id = *maybe_core;
            const ReadyTaskRef ref = *maybe_task;
            const DAG& dag = dags_.at(ref.job_id);
            const TimeUs exec_time = dag.task(ref.task_id).exec_time_us;
            const TimeUs finish_us = checked_add_time(
                now_us, exec_time,
                "finish time for job " + std::to_string(ref.job_id) + ", task " +
                    std::to_string(ref.task_id));

            const auto key = std::make_pair(ref.job_id, ref.task_id);
            TaskRecord& rec = result.task_records.at(key);
            if (rec.state != TaskState::Ready) {
                throw std::logic_error("Selected task is not in Ready state.");
            }

            cpu.assign(core_id, ref.job_id, ref.task_id, now_us, finish_us);
            rec.state = TaskState::Running;
            rec.start_us = now_us;
            rec.core_id = core_id;

            eq.push(Event{finish_us, EventType::TaskComplete, ref.job_id, ref.task_id,
                          0, core_id, 0, 0});
            snapshot.dispatched_tasks.emplace_back(ref.job_id, ref.task_id);
        }

        if (network_enabled_) {
            while (net->has_idle_channel() && net_scheduler_->has_ready_messages()) {
                const auto maybe_ch = net->find_idle_channel();
                const auto maybe_msg = net_scheduler_->select_next_message(now_us);
                if (!maybe_ch.has_value() || !maybe_msg.has_value()) {
                    break;
                }
                const ChannelId ch_id = *maybe_ch;
                const ReadyMessageRef mref = *maybe_msg;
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

                const MessageKey mkey{mref.job_id, mref.src_task_id, mref.dst_task_id};
                MessageRecord& mrec = result.message_records.at(mkey);
                mrec.serialization_time_us = t_ser;
                mrec.tx_start_us = now_us;
                mrec.ser_end_us = ser_end;
                mrec.queue_wait_us = now_us - mref.ready_time_us;
                mrec.channel_id = ch_id;

                eq.push(Event{ser_end, EventType::MsgChannelFree, mref.job_id,
                              mref.src_task_id, mref.dst_task_id, 0, ch_id, 0});
                eq.push(Event{delivery, EventType::MsgDelivered, mref.job_id,
                              mref.src_task_id, mref.dst_task_id, 0, ch_id, 0});
                snapshot.dispatched_messages.push_back(mkey);
            }
        }

        if (!snapshot.dispatched_tasks.empty() || !snapshot.dispatched_messages.empty()) {
            result.dispatch_snapshots.push_back(std::move(snapshot));
        }
    }

    // Post-run correctness invariants.
    result.all_tasks_completed = true;
    for (const auto& kv : result.task_records) {
        if (kv.second.state != TaskState::Completed) {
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
            if (!mrec.bypassed_channel && mrec.delivered) {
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
    for (const auto& kv : result.job_records) {
        const JobRecord& jrec = kv.second;
        if (jrec.completed) {
            ++metrics.completed_jobs;
            tardiness_sum += static_cast<long double>(jrec.tardiness_us);
            if (jrec.tardiness_us > metrics.max_observed_tardiness_us) {
                metrics.max_observed_tardiness_us = jrec.tardiness_us;
            }
            if (jrec.missed_deadline) {
                ++metrics.deadline_misses;
            }
        }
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
    result.metrics = metrics;

    return result;
}

}  // namespace sim
