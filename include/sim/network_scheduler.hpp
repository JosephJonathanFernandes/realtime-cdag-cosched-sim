#pragma once

#include <cstdint>
#include <deque>
#include <optional>

#include "sim/types.hpp"

namespace sim {

struct ReadyMessageRef {
    JobId job_id = 0;
    TaskId src_task_id = 0;
    TaskId dst_task_id = 0;
    Bits size_bits = 0;
    TimeUs prop_latency_us = 0;
    TimeUs ready_time_us = 0;
    std::uint64_t enqueue_seq = 0;
};

class INetworkScheduler {
public:
    virtual ~INetworkScheduler() = default;

    virtual void reset() = 0;
    virtual void on_message_ready(const ReadyMessageRef& msg) = 0;
    virtual bool has_ready_messages() const = 0;
    virtual std::optional<ReadyMessageRef> select_next_message(TimeUs now_us) = 0;
};

class FIFONetworkScheduler : public INetworkScheduler {
public:
    void reset() override;
    void on_message_ready(const ReadyMessageRef& msg) override;
    bool has_ready_messages() const override;
    std::optional<ReadyMessageRef> select_next_message(TimeUs now_us) override;

private:
    std::deque<ReadyMessageRef> queue_;
};

}  // namespace sim
