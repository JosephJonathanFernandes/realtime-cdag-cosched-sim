#include "sim/simulation_engine.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>

namespace sim {

SimulationEngine::SimulationEngine(std::uint32_t num_cores, ICPUScheduler& scheduler)
    : num_cores_(num_cores), scheduler_(scheduler) {
    if (num_cores_ == 0) {
        throw std::invalid_argument("SimulationEngine requires at least 1 CPU core.");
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
    dags_.emplace(dag.job_id(), dag);
}

SimulationResult SimulationEngine::run() {
    SimulationResult result;
    CPUResourceManager cpu(num_cores_);
    EventQueue eq;
    scheduler_.reset();

    std::map<std::pair<JobId, TaskId>, std::size_t> remaining_deps;
    std::uint64_t next_enqueue_seq = 0;

    // Initialize task records, dependency counts, and JobRelease events.
    for (const auto& kv : dags_) {
        const JobId job_id = kv.first;
        const DAG& dag = kv.second;
        for (const Task& t : dag.tasks()) {
            const auto key = std::make_pair(job_id, t.id);
            result.task_records[key] = TaskRecord{
                job_id, t.id, 0, 0, 0, 0, TaskState::Pending
            };
            remaining_deps[key] = dag.in_degree(t.id);
        }
        eq.push(Event{dag.release_time_us(), EventType::JobRelease, job_id, 0, 0, 0});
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
        scheduler_.on_task_ready(ReadyTaskRef{job_id, task_id, now_us, next_enqueue_seq++});
    };

    // Two-Phase Timestamp Drain:
    // Phase 1 drains all state-transition events at timestamp `now_us` in strict
    // (timestamp, type, job_id, task_id, seq_id) order before any dispatch.
    // Phase 2 dispatches ready tasks onto idle cores once state at `now_us` settles.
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
                cpu.release(ev.core_id, now_us);
                const auto key = std::make_pair(ev.job_id, ev.task_id);
                TaskRecord& rec = result.task_records.at(key);
                if (rec.state != TaskState::Running) {
                    throw std::logic_error("Completing task that is not Running.");
                }
                rec.state = TaskState::Completed;
                rec.finish_us = now_us;
                result.makespan_us = std::max(result.makespan_us, now_us);

                const DAG& dag = dags_.at(ev.job_id);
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
            }
        }

        // Phase 2: Dispatch ready tasks onto idle CPU cores.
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
            const TimeUs finish_us = now_us + exec_time;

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
                          core_id, 0});
            snapshot.dispatched_tasks.emplace_back(ref.job_id, ref.task_id);
        }

        if (!snapshot.dispatched_tasks.empty()) {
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

    return result;
}

}  // namespace sim
