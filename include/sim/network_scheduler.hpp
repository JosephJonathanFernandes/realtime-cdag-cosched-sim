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

struct ReadyMessageRef {
    JobId job_id = 0;
    TaskId src_task_id = 0;
    TaskId dst_task_id = 0;
    Bits size_bits = 0;
    TimeUs prop_latency_us = 0;
    TimeUs job_deadline_us = 0;
    TimeUs ready_time_us = 0;
    std::uint64_t enqueue_seq = 0;
    std::uint32_t job_weight = 1;
};

class INetworkScheduler {
public:
    virtual ~INetworkScheduler() = default;

    virtual void reset() = 0;
    virtual void on_network_config(std::uint32_t /*num_channels*/) {}
    virtual void on_job_registered(const DAG& /*dag*/, BitsPerSec /*bandwidth_bps*/,
                                   CommMode /*comm_mode*/ = CommMode::AlwaysNetwork) {}
    virtual void on_branch_resolved(
        JobId /*job_id*/,
        const DAG& /*dag*/,
        BitsPerSec /*bandwidth_bps*/,
        const std::set<std::pair<TaskId, TaskId>>& /*pruned_edges*/,
        const std::set<TaskId>& /*pruned_tasks*/,
        CommMode /*comm_mode*/ = CommMode::AlwaysNetwork) {}
    virtual void on_message_ready(const ReadyMessageRef& msg) = 0;
    virtual bool has_ready_messages() const = 0;
    virtual std::optional<ReadyMessageRef> select_next_message(TimeUs now_us) = 0;
    virtual std::vector<ReadyMessageRef> pending_messages() const { return {}; }
};

class FIFONetworkScheduler : public INetworkScheduler {
public:
    void reset() override;
    void on_message_ready(const ReadyMessageRef& msg) override;
    bool has_ready_messages() const override;
    std::optional<ReadyMessageRef> select_next_message(TimeUs now_us) override;
    std::vector<ReadyMessageRef> pending_messages() const override;

private:
    std::deque<ReadyMessageRef> queue_;
};

}  // namespace sim
