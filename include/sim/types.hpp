#pragma once

#include <cstdint>

namespace sim {

// Integer simulation clock in microseconds for exact, deterministic ordering.
using TimeUs = std::int64_t;
using JobId = std::uint32_t;
using TaskId = std::uint32_t;
using CoreId = std::uint32_t;
using ChannelId = std::uint32_t;
using Bits = std::int64_t;
using BitsPerSec = std::int64_t;

enum class TaskState : std::uint8_t {
    Pending = 0,
    Ready = 1,
    Running = 2,
    Completed = 3
};

struct Task {
    TaskId id = 0;
    TimeUs exec_time_us = 0;
};

struct Edge {
    TaskId src = 0;
    TaskId dst = 0;
    Bits message_size_bits = 0;
    TimeUs prop_latency_us = 0;
};

}  // namespace sim
