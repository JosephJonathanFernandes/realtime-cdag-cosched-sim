#include "sim/cpu_scheduler.hpp"

namespace sim {

void FIFOScheduler::reset() {
    queue_.clear();
}

void FIFOScheduler::on_task_ready(const ReadyTaskRef& task) {
    queue_.push_back(task);
}

bool FIFOScheduler::has_ready_tasks() const {
    return !queue_.empty();
}

std::optional<ReadyTaskRef> FIFOScheduler::select_next_task(TimeUs /*now_us*/) {
    if (queue_.empty()) {
        return std::nullopt;
    }
    ReadyTaskRef next = queue_.front();
    queue_.pop_front();
    return next;
}

}  // namespace sim
