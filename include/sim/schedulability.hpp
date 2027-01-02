#pragma once

#include <cstdint>

#include "sim/dag.hpp"
#include "sim/types.hpp"

namespace sim {

// Isolated single-DAG work-conserving analytical response-time bounds.
//
// NOTE: Inspired by Graham's list-scheduling bound and conditional DAG
// response-time analysis (Melani et al., ECRTS 2015), extended with shared
// channel serialization volume. These are SINGLE-DAG ISOLATED bounds — they
// do NOT model inter-job interference and are NOT multi-job global real-time
// schedulability proofs. Under CommMode::LocalityAware with pinned cores,
// core-pinning serialization may exceed the identical-core CPU bound.
struct CDAGAnalyticalBounds {
    TimeUs worst_case_critical_path_us = 0;   // Exact worst-case len(G) incl. T_ser + L
    TimeUs worst_case_cpu_volume_us = 0;      // Max sum(C_v) over valid branch outcomes
    TimeUs worst_case_net_volume_us = 0;      // Max sum(T_ser(e)) over valid branch outcomes
    TimeUs cp_cpu_on_critical_path_us = 0;    // CPU portion on critical path (len argmax)
    TimeUs cp_net_on_critical_path_us = 0;    // Serialization portion on critical path
    TimeUs isolated_lower_bound_us = 0;       // == worst_case_critical_path_us
    TimeUs isolated_cpu_upper_bound_us = 0;   // len + ceil(max(0, vol_cpu - cp_cpu) / m)
    TimeUs isolated_comm_upper_bound_us = 0;  // + ceil(max(0, vol_net - cp_net) / q)
    bool exact_branch_enumeration = true;     // false if >4096 branch combinations (fallback)
    bool isolated_bound_meets_deadline = false;  // isolated_comm_upper_bound_us <= D_k
};

// Computes isolated single-DAG lower and upper latency bounds using pure
// overflow-safe integer microsecond arithmetic.
// Throws std::invalid_argument if num_cores == 0, num_channels == 0, dag is
// invalid, or bandwidth_bps <= 0 when any edge has M > 0 or L > 0.
CDAGAnalyticalBounds compute_cdag_bounds(
    const DAG& dag,
    BitsPerSec bandwidth_bps,
    std::uint32_t num_cores,
    std::uint32_t num_channels = 1,
    CommMode comm_mode = CommMode::AlwaysNetwork);

struct MultiJobRTAResult {
    TimeUs isolated_ub_us = 0;
    TimeUs cpu_interference_us = 0;
    TimeUs net_interference_us = 0;
    TimeUs multi_job_ub_us = 0;
    bool meets_deadline = false;
};

// Conservative multi-job response-time upper bound for `target` under interference
// from all `interfering` DAGs sharing `num_cores` and `num_channels`.
MultiJobRTAResult compute_multi_job_rta(
    const DAG& target,
    const std::vector<DAG>& interfering,
    BitsPerSec bandwidth_bps,
    std::uint32_t num_cores,
    std::uint32_t num_channels = 1,
    CommMode comm_mode = CommMode::AlwaysNetwork);

}  // namespace sim
