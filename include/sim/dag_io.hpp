#pragma once

#include <string>

#include "sim/dag.hpp"
#include "sim/types.hpp"

namespace sim {

// Saves a DAG's tasks and edges to a simple portable text format:
//   TASK <id> <exec_us>
//   EDGE <src> <dst> <bits> <prop_us>
void save_dag_to_file(const DAG& dag, const std::string& path);

// Loads a DAG from the portable text format into a DAG with (job_id, release_us, rel_deadline_us).
// Throws std::runtime_error on I/O or parse errors, and std::invalid_argument on invalid DAGs.
DAG load_dag_from_file(const std::string& path,
                       JobId job_id,
                       TimeUs release_us,
                       TimeUs rel_deadline_us);

}  // namespace sim
