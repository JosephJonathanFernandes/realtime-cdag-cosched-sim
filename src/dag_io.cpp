#include "sim/dag_io.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace sim {

void save_dag_to_file(const DAG& dag, const std::string& path) {
    std::ofstream out(path);
    if (!out) {
        throw std::runtime_error("save_dag_to_file: cannot open " + path);
    }
    for (const Task& t : dag.tasks()) {
        out << "TASK " << t.id << " " << t.exec_time_us << "\n";
    }
    for (const Edge& e : dag.edges()) {
        out << "EDGE " << e.src << " " << e.dst << " "
            << e.message_size_bits << " " << e.prop_latency_us << "\n";
    }
}

DAG load_dag_from_file(const std::string& path,
                       JobId job_id,
                       TimeUs release_us,
                       TimeUs rel_deadline_us) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("load_dag_from_file: cannot open " + path);
    }
    DAG dag(job_id, release_us, rel_deadline_us);
    std::string line;
    std::size_t line_no = 0;
    while (std::getline(in, line)) {
        ++line_no;
        if (line.empty() || line[0] == '#') {
            continue;
        }
        std::istringstream iss(line);
        std::string kind;
        iss >> kind;
        if (kind == "TASK") {
            TaskId id = 0;
            TimeUs exec_us = 0;
            if (!(iss >> id >> exec_us)) {
                throw std::runtime_error("load_dag_from_file: malformed TASK at line " +
                                         std::to_string(line_no));
            }
            dag.add_task(id, exec_us);
        } else if (kind == "EDGE") {
            TaskId src = 0, dst = 0;
            Bits bits = 0;
            TimeUs prop = 0;
            if (!(iss >> src >> dst >> bits >> prop)) {
                throw std::runtime_error("load_dag_from_file: malformed EDGE at line " +
                                         std::to_string(line_no));
            }
            dag.add_edge(src, dst, bits, prop);
        } else {
            throw std::runtime_error("load_dag_from_file: unknown record '" + kind +
                                     "' at line " + std::to_string(line_no));
        }
    }
    const ValidationResult vr = dag.validate();
    if (!vr.ok) {
        throw std::invalid_argument("load_dag_from_file: invalid DAG: " + vr.error);
    }
    return dag;
}

}  // namespace sim
