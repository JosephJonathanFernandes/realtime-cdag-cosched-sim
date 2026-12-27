#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include "sim/types.hpp"

namespace sim {

// Computes serialization (channel occupancy) time in integer microseconds:
//   T_ser = ceil((message_size_bits * 1'000'000) / bandwidth_bps)
//
// Validation & semantics:
// - bandwidth_bps must be strictly positive (> 0), else throws std::invalid_argument.
// - message_size_bits must be non-negative (>= 0), else throws std::invalid_argument.
// - message_size_bits == 0 returns 0 (zero serialization occupancy).
// - Uses portable overflow-safe integer arithmetic (no floating point).
// - Throws std::overflow_error if the result does not fit in TimeUs.
TimeUs compute_serialization_time_us(Bits message_size_bits, BitsPerSec bandwidth_bps);

struct TransmissionInterval {
    ChannelId channel_id = 0;
    JobId job_id = 0;
    TaskId src_task_id = 0;
    TaskId dst_task_id = 0;
    TimeUs start_us = 0;
    TimeUs ser_end_us = 0;
    TimeUs delivery_us = 0;
    Bits size_bits = 0;
};

class NetworkResourceManager {
public:
    NetworkResourceManager(std::uint32_t num_channels, BitsPerSec bandwidth_bps);

    std::uint32_t num_channels() const {
        return static_cast<std::uint32_t>(channels_.size());
    }
    BitsPerSec bandwidth_bps() const { return bandwidth_bps_; }

    bool has_idle_channel() const;
    std::optional<ChannelId> find_idle_channel() const;

    // Non-preemptively occupies channel_id for serialization [start_us, ser_end_us).
    // Propagation [ser_end_us, delivery_us) does NOT occupy the channel.
    // Throws on invalid channel, busy channel, non-positive serialization duration,
    // delivery_us < ser_end_us, negative size_bits, or overlap with prior history.
    void assign(ChannelId channel_id, JobId job_id, TaskId src_task_id,
                TaskId dst_task_id, TimeUs start_us, TimeUs ser_end_us,
                TimeUs delivery_us, Bits size_bits);

    // Releases channel_id at now_us for the owning (job_id, src_task_id, dst_task_id).
    // Throws on invalid channel, idle channel, ownership mismatch, or wrong time.
    void release(ChannelId channel_id, JobId job_id, TaskId src_task_id,
                 TaskId dst_task_id, TimeUs now_us);

    void reset();

    const std::vector<TransmissionInterval>& history() const { return history_; }
    TimeUs total_busy_time_us() const;

    // Returns 0 if at least one channel is idle at now_us; otherwise returns the
    // minimum residual non-preemptive serialization occupancy across busy channels.
    TimeUs min_channel_residual_us(TimeUs now_us) const;

    // Independently verifies no two serialization windows overlap on any channel.
    bool verify_no_overlaps() const;

private:
    struct ActiveSlot {
        bool busy = false;
        JobId job_id = 0;
        TaskId src_task_id = 0;
        TaskId dst_task_id = 0;
        TimeUs start_us = 0;
        TimeUs ser_end_us = 0;
    };

    BitsPerSec bandwidth_bps_ = 0;
    std::vector<ActiveSlot> channels_;
    std::vector<TimeUs> channel_last_end_;
    std::vector<TransmissionInterval> history_;
};

}  // namespace sim
