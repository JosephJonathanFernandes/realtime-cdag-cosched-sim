#pragma once

#include <string>

#include "sim/simulation_engine.hpp"

namespace sim {

// Exports CPU execution intervals, network serialization intervals, and
// conditional branch-resolution instants to a Perfetto / chrome://tracing
// compatible JSON file (`{"traceEvents": [...]}`).
// Throws std::runtime_error if `path` cannot be opened for writing.
void write_chrome_trace_json(const SimulationResult& res,
                             const std::string& path,
                             const std::string& policy_name = "");

}  // namespace sim
