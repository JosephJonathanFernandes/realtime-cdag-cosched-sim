#pragma once

#include <map>
#include <optional>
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
// simulator's non-preemptive, shared-channel execution model. They are NOT
// claimed to be faithful reproductions of preemptive/offline papers or optimal.

// B2 (Network): Global EDF network message scheduler.
class EDFNetworkScheduler : public INetworkScheduler {
public:
    void reset() override;
    void on_message_ready(const ReadyMessageRef& msg) override;
    bool has_ready_messages() const override;
    std::optional<ReadyMessageRef> select_next_message(TimeUs now_us) override;
    std::vector<ReadyMessageRef> pending_messages() const override;

private:
    std::vector<ReadyMessageRef> ready_;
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
    std::map<JobId, DAGUrgencyTable> tables_;
    std::vector<ReadyTaskRef> ready_;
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
    std::map<JobId, DAGUrgencyTable> tables_;
    std::vector<ReadyMessageRef> ready_;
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
    std::map<JobId, DAGUrgencyTable> tables_;
    std::vector<ReadyTaskRef> ready_;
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
    std::map<JobId, DAGUrgencyTable> tables_;
    std::vector<ReadyTaskRef> ready_;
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
    std::map<JobId, DAGUrgencyTable> tables_;
    std::vector<ReadyMessageRef> ready_;
};

// ============================================================================
// Proposed Hypothesis: Branch-Adaptive Co-Scheduling (P1-Core & P1-Backlog)
// ============================================================================
// NOTE: Framed strictly as a testable research hypothesis, NOT claimed optimal
// or proven novel.
//   - P1-Core    (alpha == 0.0): exact integer LST^dyn(v) and LMS^dyn(e).
//   - P1-Backlog (alpha >  0.0): LST^dyn(v) - alpha * Q_net(t, v).
//     Q_net(t, v) = 0 for sinks; otherwise channel_residual_us + sum(T_ser(e'))
//     for queued messages e' with LMS^dyn(e') <= LMS^dyn(e*(v)).
//     (Shared urgency state lets CPU read current dynamic edge LMS values.)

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

private:
    std::map<JobId, DAGUrgencyTable> tables_;
};

class BranchAdaptiveCPUScheduler : public ICPUScheduler {
public:
    // alpha must be >= 0.0 (throws std::invalid_argument otherwise).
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
    const DAGUrgencyTable& table_for(JobId job_id) const;

    double alpha_ = 0.0;
    BranchAdaptiveSharedState owned_state_;
    BranchAdaptiveSharedState* state_ = nullptr;
    NetworkBacklogView backlog_;
    std::vector<ReadyTaskRef> ready_;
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
    const DAGUrgencyTable& table_for(JobId job_id) const;

    BranchAdaptiveSharedState owned_state_;
    BranchAdaptiveSharedState* state_ = nullptr;
    std::vector<ReadyMessageRef> ready_;
};

}  // namespace sim
