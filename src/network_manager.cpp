#include "sim/network_manager.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <string>
#include <unordered_map>

namespace sim {

TimeUs compute_serialization_time_us(Bits message_size_bits, BitsPerSec bandwidth_bps) {
    if (bandwidth_bps <= 0) {
        throw std::invalid_argument(
            "Network bandwidth must be strictly positive (> 0), got: " +
            std::to_string(bandwidth_bps));
    }
    if (message_size_bits < 0) {
        throw std::invalid_argument(
            "Message size must be non-negative (>= 0), got: " +
            std::to_string(message_size_bits));
    }
    if (message_size_bits == 0) {
        return 0;
    }

    constexpr std::uint64_t kMicrosPerSec = 1'000'000ULL;
    constexpr std::uint64_t kMaxTime =
        static_cast<std::uint64_t>(std::numeric_limits<TimeUs>::max());

    const std::uint64_t m = static_cast<std::uint64_t>(message_size_bits);
    const std::uint64_t b = static_cast<std::uint64_t>(bandwidth_bps);

    const std::uint64_t q = m / b;
    const std::uint64_t r = m % b;  // Strictly < b.

    if (q > kMaxTime / kMicrosPerSec) {
        throw std::overflow_error(
            "Serialization time overflow for message_size_bits=" +
            std::to_string(message_size_bits) + ", bandwidth_bps=" +
            std::to_string(bandwidth_bps) + ".");
    }
    const std::uint64_t whole_us = q * kMicrosPerSec;

    // Exact overflow-safe computation of floor((r * 1'000'000) / b) and remainder
    // using binary long division (invariant: 0 <= tr < b throughout).
    std::uint64_t frac_q = 0;
    std::uint64_t tr = 0;
    if (r > 0) {
        for (int bit = 19; bit >= 0; --bit) {
            frac_q <<= 1;
            if (tr >= b - tr) {
                tr = tr - (b - tr);
                ++frac_q;
            } else {
                tr <<= 1;
            }
            if ((kMicrosPerSec >> bit) & 1ULL) {
                if (tr >= b - r) {
                    tr = tr - (b - r);
                    ++frac_q;
                } else {
                    tr += r;
                }
            }
        }
        if (tr > 0) {
            ++frac_q;  // Ceiling round-up.
        }
    }

    if (frac_q > kMaxTime - whole_us) {
        throw std::overflow_error(
            "Serialization time overflow for message_size_bits=" +
            std::to_string(message_size_bits) + ", bandwidth_bps=" +
            std::to_string(bandwidth_bps) + ".");
    }
    return static_cast<TimeUs>(whole_us + frac_q);
}

NetworkResourceManager::NetworkResourceManager(std::uint32_t num_channels,
                                               BitsPerSec bandwidth_bps)
    : bandwidth_bps_(bandwidth_bps) {
    if (num_channels == 0) {
        throw std::invalid_argument(
            "NetworkResourceManager requires at least 1 channel.");
    }
    if (bandwidth_bps <= 0) {
        throw std::invalid_argument(
            "NetworkResourceManager bandwidth must be strictly positive (> 0), got: " +
            std::to_string(bandwidth_bps));
    }
    channels_.resize(num_channels);
    channel_last_end_.assign(num_channels, 0);
}

bool NetworkResourceManager::has_idle_channel() const {
    return find_idle_channel().has_value();
}

std::optional<ChannelId> NetworkResourceManager::find_idle_channel() const {
    for (ChannelId i = 0; i < channels_.size(); ++i) {
        if (!channels_[i].busy) {
            return i;
        }
    }
    return std::nullopt;
}

void NetworkResourceManager::assign(ChannelId channel_id, JobId job_id,
                                    TaskId src_task_id, TaskId dst_task_id,
                                    TimeUs start_us, TimeUs ser_end_us,
                                    TimeUs delivery_us, Bits size_bits) {
    if (channel_id >= channels_.size()) {
        throw std::invalid_argument("Invalid channel_id: " + std::to_string(channel_id));
    }
    if (size_bits < 0) {
        throw std::invalid_argument("Message size_bits must be non-negative.");
    }
    if (ser_end_us <= start_us) {
        throw std::invalid_argument(
            "Serialization interval must have ser_end_us > start_us.");
    }
    if (delivery_us < ser_end_us) {
        throw std::invalid_argument(
            "Message delivery_us must be >= ser_end_us.");
    }
    if (channels_[channel_id].busy) {
        throw std::logic_error(
            "Channel " + std::to_string(channel_id) + " is already busy.");
    }
    if (start_us < channel_last_end_[channel_id]) {
        throw std::logic_error(
            "Overlapping serialization interval on channel " +
            std::to_string(channel_id) + ".");
    }

    channels_[channel_id] =
        ActiveSlot{true, job_id, src_task_id, dst_task_id, start_us, ser_end_us};
    channel_last_end_[channel_id] = ser_end_us;
    history_.push_back(TransmissionInterval{
        channel_id, job_id, src_task_id, dst_task_id,
        start_us, ser_end_us, delivery_us, size_bits
    });
}

void NetworkResourceManager::release(ChannelId channel_id, JobId job_id,
                                     TaskId src_task_id, TaskId dst_task_id,
                                     TimeUs now_us) {
    if (channel_id >= channels_.size()) {
        throw std::invalid_argument("Invalid channel_id: " + std::to_string(channel_id));
    }
    const ActiveSlot& slot = channels_[channel_id];
    if (!slot.busy) {
        throw std::logic_error(
            "Channel " + std::to_string(channel_id) + " is not busy.");
    }
    if (slot.job_id != job_id || slot.src_task_id != src_task_id ||
        slot.dst_task_id != dst_task_id) {
        throw std::logic_error(
            "Channel " + std::to_string(channel_id) + " ownership mismatch: expected (" +
            std::to_string(slot.job_id) + ", " + std::to_string(slot.src_task_id) +
            " -> " + std::to_string(slot.dst_task_id) + "), got (" +
            std::to_string(job_id) + ", " + std::to_string(src_task_id) + " -> " +
            std::to_string(dst_task_id) + ").");
    }
    if (slot.ser_end_us != now_us) {
        throw std::logic_error(
            "Channel " + std::to_string(channel_id) + " released at " +
            std::to_string(now_us) + " instead of scheduled ser_end " +
            std::to_string(slot.ser_end_us));
    }
    channels_[channel_id] = ActiveSlot{};
}

void NetworkResourceManager::reset() {
    const std::size_t n = channels_.size();
    channels_.assign(n, ActiveSlot{});
    channel_last_end_.assign(n, 0);
    history_.clear();
}

TimeUs NetworkResourceManager::total_busy_time_us() const {
    TimeUs total = 0;
    for (const TransmissionInterval& iv : history_) {
        const TimeUs dur = iv.ser_end_us - iv.start_us;
        if (dur > std::numeric_limits<TimeUs>::max() - total) {
            throw std::overflow_error("Network total busy time overflow.");
        }
        total += dur;
    }
    return total;
}

TimeUs NetworkResourceManager::min_channel_residual_us(TimeUs now_us) const {
    if (has_idle_channel()) {
        return 0;
    }
    TimeUs best = std::numeric_limits<TimeUs>::max();
    for (const ActiveSlot& slot : channels_) {
        const TimeUs rem = slot.ser_end_us > now_us ? (slot.ser_end_us - now_us) : 0;
        if (rem < best) {
            best = rem;
        }
    }
    return best == std::numeric_limits<TimeUs>::max() ? 0 : best;
}

bool NetworkResourceManager::verify_no_overlaps() const {
    std::unordered_map<ChannelId, std::vector<TransmissionInterval>> per_channel;
    for (const TransmissionInterval& iv : history_) {
        if (iv.ser_end_us <= iv.start_us || iv.delivery_us < iv.ser_end_us) {
            return false;
        }
        per_channel[iv.channel_id].push_back(iv);
    }

    for (auto& entry : per_channel) {
        auto& ivs = entry.second;
        std::sort(ivs.begin(), ivs.end(),
                  [](const TransmissionInterval& a, const TransmissionInterval& b) {
                      if (a.start_us != b.start_us) {
                          return a.start_us < b.start_us;
                      }
                      return a.ser_end_us < b.ser_end_us;
                  });
        for (std::size_t i = 1; i < ivs.size(); ++i) {
            if (ivs[i].start_us < ivs[i - 1].ser_end_us) {
                return false;
            }
        }
    }
    return true;
}

}  // namespace sim
