#pragma once

#include <cstdint>
#include <deque>
#include <optional>

#include "sim/types.hpp"

namespace sim {

struct ReadyTaskRef {
    JobId job_id = 0;
    TaskId task_id = 0;
    TimeUs job_deadline_us = 0;
    TimeUs ready_time_us = 0;
    std::uint64_t enqueue_seq = 0;
};

class ICPUScheduler {
public:
    virtual ~ICPUScheduler() = default;

    virtual void reset() = 0;
    virtual void on_task_ready(const ReadyTaskRef& task) = 0;
    virtual bool has_ready_tasks() const = 0;
    virtual std::optional<ReadyTaskRef> select_next_task(TimeUs now_us) = 0;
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
