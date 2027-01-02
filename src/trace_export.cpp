#include "sim/trace_export.hpp"

#include <fstream>
#include <stdexcept>

namespace sim {

void write_chrome_trace_json(const SimulationResult& res,
                             const std::string& path,
                             const std::string& policy_name) {
    std::ofstream out(path);
    if (!out) {
        throw std::runtime_error("write_chrome_trace_json: cannot open " + path);
    }

    out << "{\n  \"traceEvents\": [\n";
    bool first = true;
    auto sep = [&]() {
        if (!first) {
            out << ",\n";
        }
        first = false;
    };

    if (!policy_name.empty()) {
        sep();
        out << "    {\"name\": \"process_name\", \"ph\": \"M\", \"pid\": 1, \"tid\": 0, "
            << "\"args\": {\"name\": \"" << policy_name << " (CPU)\"}}";
        sep();
        out << "    {\"name\": \"process_name\", \"ph\": \"M\", \"pid\": 2, \"tid\": 0, "
            << "\"args\": {\"name\": \"" << policy_name << " (Network)\"}}";
    }

    for (const ExecutionInterval& iv : res.cpu_history) {
        const TimeUs dur = iv.end_us - iv.start_us;
        sep();
        out << "    {\"name\": \"J" << iv.job_id << ":T" << iv.task_id
            << "\", \"cat\": \"cpu\", \"ph\": \"X\", \"ts\": " << iv.start_us
            << ", \"dur\": " << dur << ", \"pid\": 1, \"tid\": " << iv.core_id
            << ", \"args\": {\"job_id\": " << iv.job_id
            << ", \"task_id\": " << iv.task_id << "}}";
    }

    for (const TransmissionInterval& iv : res.network_history) {
        const TimeUs dur = iv.ser_end_us - iv.start_us;
        sep();
        out << "    {\"name\": \"J" << iv.job_id << ":" << iv.src_task_id
            << "->" << iv.dst_task_id
            << "\", \"cat\": \"net\", \"ph\": \"X\", \"ts\": " << iv.start_us
            << ", \"dur\": " << dur << ", \"pid\": 2, \"tid\": " << iv.channel_id
            << ", \"args\": {\"job_id\": " << iv.job_id
            << ", \"delivery_us\": " << iv.delivery_us
            << ", \"size_bits\": " << iv.size_bits << "}}";
    }

    for (const BranchResolutionRecord& br : res.branch_resolutions) {
        sep();
        out << "    {\"name\": \"Branch J" << br.job_id << ":T" << br.branch_task_id
            << "=" << br.outcome
            << "\", \"cat\": \"branch\", \"ph\": \"i\", \"s\": \"g\", \"ts\": "
            << br.resolved_at_us << ", \"pid\": 1, \"tid\": 0"
            << ", \"args\": {\"pruned_tasks\": " << br.pruned_tasks
            << ", \"pruned_edges\": " << br.pruned_edges << "}}";
    }

    out << "\n  ]\n}\n";
}

}  // namespace sim
