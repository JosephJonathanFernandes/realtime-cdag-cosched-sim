#pragma once

#include <cstdint>
#include <map>
#include <optional>
#include <queue>
#include <set>
#include <utility>
#include <vector>

#include "sim/cpu_scheduler.hpp"
#include "sim/dag.hpp"
#include "sim/network_scheduler.hpp"
#include "sim/urgency.hpp"

namespace sim {

// ============================================================================
// Baseline Schedulers (Literature-Inspired Non-Preemptive Adaptations)
// ============================================================================
// NOTE: All baseline policies below (B2-B5) are standardized to this
// simulator's execution model. They are NOT claimed to be faithful
// reproductions of preemptive/offline papers or optimal.
// All static schedulers and P1-Core use O(log N) priority queues (with per-job
// version lazy invalidation for dynamic branch reprioritization).

// B2 (Network): Global EDF network message scheduler.
class EDFNetworkScheduler : public INetworkScheduler {
public:
    void reset() override;
    void on_message_ready(const ReadyMessageRef& msg) override;
    bool has_ready_messages() const override;
    std::optional<ReadyMessageRef> select_next_message(TimeUs now_us) override;
    std::vector<ReadyMessageRef> pending_messages() const override;

private:
    struct Entry {
        ReadyMessageRef msg;
    };
    struct Greater {
        bool operator()(const Entry& a, const Entry& b) const;
    };
    std::priority_queue<Entry, std::vector<Entry>, Greater> heap_;
    std::map<std::tuple<JobId, TaskId, TaskId>, ReadyMessageRef> active_;
};

// B3 (CPU): Critical Path First (largest static W_rem(v)).
class CriticalPathCPUScheduler : public ICPUScheduler {
public:
    void reset() override;
    void on_job_registered(const DAG& dag, BitsPerSec bandwidth_bps,
                           CommMode comm_mode = CommMode::AlwaysNetwork) override;
    void on_task_ready(const ReadyTaskRef& task) override;
    bool has_ready_tasks() const override;
    std::optional<ReadyTaskRef> select_next_task(TimeUs now_us) override;
    bool is_higher_priority(const ReadyTaskRef& candidate,
                            const ReadyTaskRef& running) const override;

private:
    struct Entry {
        TimeUs w_rem = 0;
        ReadyTaskRef task;
    };
    struct Greater {
        bool operator()(const Entry& a, const Entry& b) const;
    };
    std::map<JobId, DAGUrgencyTable> tables_;
    std::priority_queue<Entry, std::vector<Entry>, Greater> heap_;
};

// B3 (Network): Critical Path First network scheduler (largest static W_rem(e)).
class CriticalPathNetworkScheduler : public INetworkScheduler {
public:
    void reset() override;
    void on_job_registered(const DAG& dag, BitsPerSec bandwidth_bps,
                           CommMode comm_mode = CommMode::AlwaysNetwork) override;
    void on_message_ready(const ReadyMessageRef& msg) override;
    bool has_ready_messages() const override;
    std::optional<ReadyMessageRef> select_next_message(TimeUs now_us) override;
    std::vector<ReadyMessageRef> pending_messages() const override;

private:
    struct Entry {
        TimeUs w_rem = 0;
        ReadyMessageRef msg;
    };
    struct Greater {
        bool operator()(const Entry& a, const Entry& b) const;
    };
    std::map<JobId, DAGUrgencyTable> tables_;
    std::priority_queue<Entry, std::vector<Entry>, Greater> heap_;
    std::map<std::tuple<JobId, TaskId, TaskId>, ReadyMessageRef> active_;
};

// B4 (CPU): Highest Level First (largest static topological hop_level(v)).
class HighestLevelCPUScheduler : public ICPUScheduler {
public:
    void reset() override;
    void on_job_registered(const DAG& dag, BitsPerSec bandwidth_bps,
                           CommMode comm_mode = CommMode::AlwaysNetwork) override;
    void on_task_ready(const ReadyTaskRef& task) override;
    bool has_ready_tasks() const override;
    std::optional<ReadyTaskRef> select_next_task(TimeUs now_us) override;
    bool is_higher_priority(const ReadyTaskRef& candidate,
                            const ReadyTaskRef& running) const override;

private:
    struct Entry {
        std::uint32_t hop_level = 0;
        ReadyTaskRef task;
    };
    struct Greater {
        bool operator()(const Entry& a, const Entry& b) const;
    };
    std::map<JobId, DAGUrgencyTable> tables_;
    std::priority_queue<Entry, std::vector<Entry>, Greater> heap_;
};

// B5 (CPU): Static Communication-Aware Effective Deadline (smallest LST^static(v)).
class StaticCAECPUScheduler : public ICPUScheduler {
public:
    void reset() override;
    void on_job_registered(const DAG& dag, BitsPerSec bandwidth_bps,
                           CommMode comm_mode = CommMode::AlwaysNetwork) override;
    void on_task_ready(const ReadyTaskRef& task) override;
    bool has_ready_tasks() const override;
    std::optional<ReadyTaskRef> select_next_task(TimeUs now_us) override;
    bool is_higher_priority(const ReadyTaskRef& candidate,
                            const ReadyTaskRef& running) const override;

private:
    struct Entry {
        TimeUs lst = 0;
        ReadyTaskRef task;
    };
    struct Greater {
        bool operator()(const Entry& a, const Entry& b) const;
    };
    std::map<JobId, DAGUrgencyTable> tables_;
    std::priority_queue<Entry, std::vector<Entry>, Greater> heap_;
};

// B5 (Network): Static Communication-Aware Effective Deadline (smallest LMS^static(e)).
class StaticCAENetworkScheduler : public INetworkScheduler {
public:
    void reset() override;
    void on_job_registered(const DAG& dag, BitsPerSec bandwidth_bps,
                           CommMode comm_mode = CommMode::AlwaysNetwork) override;
    void on_message_ready(const ReadyMessageRef& msg) override;
    bool has_ready_messages() const override;
    std::optional<ReadyMessageRef> select_next_message(TimeUs now_us) override;
    std::vector<ReadyMessageRef> pending_messages() const override;

private:
    struct Entry {
        TimeUs lms = 0;
        ReadyMessageRef msg;
    };
    struct Greater {
        bool operator()(const Entry& a, const Entry& b) const;
    };
    std::map<JobId, DAGUrgencyTable> tables_;
    std::priority_queue<Entry, std::vector<Entry>, Greater> heap_;
    std::map<std::tuple<JobId, TaskId, TaskId>, ReadyMessageRef> active_;
};

// ============================================================================
// Proposed Hypotheses: P1-Core / P1-Backlog & P2-Hybrid
// ============================================================================
// NOTE: Framed strictly as testable research hypotheses, NOT claimed optimal
// or proven novel.

class BranchAdaptiveSharedState {
public:
    void reset();
    void register_job(const DAG& dag, BitsPerSec bandwidth_bps,
                      CommMode comm_mode = CommMode::AlwaysNetwork);
    void update_on_branch(JobId job_id, const DAG& dag, BitsPerSec bandwidth_bps,
                          const std::set<std::pair<TaskId, TaskId>>& pruned_edges,
                          const std::set<TaskId>& pruned_tasks,
                          CommMode comm_mode = CommMode::AlwaysNetwork);
    const DAGUrgencyTable& table(JobId job_id) const;
    std::uint64_t version(JobId job_id) const;

private:
    std::map<JobId, DAGUrgencyTable> tables_;
    std::map<JobId, std::uint64_t> versions_;
};

class BranchAdaptiveCPUScheduler : public ICPUScheduler {
public:
    // alpha must be finite and >= 0.0 (throws std::invalid_argument otherwise).
    explicit BranchAdaptiveCPUScheduler(double alpha = 0.0,
                                        BranchAdaptiveSharedState* shared = nullptr);

    double alpha() const { return alpha_; }
    TimeUs estimated_backlog_us(TaskId task_id, JobId job_id) const;
    double dispatch_key(const ReadyTaskRef& ref) const;

    void reset() override;
    void on_job_registered(const DAG& dag, BitsPerSec bandwidth_bps,
                           CommMode comm_mode = CommMode::AlwaysNetwork) override;
    void on_branch_resolved(
        JobId job_id,
        const DAG& dag,
        BitsPerSec bandwidth_bps,
        const std::set<std::pair<TaskId, TaskId>>& pruned_edges,
        const std::set<TaskId>& pruned_tasks,
        CommMode comm_mode = CommMode::AlwaysNetwork) override;
    void on_network_state_update(const NetworkBacklogView& view) override;
    void on_task_ready(const ReadyTaskRef& task) override;
    bool has_ready_tasks() const override;
    std::optional<ReadyTaskRef> select_next_task(TimeUs now_us) override;
    bool is_higher_priority(const ReadyTaskRef& candidate,
                            const ReadyTaskRef& running) const override;

protected:
    const DAGUrgencyTable& table_for(JobId job_id) const;

private:
    struct HeapEntry {
        TimeUs lst = 0;
        std::uint64_t version = 0;
        ReadyTaskRef task;
    };
    struct HeapGreater {
        bool operator()(const HeapEntry& a, const HeapEntry& b) const;
    };
    void discard_stale_top();

    double alpha_ = 0.0;
    BranchAdaptiveSharedState owned_state_;
    BranchAdaptiveSharedState* state_ = nullptr;
    NetworkBacklogView backlog_;
    // O(log N) versioned heap used when alpha == 0.0 (P1-Core).
    std::priority_queue<HeapEntry, std::vector<HeapEntry>, HeapGreater> heap_;
    std::map<JobId, std::uint64_t> local_versions_;
    std::map<std::pair<JobId, TaskId>, ReadyTaskRef> active_tasks_;
    // Vector used only when alpha > 0.0 (Q_net changes dynamically every tick).
    std::vector<ReadyTaskRef> ready_backlog_;
};

class BranchAdaptiveNetworkScheduler : public INetworkScheduler {
public:
    explicit BranchAdaptiveNetworkScheduler(BranchAdaptiveSharedState* shared = nullptr);

    void reset() override;
    void on_job_registered(const DAG& dag, BitsPerSec bandwidth_bps,
                           CommMode comm_mode = CommMode::AlwaysNetwork) override;
    void on_branch_resolved(
        JobId job_id,
        const DAG& dag,
        BitsPerSec bandwidth_bps,
        const std::set<std::pair<TaskId, TaskId>>& pruned_edges,
        const std::set<TaskId>& pruned_tasks,
        CommMode comm_mode = CommMode::AlwaysNetwork) override;
    void on_message_ready(const ReadyMessageRef& msg) override;
    bool has_ready_messages() const override;
    std::optional<ReadyMessageRef> select_next_message(TimeUs now_us) override;
    std::vector<ReadyMessageRef> pending_messages() const override;

private:
    struct HeapEntry {
        TimeUs lms = 0;
        std::uint64_t version = 0;
        ReadyMessageRef msg;
    };
    struct HeapGreater {
        bool operator()(const HeapEntry& a, const HeapEntry& b) const;
    };
    const DAGUrgencyTable& table_for(JobId job_id) const;
    void discard_stale_top();

    BranchAdaptiveSharedState owned_state_;
    BranchAdaptiveSharedState* state_ = nullptr;
    std::priority_queue<HeapEntry, std::vector<HeapEntry>, HeapGreater> heap_;
    std::map<JobId, std::uint64_t> local_versions_;
    std::map<std::tuple<JobId, TaskId, TaskId>, ReadyMessageRef> active_;
};

// Congestion signal used by P2-Hybrid / P3-TimeHybrid.
enum class HybridMetric : std::uint8_t {
    QueueCount = 0,     // Queued message count (P2-Hybrid)
    BacklogTimeUs = 1   // Estimated per-channel drain time in microseconds (P3-TimeHybrid)
};

// P2-Hybrid / P3-TimeHybrid: Channel-Normalized Congestion-Adaptive Co-Scheduler
// with Hysteresis and O(log N) dual heaps.
// Switches between branch-adaptive LST^dyn / LMS^dyn (unsaturated) and job-level
// absolute deadline d_k (congested), using:
//   QueueCount:    enter = k * max(1, num_channels), exit = max(1, enter / 2)
//   BacklogTimeUs: enter = k (us/channel),           exit = max(1, k / 2)
class HybridCongestionCPUScheduler : public ICPUScheduler {
public:
    explicit HybridCongestionCPUScheduler(std::size_t per_channel_threshold = 4,
                                          BranchAdaptiveSharedState* shared = nullptr,
                                          HybridMetric metric = HybridMetric::QueueCount);

    HybridMetric metric() const { return metric_; }
    std::size_t enter_threshold() const;
    std::size_t exit_threshold() const;
    std::size_t congestion_threshold() const { return enter_threshold(); }
    bool is_congested() const { return congested_; }

    void reset() override;
    void on_job_registered(const DAG& dag, BitsPerSec bandwidth_bps,
                           CommMode comm_mode = CommMode::AlwaysNetwork) override;
    void on_branch_resolved(
        JobId job_id,
        const DAG& dag,
        BitsPerSec bandwidth_bps,
        const std::set<std::pair<TaskId, TaskId>>& pruned_edges,
        const std::set<TaskId>& pruned_tasks,
        CommMode comm_mode = CommMode::AlwaysNetwork) override;
    void on_network_state_update(const NetworkBacklogView& view) override;
    void on_task_ready(const ReadyTaskRef& task) override;
    bool has_ready_tasks() const override;
    std::optional<ReadyTaskRef> select_next_task(TimeUs now_us) override;
    bool is_higher_priority(const ReadyTaskRef& candidate,
                            const ReadyTaskRef& running) const override;

private:
    struct LstEntry {
        TimeUs lst = 0;
        std::uint64_t version = 0;
        ReadyTaskRef task;
    };
    struct LstGreater {
        bool operator()(const LstEntry& a, const LstEntry& b) const;
    };
    struct EdfEntry {
        ReadyTaskRef task;
    };
    struct EdfGreater {
        bool operator()(const EdfEntry& a, const EdfEntry& b) const;
    };
    const DAGUrgencyTable& table_for(JobId job_id) const;
    void update_congestion_state(std::size_t signal);
    void discard_stale_lst_top();
    void discard_stale_edf_top();

    std::size_t per_channel_threshold_ = 4;
    HybridMetric metric_ = HybridMetric::QueueCount;
    std::uint32_t num_channels_ = 1;
    std::size_t queued_net_count_ = 0;
    bool congested_ = false;
    BranchAdaptiveSharedState owned_state_;
    BranchAdaptiveSharedState* state_ = nullptr;
    std::priority_queue<LstEntry, std::vector<LstEntry>, LstGreater> lst_heap_;
    std::priority_queue<EdfEntry, std::vector<EdfEntry>, EdfGreater> edf_heap_;
    std::map<JobId, std::uint64_t> local_versions_;
    std::map<std::pair<JobId, TaskId>, ReadyTaskRef> active_tasks_;
};

class HybridCongestionNetworkScheduler : public INetworkScheduler {
public:
    explicit HybridCongestionNetworkScheduler(std::size_t per_channel_threshold = 4,
                                              BranchAdaptiveSharedState* shared = nullptr,
                                              HybridMetric metric = HybridMetric::QueueCount);

    HybridMetric metric() const { return metric_; }
    std::size_t enter_threshold() const;
    std::size_t exit_threshold() const;
    std::size_t congestion_threshold() const { return enter_threshold(); }
    bool is_congested() const { return congested_; }

    void reset() override;
    void on_network_config(std::uint32_t num_channels) override;
    void on_job_registered(const DAG& dag, BitsPerSec bandwidth_bps,
                           CommMode comm_mode = CommMode::AlwaysNetwork) override;
    void on_branch_resolved(
        JobId job_id,
        const DAG& dag,
        BitsPerSec bandwidth_bps,
        const std::set<std::pair<TaskId, TaskId>>& pruned_edges,
        const std::set<TaskId>& pruned_tasks,
        CommMode comm_mode = CommMode::AlwaysNetwork) override;
    void on_message_ready(const ReadyMessageRef& msg) override;
    bool has_ready_messages() const override;
    std::optional<ReadyMessageRef> select_next_message(TimeUs now_us) override;
    std::vector<ReadyMessageRef> pending_messages() const override;

private:
    struct LmsEntry {
        TimeUs lms = 0;
        std::uint64_t version = 0;
        ReadyMessageRef msg;
    };
    struct LmsGreater {
        bool operator()(const LmsEntry& a, const LmsEntry& b) const;
    };
    struct EdfEntry {
        ReadyMessageRef msg;
    };
    struct EdfGreater {
        bool operator()(const EdfEntry& a, const EdfEntry& b) const;
    };
    const DAGUrgencyTable& table_for(JobId job_id) const;
    std::size_t current_signal() const;
    void update_congestion_state(std::size_t signal);
    void discard_stale_lms_top();
    void discard_stale_edf_top();

    std::size_t per_channel_threshold_ = 4;
    HybridMetric metric_ = HybridMetric::QueueCount;
    std::uint32_t num_channels_ = 1;
    BitsPerSec bandwidth_bps_ = 0;
    TimeUs queued_ser_us_ = 0;
    bool congested_ = false;
    BranchAdaptiveSharedState owned_state_;
    BranchAdaptiveSharedState* state_ = nullptr;
    std::priority_queue<LmsEntry, std::vector<LmsEntry>, LmsGreater> lms_heap_;
    std::priority_queue<EdfEntry, std::vector<EdfEntry>, EdfGreater> edf_heap_;
    std::map<JobId, std::uint64_t> local_versions_;
    std::map<std::tuple<JobId, TaskId, TaskId>, ReadyMessageRef> active_;
};

// P4-Hetero: Slack-Preserving Heterogeneous Co-Scheduler.
// Uses branch-adaptive LST^dyn(v) priority and preserves fast BIG cores for
// tight-slack tasks by placing slack-rich tasks on the slowest idle core that
// still satisfies now_us + ceil(C_v * 100 / speed_pct) <= LCT^dyn(v).
class HeteroAwareCPUScheduler : public BranchAdaptiveCPUScheduler {
public:
    explicit HeteroAwareCPUScheduler(double alpha = 0.0,
                                     BranchAdaptiveSharedState* shared = nullptr)
        : BranchAdaptiveCPUScheduler(alpha, shared) {}

    std::optional<CoreId> select_core(
        const ReadyTaskRef& task,
        const std::vector<CoreId>& idle_cores,
        const std::vector<std::uint32_t>& core_speeds_pct,
        TimeUs now_us) const override;
};

// P5-Energy: Slack-Reclaiming Energy-Aware Co-Scheduler.
// Uses branch-adaptive LST^dyn(v) priority and always places tasks on the
// slowest idle core satisfying now_us + ceil(C_v * 100 / speed_pct) <= LCT^dyn(v),
// trading slack for cubic CMOS energy savings even when no other task is queued.
class EnergyAwareCPUScheduler : public BranchAdaptiveCPUScheduler {
public:
    explicit EnergyAwareCPUScheduler(double alpha = 0.0,
                                     BranchAdaptiveSharedState* shared = nullptr)
        : BranchAdaptiveCPUScheduler(alpha, shared) {}

    std::optional<CoreId> select_core(
        const ReadyTaskRef& task,
        const std::vector<CoreId>& idle_cores,
        const std::vector<std::uint32_t>& core_speeds_pct,
        TimeUs now_us) const override;
};

// P6-Weighted: Criticality/Weight-Aware Branch-Adaptive Co-Scheduler.
// Scales urgency slack by job_weight (higher weight = smaller dispatch key).
class WeightedBranchAdaptiveCPUScheduler : public ICPUScheduler {
public:
    explicit WeightedBranchAdaptiveCPUScheduler(BranchAdaptiveSharedState* shared = nullptr);

    double dispatch_key(const ReadyTaskRef& ref, TimeUs now_us) const;

    void reset() override;
    void on_job_registered(const DAG& dag, BitsPerSec bandwidth_bps,
                           CommMode comm_mode = CommMode::AlwaysNetwork) override;
    void on_branch_resolved(
        JobId job_id,
        const DAG& dag,
        BitsPerSec bandwidth_bps,
        const std::set<std::pair<TaskId, TaskId>>& pruned_edges,
        const std::set<TaskId>& pruned_tasks,
        CommMode comm_mode = CommMode::AlwaysNetwork) override;
    void on_task_ready(const ReadyTaskRef& task) override;
    bool has_ready_tasks() const override;
    std::optional<ReadyTaskRef> select_next_task(TimeUs now_us) override;
    bool is_higher_priority(const ReadyTaskRef& candidate,
                            const ReadyTaskRef& running) const override;

private:
    BranchAdaptiveSharedState owned_state_;
    BranchAdaptiveSharedState* state_ = nullptr;
    std::vector<ReadyTaskRef> ready_;
};

class WeightedBranchAdaptiveNetworkScheduler : public INetworkScheduler {
public:
    explicit WeightedBranchAdaptiveNetworkScheduler(BranchAdaptiveSharedState* shared = nullptr);

    double dispatch_key(const ReadyMessageRef& msg, TimeUs now_us) const;

    void reset() override;
    void on_job_registered(const DAG& dag, BitsPerSec bandwidth_bps,
                           CommMode comm_mode = CommMode::AlwaysNetwork) override;
    void on_branch_resolved(
        JobId job_id,
        const DAG& dag,
        BitsPerSec bandwidth_bps,
        const std::set<std::pair<TaskId, TaskId>>& pruned_edges,
        const std::set<TaskId>& pruned_tasks,
        CommMode comm_mode = CommMode::AlwaysNetwork) override;
    void on_message_ready(const ReadyMessageRef& msg) override;
    bool has_ready_messages() const override;
    std::optional<ReadyMessageRef> select_next_message(TimeUs now_us) override;
    std::vector<ReadyMessageRef> pending_messages() const override;

private:
    BranchAdaptiveSharedState owned_state_;
    BranchAdaptiveSharedState* state_ = nullptr;
    std::map<std::tuple<JobId, TaskId, TaskId>, ReadyMessageRef> active_;
};

}  // namespace sim
