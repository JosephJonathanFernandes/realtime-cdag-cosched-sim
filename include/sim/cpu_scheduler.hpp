#pragma once

#include <cstdint>
#include <deque>
#include <optional>
#include <set>
#include <utility>
#include <vector>

#include "sim/types.hpp"

namespace sim {

class DAG;

struct ReadyTaskRef {
    JobId job_id = 0;
    TaskId task_id = 0;
    TimeUs job_deadline_us = 0;
    TimeUs ready_time_us = 0;
    std::uint64_t enqueue_seq = 0;
    std::uint32_t job_weight = 1;
};

struct QueuedMessageInfo {
    JobId job_id = 0;
    TaskId src_task_id = 0;
    TaskId dst_task_id = 0;
    TimeUs ser_time_us = 0;
};

struct NetworkBacklogView {
    TimeUs channel_residual_us = 0;
    std::uint32_t num_channels = 1;
    std::vector<QueuedMessageInfo> queued_messages;
};

class ICPUScheduler {
public:
    virtual ~ICPUScheduler() = default;

    virtual void reset() = 0;
    virtual void on_job_registered(const DAG& /*dag*/, BitsPerSec /*bandwidth_bps*/,
                                   CommMode /*comm_mode*/ = CommMode::AlwaysNetwork) {}
    virtual void on_branch_resolved(
        JobId /*job_id*/,
        const DAG& /*dag*/,
        BitsPerSec /*bandwidth_bps*/,
        const std::set<std::pair<TaskId, TaskId>>& /*pruned_edges*/,
        const std::set<TaskId>& /*pruned_tasks*/,
        CommMode /*comm_mode*/ = CommMode::AlwaysNetwork) {}
    virtual void on_network_state_update(const NetworkBacklogView& /*view*/) {}
    virtual void on_task_ready(const ReadyTaskRef& task) = 0;
    virtual bool has_ready_tasks() const = 0;
    virtual std::optional<ReadyTaskRef> select_next_task(TimeUs now_us) = 0;
    // Returns true iff `candidate` strictly outranks `running` (used in ExecMode::Preemptive).
    virtual bool is_higher_priority(const ReadyTaskRef& /*candidate*/,
                                    const ReadyTaskRef& /*running*/) const {
        return false;
    }
    // Optional heterogeneous core selection hook. `idle_cores` is non-empty and
    // sorted ascending. Return std::nullopt to let SimulationEngine pick the
    // fastest idle core.
    virtual std::optional<CoreId> select_core(
        const ReadyTaskRef& /*task*/,
        const std::vector<CoreId>& /*idle_cores*/,
        const std::vector<std::uint32_t>& /*core_speeds_pct*/,
        TimeUs /*now_us*/) const {
        return std::nullopt;
    }
};

class FIFOScheduler : public ICPUScheduler {
public:
    void reset() override;
    void on_task_ready(const ReadyTaskRef& task) override;
    bool has_ready_tasks() const override;
    std::optional<ReadyTaskRef> select_next_task(TimeUs now_us) override;

private:
    std::deque<ReadyTaskRef> queue_;
};

}  // namespace sim
