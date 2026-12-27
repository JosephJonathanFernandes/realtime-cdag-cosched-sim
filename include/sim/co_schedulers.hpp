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

private:
    struct HeapEntry {
        TimeUs lst = 0;
        std::uint64_t version = 0;
        ReadyTaskRef task;
    };
    struct HeapGreater {
        bool operator()(const HeapEntry& a, const HeapEntry& b) const;
    };
    const DAGUrgencyTable& table_for(JobId job_id) const;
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

// P2-Hybrid: Congestion-Adaptive Co-Scheduler.
// Switches between branch-adaptive LST^dyn / LMS^dyn (when network queue < threshold)
// and job-level absolute deadline d_k (when network queue >= threshold) to combine
// unsaturated P1-Core gains with saturated B2 stability.
class HybridCongestionCPUScheduler : public ICPUScheduler {
public:
    explicit HybridCongestionCPUScheduler(std::size_t congestion_threshold = 4,
                                          BranchAdaptiveSharedState* shared = nullptr);

    std::size_t congestion_threshold() const { return threshold_; }
    bool is_congested() const { return queued_net_count_ >= threshold_; }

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
    const DAGUrgencyTable& table_for(JobId job_id) const;

    std::size_t threshold_ = 4;
    std::size_t queued_net_count_ = 0;
    BranchAdaptiveSharedState owned_state_;
    BranchAdaptiveSharedState* state_ = nullptr;
    std::vector<ReadyTaskRef> ready_;
};

class HybridCongestionNetworkScheduler : public INetworkScheduler {
public:
    explicit HybridCongestionNetworkScheduler(std::size_t congestion_threshold = 4,
                                              BranchAdaptiveSharedState* shared = nullptr);

    std::size_t congestion_threshold() const { return threshold_; }
    bool is_congested() const { return active_.size() >= threshold_; }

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
    const DAGUrgencyTable& table_for(JobId job_id) const;

    std::size_t threshold_ = 4;
    BranchAdaptiveSharedState owned_state_;
    BranchAdaptiveSharedState* state_ = nullptr;
    std::map<std::tuple<JobId, TaskId, TaskId>, ReadyMessageRef> active_;
};

}  // namespace sim
