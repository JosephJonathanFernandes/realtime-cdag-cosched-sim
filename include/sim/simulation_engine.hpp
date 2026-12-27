#pragma once

#include <cstdint>
#include <map>
#include <utility>
#include <vector>

#include "sim/cpu_manager.hpp"
#include "sim/cpu_scheduler.hpp"
#include "sim/dag.hpp"
#include "sim/event.hpp"
#include "sim/types.hpp"

namespace sim {

struct TaskRecord {
    JobId job_id = 0;
    TaskId task_id = 0;
    TimeUs ready_time_us = 0;
    TimeUs start_us = 0;
    TimeUs finish_us = 0;
    CoreId core_id = 0;
    TaskState state = TaskState::Pending;
};

struct DispatchSnapshot {
    TimeUs timestamp_us = 0;
    std::size_t drained_event_count = 0;
    std::vector<std::pair<JobId, TaskId>> dispatched_tasks;
};

struct SimulationResult {
    std::map<std::pair<JobId, TaskId>, TaskRecord> task_records;
    std::vector<ExecutionInterval> cpu_history;
    std::vector<DispatchSnapshot> dispatch_snapshots;
    std::vector<Event> processed_events;
    TimeUs makespan_us = 0;
    bool all_tasks_completed = false;
    bool no_cpu_overlaps = false;
};

class SimulationEngine {
public:
    SimulationEngine(std::uint32_t num_cores, ICPUScheduler& scheduler);

    // Validates and registers a DAG job. Throws std::invalid_argument if DAG is
    // invalid or job_id is already registered.
    void add_dag(const DAG& dag);

    // Runs discrete-event simulation with Two-Phase same-timestamp draining.
    SimulationResult run();

private:
    std::uint32_t num_cores_ = 0;
    ICPUScheduler& scheduler_;
    std::map<JobId, DAG> dags_;
};

}  // namespace sim
