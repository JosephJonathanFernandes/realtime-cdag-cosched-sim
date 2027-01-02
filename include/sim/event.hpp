#pragma once

#include <cstdint>
#include <queue>
#include <vector>

#include "sim/types.hpp"

namespace sim {

enum class EventType : std::uint8_t {
    JobRelease = 1,
    TaskComplete = 2,
    MsgChannelFree = 3,
    MsgDelivered = 4,
    DeadlineCheck = 5
};

struct Event {
    TimeUs timestamp_us = 0;
    EventType type = EventType::JobRelease;
    JobId job_id = 0;
    TaskId task_id = 0;       // For message events: source task ID.
    TaskId dst_task_id = 0;   // For message events: destination task ID.
    CoreId core_id = 0;       // For TaskComplete events.
    ChannelId channel_id = 0; // For MsgChannelFree / MsgDelivered events.
    std::uint64_t seq_id = 0;
    std::uint64_t generation = 0;  // Lazy cancellation token for preempted tasks.
};

struct EventGreater {
    bool operator()(const Event& a, const Event& b) const {
        if (a.timestamp_us != b.timestamp_us) {
            return a.timestamp_us > b.timestamp_us;
        }
        if (a.type != b.type) {
            return static_cast<std::uint8_t>(a.type) > static_cast<std::uint8_t>(b.type);
        }
        if (a.job_id != b.job_id) {
            return a.job_id > b.job_id;
        }
        if (a.task_id != b.task_id) {
            return a.task_id > b.task_id;
        }
        if (a.dst_task_id != b.dst_task_id) {
            return a.dst_task_id > b.dst_task_id;
        }
        return a.seq_id > b.seq_id;
    }
};

class EventQueue {
public:
    bool empty() const { return queue_.empty(); }
    std::size_t size() const { return queue_.size(); }
    const Event& top() const { return queue_.top(); }

    void push(Event ev) {
        ev.seq_id = next_seq_id_++;
        queue_.push(ev);
    }

    Event pop() {
        Event ev = queue_.top();
        queue_.pop();
        return ev;
    }

    void clear() {
        queue_ = {};
        next_seq_id_ = 0;
    }

private:
    std::priority_queue<Event, std::vector<Event>, EventGreater> queue_;
    std::uint64_t next_seq_id_ = 0;
};

}  // namespace sim
