#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include "sim/types.hpp"

namespace sim {

struct ExecutionInterval {
    CoreId core_id = 0;
    JobId job_id = 0;
    TaskId task_id = 0;
    TimeUs start_us = 0;
    TimeUs end_us = 0;
};

class CPUResourceManager {
public:
    explicit CPUResourceManager(std::uint32_t num_cores);

    std::uint32_t num_cores() const { return static_cast<std::uint32_t>(core_busy_.size()); }
    bool has_idle_core() const;
    bool is_core_idle(CoreId core_id) const;

    // Returns the lowest idle CoreId, or std::nullopt if all cores are busy.
    std::optional<CoreId> find_idle_core() const;

    // Non-preemptively assigns [start_us, end_us) on core_id.
    // Throws std::invalid_argument / std::logic_error on invalid core, busy core,
    // non-positive duration, or interval overlap with prior history on that core.
    void assign(CoreId core_id, JobId job_id, TaskId task_id, TimeUs start_us, TimeUs end_us);

    // Releases core_id at now_us for the owning (job_id, task_id). Throws on
    // invalid core, idle core, mismatched job/task ownership, or wrong timestamp.
    void release(CoreId core_id, JobId job_id, TaskId task_id, TimeUs now_us);

    // Preempts the task currently running on core_id at now_us (must satisfy
    // start_us < now_us < end_us), truncating its recorded ExecutionInterval in
    // history_ to [start_us, now_us) and freeing the core immediately.
    void preempt(CoreId core_id, JobId job_id, TaskId task_id, TimeUs now_us);

    void reset();

    const std::vector<ExecutionInterval>& history() const { return history_; }

    // Checks that no two recorded intervals overlap on any single core.
    bool verify_no_overlaps() const;

private:
    struct ActiveSlot {
        bool busy = false;
        JobId job_id = 0;
        TaskId task_id = 0;
        TimeUs start_us = 0;
        TimeUs end_us = 0;
        std::size_t history_index = 0;
    };

    std::vector<ActiveSlot> core_busy_;
    std::vector<TimeUs> core_last_end_;
    std::vector<ExecutionInterval> history_;
};

}  // namespace sim
