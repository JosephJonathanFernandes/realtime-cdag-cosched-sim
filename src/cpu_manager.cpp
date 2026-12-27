#include "sim/cpu_manager.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>
#include <unordered_map>

namespace sim {

CPUResourceManager::CPUResourceManager(std::uint32_t num_cores) {
    if (num_cores == 0) {
        throw std::invalid_argument("CPUResourceManager requires at least 1 core.");
    }
    core_busy_.resize(num_cores);
    core_last_end_.assign(num_cores, 0);
}

bool CPUResourceManager::has_idle_core() const {
    return find_idle_core().has_value();
}

bool CPUResourceManager::is_core_idle(CoreId core_id) const {
    if (core_id >= core_busy_.size()) {
        throw std::invalid_argument("Invalid core_id: " + std::to_string(core_id));
    }
    return !core_busy_[core_id].busy;
}

std::optional<CoreId> CPUResourceManager::find_idle_core() const {
    for (CoreId i = 0; i < core_busy_.size(); ++i) {
        if (!core_busy_[i].busy) {
            return i;
        }
    }
    return std::nullopt;
}

void CPUResourceManager::assign(CoreId core_id, JobId job_id, TaskId task_id,
                                TimeUs start_us, TimeUs end_us) {
    if (core_id >= core_busy_.size()) {
        throw std::invalid_argument("Invalid core_id: " + std::to_string(core_id));
    }
    if (end_us <= start_us) {
        throw std::invalid_argument("Execution interval must have end_us > start_us.");
    }
    if (core_busy_[core_id].busy) {
        throw std::logic_error("Core " + std::to_string(core_id) + " is already busy.");
    }
    if (start_us < core_last_end_[core_id]) {
        throw std::logic_error(
            "Overlapping execution interval on core " + std::to_string(core_id));
    }

    const std::size_t hist_idx = history_.size();
    core_busy_[core_id] = ActiveSlot{true, job_id, task_id, start_us, end_us, hist_idx};
    core_last_end_[core_id] = end_us;
    history_.push_back(ExecutionInterval{core_id, job_id, task_id, start_us, end_us});
}

void CPUResourceManager::release(CoreId core_id, JobId job_id, TaskId task_id,
                                 TimeUs now_us) {
    if (core_id >= core_busy_.size()) {
        throw std::invalid_argument("Invalid core_id: " + std::to_string(core_id));
    }
    const ActiveSlot& slot = core_busy_[core_id];
    if (!slot.busy) {
        throw std::logic_error("Core " + std::to_string(core_id) + " is not busy.");
    }
    if (slot.job_id != job_id || slot.task_id != task_id) {
        throw std::logic_error(
            "Core " + std::to_string(core_id) + " ownership mismatch: expected (" +
            std::to_string(slot.job_id) + ", " + std::to_string(slot.task_id) +
            "), got (" + std::to_string(job_id) + ", " + std::to_string(task_id) + ").");
    }
    if (slot.end_us != now_us) {
        throw std::logic_error(
            "Core " + std::to_string(core_id) + " released at " +
            std::to_string(now_us) + " instead of scheduled end " +
            std::to_string(slot.end_us));
    }
    core_busy_[core_id] = ActiveSlot{};
}

void CPUResourceManager::preempt(CoreId core_id, JobId job_id, TaskId task_id,
                                 TimeUs now_us) {
    if (core_id >= core_busy_.size()) {
        throw std::invalid_argument("Invalid core_id: " + std::to_string(core_id));
    }
    const ActiveSlot& slot = core_busy_[core_id];
    if (!slot.busy) {
        throw std::logic_error("Cannot preempt idle core " + std::to_string(core_id));
    }
    if (slot.job_id != job_id || slot.task_id != task_id) {
        throw std::logic_error(
            "Core " + std::to_string(core_id) + " preemption ownership mismatch.");
    }
    if (now_us <= slot.start_us || now_us >= slot.end_us) {
        throw std::logic_error(
            "Preemption timestamp " + std::to_string(now_us) +
            " must satisfy start_us < now_us < end_us.");
    }
    history_[slot.history_index].end_us = now_us;
    core_last_end_[core_id] = now_us;
    core_busy_[core_id] = ActiveSlot{};
}

void CPUResourceManager::reset() {
    const std::size_t n = core_busy_.size();
    core_busy_.assign(n, ActiveSlot{});
    core_last_end_.assign(n, 0);
    history_.clear();
}

bool CPUResourceManager::verify_no_overlaps() const {
    std::unordered_map<CoreId, std::vector<ExecutionInterval>> per_core;
    for (const ExecutionInterval& iv : history_) {
        if (iv.end_us <= iv.start_us) {
            return false;
        }
        per_core[iv.core_id].push_back(iv);
    }

    for (auto& entry : per_core) {
        auto& ivs = entry.second;
        std::sort(ivs.begin(), ivs.end(),
                  [](const ExecutionInterval& a, const ExecutionInterval& b) {
                      if (a.start_us != b.start_us) {
                          return a.start_us < b.start_us;
                      }
                      return a.end_us < b.end_us;
                  });
        for (std::size_t i = 1; i < ivs.size(); ++i) {
            if (ivs[i].start_us < ivs[i - 1].end_us) {
                return false;
            }
        }
    }
    return true;
}

}  // namespace sim
