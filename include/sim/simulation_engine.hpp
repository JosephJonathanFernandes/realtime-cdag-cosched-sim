#pragma once

#include <cstdint>
#include <map>
#include <utility>
#include <vector>

#include "sim/branch_manager.hpp"
#include "sim/cpu_manager.hpp"
#include "sim/cpu_scheduler.hpp"
#include "sim/dag.hpp"
#include "sim/event.hpp"
#include "sim/network_manager.hpp"
#include "sim/network_scheduler.hpp"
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

struct MessageKey {
    JobId job_id = 0;
    TaskId src_task_id = 0;
    TaskId dst_task_id = 0;

    bool operator<(const MessageKey& other) const {
        if (job_id != other.job_id) {
            return job_id < other.job_id;
        }
        if (src_task_id != other.src_task_id) {
            return src_task_id < other.src_task_id;
        }
        return dst_task_id < other.dst_task_id;
    }
};

struct MessageRecord {
    JobId job_id = 0;
    TaskId src_task_id = 0;
    TaskId dst_task_id = 0;
    Bits size_bits = 0;
    TimeUs prop_latency_us = 0;
    TimeUs serialization_time_us = 0;
    TimeUs ready_time_us = 0;
    TimeUs tx_start_us = 0;
    TimeUs ser_end_us = 0;
    TimeUs delivery_us = 0;
    TimeUs queue_wait_us = 0;
    ChannelId channel_id = 0;
    bool bypassed_channel = false;
    bool local_transfer = false;
    bool delivered = false;
    bool pruned = false;
};

struct NetworkMetrics {
    std::size_t total_messages = 0;
    std::size_t channel_transmitted_messages = 0;
    std::size_t local_transfers = 0;
    std::size_t pruned_messages = 0;
    Bits total_transmitted_bits = 0;
    TimeUs network_busy_time_us = 0;
    double network_utilization = 0.0;
    double mean_queue_wait_us = 0.0;
};

struct BranchResolutionRecord {
    JobId job_id = 0;
    TaskId branch_task_id = 0;
    BranchOutcome outcome = 0;
    TimeUs resolved_at_us = 0;
    std::size_t pruned_tasks = 0;
    std::size_t pruned_edges = 0;
};

struct DispatchSnapshot {
    TimeUs timestamp_us = 0;
    std::size_t drained_event_count = 0;
    std::vector<std::pair<JobId, TaskId>> dispatched_tasks;
    std::vector<MessageKey> dispatched_messages;
};

struct JobRecord {
    JobId job_id = 0;
    TimeUs release_time_us = 0;
    TimeUs relative_deadline_us = 0;
    TimeUs absolute_deadline_us = 0;
    TimeUs completion_time_us = 0;
    TimeUs tardiness_us = 0;
    std::size_t active_tasks = 0;
    std::size_t pruned_tasks = 0;
    std::uint32_t weight = 1;
    bool completed = false;
    bool missed_deadline = false;
    bool aborted = false;
};

// Aggregate empirical metrics from a simulation run.
// Note: max_observed_tardiness_us is strictly the maximum observed tardiness in
// the simulated workload, NOT a formal mathematical worst-case bound.
struct SimulationMetrics {
    std::size_t total_jobs = 0;
    std::size_t completed_jobs = 0;
    std::size_t deadline_misses = 0;
    std::size_t aborted_jobs = 0;
    double deadline_miss_ratio = 0.0;
    double mean_tardiness_us = 0.0;
    double weighted_deadline_miss_ratio = 0.0;
    double weighted_mean_tardiness_us = 0.0;
    TimeUs max_observed_tardiness_us = 0;
    TimeUs p95_tardiness_us = 0;
    TimeUs p99_tardiness_us = 0;
    std::size_t cpu_schedule_decisions = 0;
    std::size_t net_schedule_decisions = 0;
    std::size_t branch_recomputes = 0;
    std::size_t cpu_preemptions = 0;
    TimeUs total_context_switch_us = 0;
    // Normalized dynamic + idle energy units (P_cpu(s) = (s/100)^3 active + 0.05 idle;
    // P_net = 0.5 per active channel serialization us).
    double cpu_energy_units = 0.0;
    double net_energy_units = 0.0;
    double total_energy_units = 0.0;
};

struct SimulationResult {
    std::map<std::pair<JobId, TaskId>, TaskRecord> task_records;
    std::map<JobId, JobRecord> job_records;
    std::map<MessageKey, MessageRecord> message_records;
    SimulationMetrics metrics;
    NetworkMetrics network_metrics;
    std::vector<ExecutionInterval> cpu_history;
    std::vector<TransmissionInterval> network_history;
    std::vector<BranchResolutionRecord> branch_resolutions;
    std::vector<DispatchSnapshot> dispatch_snapshots;
    std::vector<Event> processed_events;
    TimeUs makespan_us = 0;
    bool all_tasks_completed = false;
    bool no_cpu_overlaps = false;
    bool no_network_overlaps = true;
};

class SimulationEngine {
public:
    // CPU-only mode (M1/M2 compatible). Rejects DAGs with non-zero message size
    // or propagation latency in add_dag().
    SimulationEngine(std::uint32_t num_cores, ICPUScheduler& scheduler);

    // Network-enabled mode (M3). Validates num_cores >= 1, num_channels >= 1,
    // and network_bandwidth_bps > 0.
    SimulationEngine(std::uint32_t num_cores, ICPUScheduler& scheduler,
                     BitsPerSec network_bandwidth_bps,
                     INetworkScheduler& net_scheduler,
                     std::uint32_t num_channels = 1);

    // Selects AlwaysNetwork (default) or LocalityAware (zero-cost same-core pinned edges).
    void set_comm_mode(CommMode mode) { comm_mode_ = mode; }
    CommMode comm_mode() const { return comm_mode_; }

    // Selects NonPreemptive (default) or Preemptive CPU execution.
    void set_exec_mode(ExecMode mode) { exec_mode_ = mode; }
    ExecMode exec_mode() const { return exec_mode_; }

    // Configures context-switch overhead charged on each preemption (>= 0 us).
    void set_context_switch_us(TimeUs overhead_us);
    TimeUs context_switch_us() const { return context_switch_us_; }

    // Selects ContinueOnMiss (default) or AbortOnMiss (aborts unfinished jobs at d_k).
    void set_deadline_policy(DeadlinePolicy policy) { deadline_policy_ = policy; }
    DeadlinePolicy deadline_policy() const { return deadline_policy_; }

    // Configures per-hop switch traversal delay (>= 0 us) for edges with hop_count > 1.
    void set_per_hop_switch_delay_us(TimeUs delay_us);
    TimeUs per_hop_switch_delay_us() const { return per_hop_switch_delay_us_; }

    // Configures per-core relative speed percentages (100 = nominal speed).
    // Requires speeds_pct.size() == num_cores and every entry > 0.
    // Heterogeneous speeds (any entry != 100) are supported in NonPreemptive mode.
    void set_core_speeds(const std::vector<std::uint32_t>& speeds_pct);
    const std::vector<std::uint32_t>& core_speeds() const { return core_speeds_pct_; }

    // Validates and registers an unconditional DAG job. Throws std::invalid_argument
    // if DAG is invalid, contains branch nodes (use the 2-arg overload), job_id is
    // already registered, or CPU-only mode receives a DAG with network cost.
    void add_dag(const DAG& dag);

    // Validates and registers a conditional DAG job with pre-sampled branch outcomes.
    void add_dag(const DAG& dag, const BranchOutcomeMap& branch_outcomes);

    // Runs discrete-event simulation with Two-Phase same-timestamp draining.
    SimulationResult run();

private:
    std::uint32_t num_cores_ = 0;
    ICPUScheduler& scheduler_;
    bool network_enabled_ = false;
    BitsPerSec network_bandwidth_bps_ = 0;
    std::uint32_t num_channels_ = 0;
    INetworkScheduler* net_scheduler_ = nullptr;
    CommMode comm_mode_ = CommMode::AlwaysNetwork;
    ExecMode exec_mode_ = ExecMode::NonPreemptive;
    TimeUs context_switch_us_ = 0;
    TimeUs per_hop_switch_delay_us_ = 0;
    DeadlinePolicy deadline_policy_ = DeadlinePolicy::ContinueOnMiss;
    std::vector<std::uint32_t> core_speeds_pct_;
    ConditionalBranchManager branch_mgr_;
    std::map<JobId, DAG> dags_;
};

}  // namespace sim
