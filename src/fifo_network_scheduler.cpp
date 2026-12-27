#include "sim/network_scheduler.hpp"

namespace sim {

void FIFONetworkScheduler::reset() {
    queue_.clear();
}

void FIFONetworkScheduler::on_message_ready(const ReadyMessageRef& msg) {
    queue_.push_back(msg);
}

bool FIFONetworkScheduler::has_ready_messages() const {
    return !queue_.empty();
}

std::optional<ReadyMessageRef> FIFONetworkScheduler::select_next_message(
    TimeUs /*now_us*/) {
    if (queue_.empty()) {
        return std::nullopt;
    }
    ReadyMessageRef next = queue_.front();
    queue_.pop_front();
    return next;
}

std::vector<ReadyMessageRef> FIFONetworkScheduler::pending_messages() const {
    return std::vector<ReadyMessageRef>(queue_.begin(), queue_.end());
}

}  // namespace sim
