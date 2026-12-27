#include "sim/edf_scheduler.hpp"

namespace sim {

void GlobalEDFScheduler::reset() {
    queue_ = {};
}

void GlobalEDFScheduler::on_task_ready(const ReadyTaskRef& task) {
    queue_.push(task);
}

bool GlobalEDFScheduler::has_ready_tasks() const {
    return !queue_.empty();
}

std::optional<ReadyTaskRef> GlobalEDFScheduler::select_next_task(TimeUs /*now_us*/) {
    if (queue_.empty()) {
        return std::nullopt;
    }
    ReadyTaskRef next = queue_.top();
    queue_.pop();
    return next;
}

bool GlobalEDFScheduler::is_higher_priority(const ReadyTaskRef& candidate,
                                            const ReadyTaskRef& running) const {
    return candidate.job_deadline_us < running.job_deadline_us;
}

}  // namespace sim
