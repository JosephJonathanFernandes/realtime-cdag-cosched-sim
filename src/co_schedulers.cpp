#include "sim/co_schedulers.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>

namespace sim {

namespace {

bool task_tie_break_less(const ReadyTaskRef& a, const ReadyTaskRef& b) {
    if (a.ready_time_us != b.ready_time_us) {
        return a.ready_time_us < b.ready_time_us;
    }
    if (a.job_id != b.job_id) {
        return a.job_id < b.job_id;
    }
    if (a.task_id != b.task_id) {
        return a.task_id < b.task_id;
    }
    return a.enqueue_seq < b.enqueue_seq;
}

bool msg_tie_break_less(const ReadyMessageRef& a, const ReadyMessageRef& b) {
    if (a.ready_time_us != b.ready_time_us) {
        return a.ready_time_us < b.ready_time_us;
    }
    if (a.job_id != b.job_id) {
        return a.job_id < b.job_id;
    }
    if (a.src_task_id != b.src_task_id) {
        return a.src_task_id < b.src_task_id;
    }
    if (a.dst_task_id != b.dst_task_id) {
        return a.dst_task_id < b.dst_task_id;
    }
    return a.enqueue_seq < b.enqueue_seq;
}

template <typename T, typename LessFn>
std::optional<T> pop_best(std::vector<T>& items, LessFn less_fn) {
    if (items.empty()) {
        return std::nullopt;
    }
    std::size_t best_idx = 0;
    for (std::size_t i = 1; i < items.size(); ++i) {
        if (less_fn(items[i], items[best_idx])) {
            best_idx = i;
        }
    }
    T chosen = items[best_idx];
    items.erase(items.begin() + static_cast<std::ptrdiff_t>(best_idx));
    return chosen;
}

}  // namespace

// ============================================================================
// B2: EDFNetworkScheduler
// ============================================================================

void EDFNetworkScheduler::reset() { ready_.clear(); }
void EDFNetworkScheduler::on_message_ready(const ReadyMessageRef& msg) { ready_.push_back(msg); }
bool EDFNetworkScheduler::has_ready_messages() const { return !ready_.empty(); }
std::vector<ReadyMessageRef> EDFNetworkScheduler::pending_messages() const { return ready_; }

std::optional<ReadyMessageRef> EDFNetworkScheduler::select_next_message(TimeUs /*now_us*/) {
    return pop_best(ready_, [](const ReadyMessageRef& a, const ReadyMessageRef& b) {
        if (a.job_deadline_us != b.job_deadline_us) {
            return a.job_deadline_us < b.job_deadline_us;
        }
        return msg_tie_break_less(a, b);
    });
}

// ============================================================================
// B3: CriticalPathCPUScheduler / CriticalPathNetworkScheduler
// ============================================================================

void CriticalPathCPUScheduler::reset() {
    tables_.clear();
    ready_.clear();
}

void CriticalPathCPUScheduler::on_job_registered(const DAG& dag, BitsPerSec bw,
                                                 CommMode cm) {
    tables_[dag.job_id()] = compute_dag_urgency(dag, bw, {}, {}, cm);
}

void CriticalPathCPUScheduler::on_task_ready(const ReadyTaskRef& task) { ready_.push_back(task); }
bool CriticalPathCPUScheduler::has_ready_tasks() const { return !ready_.empty(); }

std::optional<ReadyTaskRef> CriticalPathCPUScheduler::select_next_task(TimeUs /*now_us*/) {
    return pop_best(ready_, [this](const ReadyTaskRef& a, const ReadyTaskRef& b) {
        const TimeUs wa = tables_.at(a.job_id).tasks.at(a.task_id).w_rem_us;
        const TimeUs wb = tables_.at(b.job_id).tasks.at(b.task_id).w_rem_us;
        if (wa != wb) {
            return wa > wb;  // Larger remaining critical path first.
        }
        return task_tie_break_less(a, b);
    });
}

bool CriticalPathCPUScheduler::is_higher_priority(const ReadyTaskRef& candidate,
                                                  const ReadyTaskRef& running) const {
    return tables_.at(candidate.job_id).tasks.at(candidate.task_id).w_rem_us >
           tables_.at(running.job_id).tasks.at(running.task_id).w_rem_us;
}

void CriticalPathNetworkScheduler::reset() {
    tables_.clear();
    ready_.clear();
}

void CriticalPathNetworkScheduler::on_job_registered(const DAG& dag, BitsPerSec bw,
                                                     CommMode cm) {
    tables_[dag.job_id()] = compute_dag_urgency(dag, bw, {}, {}, cm);
}

void CriticalPathNetworkScheduler::on_message_ready(const ReadyMessageRef& msg) {
    ready_.push_back(msg);
}

bool CriticalPathNetworkScheduler::has_ready_messages() const { return !ready_.empty(); }

std::vector<ReadyMessageRef> CriticalPathNetworkScheduler::pending_messages() const {
    return ready_;
}

std::optional<ReadyMessageRef> CriticalPathNetworkScheduler::select_next_message(
    TimeUs /*now_us*/) {
    return pop_best(ready_, [this](const ReadyMessageRef& a, const ReadyMessageRef& b) {
        const TimeUs wa =
            tables_.at(a.job_id).edges.at({a.src_task_id, a.dst_task_id}).w_rem_us;
        const TimeUs wb =
            tables_.at(b.job_id).edges.at({b.src_task_id, b.dst_task_id}).w_rem_us;
        if (wa != wb) {
            return wa > wb;
        }
        return msg_tie_break_less(a, b);
    });
}

// ============================================================================
// B4: HighestLevelCPUScheduler
// ============================================================================

void HighestLevelCPUScheduler::reset() {
    tables_.clear();
    ready_.clear();
}

void HighestLevelCPUScheduler::on_job_registered(const DAG& dag, BitsPerSec bw,
                                                 CommMode cm) {
    tables_[dag.job_id()] = compute_dag_urgency(dag, bw, {}, {}, cm);
}

void HighestLevelCPUScheduler::on_task_ready(const ReadyTaskRef& task) { ready_.push_back(task); }
bool HighestLevelCPUScheduler::has_ready_tasks() const { return !ready_.empty(); }

std::optional<ReadyTaskRef> HighestLevelCPUScheduler::select_next_task(TimeUs /*now_us*/) {
    return pop_best(ready_, [this](const ReadyTaskRef& a, const ReadyTaskRef& b) {
        const auto la = tables_.at(a.job_id).tasks.at(a.task_id).hop_level;
        const auto lb = tables_.at(b.job_id).tasks.at(b.task_id).hop_level;
        if (la != lb) {
            return la > lb;
        }
        return task_tie_break_less(a, b);
    });
}

bool HighestLevelCPUScheduler::is_higher_priority(const ReadyTaskRef& candidate,
                                                  const ReadyTaskRef& running) const {
    return tables_.at(candidate.job_id).tasks.at(candidate.task_id).hop_level >
           tables_.at(running.job_id).tasks.at(running.task_id).hop_level;
}

// ============================================================================
// B5: StaticCAECPUScheduler / StaticCAENetworkScheduler
// ============================================================================

void StaticCAECPUScheduler::reset() {
    tables_.clear();
    ready_.clear();
}

void StaticCAECPUScheduler::on_job_registered(const DAG& dag, BitsPerSec bw,
                                              CommMode cm) {
    tables_[dag.job_id()] = compute_dag_urgency(dag, bw, {}, {}, cm);
}

void StaticCAECPUScheduler::on_task_ready(const ReadyTaskRef& task) { ready_.push_back(task); }
bool StaticCAECPUScheduler::has_ready_tasks() const { return !ready_.empty(); }

std::optional<ReadyTaskRef> StaticCAECPUScheduler::select_next_task(TimeUs /*now_us*/) {
    return pop_best(ready_, [this](const ReadyTaskRef& a, const ReadyTaskRef& b) {
        const TimeUs la = tables_.at(a.job_id).tasks.at(a.task_id).lst_us;
        const TimeUs lb = tables_.at(b.job_id).tasks.at(b.task_id).lst_us;
        if (la != lb) {
            return la < lb;
        }
        return task_tie_break_less(a, b);
    });
}

bool StaticCAECPUScheduler::is_higher_priority(const ReadyTaskRef& candidate,
                                               const ReadyTaskRef& running) const {
    return tables_.at(candidate.job_id).tasks.at(candidate.task_id).lst_us <
           tables_.at(running.job_id).tasks.at(running.task_id).lst_us;
}

void StaticCAENetworkScheduler::reset() {
    tables_.clear();
    ready_.clear();
}

void StaticCAENetworkScheduler::on_job_registered(const DAG& dag, BitsPerSec bw,
                                                  CommMode cm) {
    tables_[dag.job_id()] = compute_dag_urgency(dag, bw, {}, {}, cm);
}

void StaticCAENetworkScheduler::on_message_ready(const ReadyMessageRef& msg) {
    ready_.push_back(msg);
}

bool StaticCAENetworkScheduler::has_ready_messages() const { return !ready_.empty(); }
std::vector<ReadyMessageRef> StaticCAENetworkScheduler::pending_messages() const { return ready_; }

std::optional<ReadyMessageRef> StaticCAENetworkScheduler::select_next_message(
    TimeUs /*now_us*/) {
    return pop_best(ready_, [this](const ReadyMessageRef& a, const ReadyMessageRef& b) {
        const TimeUs la =
            tables_.at(a.job_id).edges.at({a.src_task_id, a.dst_task_id}).lms_us;
        const TimeUs lb =
            tables_.at(b.job_id).edges.at({b.src_task_id, b.dst_task_id}).lms_us;
        if (la != lb) {
            return la < lb;
        }
        return msg_tie_break_less(a, b);
    });
}

// ============================================================================
// P1: BranchAdaptiveSharedState, CPU & Network Schedulers
// ============================================================================

void BranchAdaptiveSharedState::reset() {
    tables_.clear();
}

void BranchAdaptiveSharedState::register_job(const DAG& dag, BitsPerSec bw,
                                             CommMode cm) {
    tables_[dag.job_id()] = compute_dag_urgency(dag, bw, {}, {}, cm);
}

void BranchAdaptiveSharedState::update_on_branch(
    JobId job_id, const DAG& dag, BitsPerSec bw,
    const std::set<std::pair<TaskId, TaskId>>& pruned_edges,
    const std::set<TaskId>& pruned_tasks,
    CommMode cm) {
    tables_[job_id] = compute_dag_urgency(dag, bw, pruned_edges, pruned_tasks, cm);
}

const DAGUrgencyTable& BranchAdaptiveSharedState::table(JobId job_id) const {
    return tables_.at(job_id);
}

BranchAdaptiveCPUScheduler::BranchAdaptiveCPUScheduler(double alpha,
                                                       BranchAdaptiveSharedState* shared)
    : alpha_(alpha), state_(shared ? shared : &owned_state_) {
    if (std::isnan(alpha_) || std::isinf(alpha_) || alpha_ < 0.0) {
        throw std::invalid_argument(
            "BranchAdaptiveCPUScheduler alpha must be finite and >= 0.0.");
    }
}

void BranchAdaptiveCPUScheduler::reset() {
    if (state_ == &owned_state_) {
        owned_state_.reset();
    } else {
        state_->reset();
    }
    backlog_ = NetworkBacklogView{};
    ready_.clear();
}

void BranchAdaptiveCPUScheduler::on_job_registered(const DAG& dag, BitsPerSec bw,
                                                   CommMode cm) {
    state_->register_job(dag, bw, cm);
}

void BranchAdaptiveCPUScheduler::on_branch_resolved(
    JobId job_id, const DAG& dag, BitsPerSec bw,
    const std::set<std::pair<TaskId, TaskId>>& pruned_edges,
    const std::set<TaskId>& pruned_tasks,
    CommMode cm) {
    state_->update_on_branch(job_id, dag, bw, pruned_edges, pruned_tasks, cm);
}

void BranchAdaptiveCPUScheduler::on_network_state_update(const NetworkBacklogView& view) {
    backlog_ = view;
}

const DAGUrgencyTable& BranchAdaptiveCPUScheduler::table_for(JobId job_id) const {
    return state_->table(job_id);
}

TimeUs BranchAdaptiveCPUScheduler::estimated_backlog_us(TaskId task_id,
                                                        JobId job_id) const {
    const DAGUrgencyTable& tbl = table_for(job_id);
    const auto out_it = tbl.most_urgent_outgoing_edge.find(task_id);
    if (out_it == tbl.most_urgent_outgoing_edge.end()) {
        return 0;  // Sink task or no active outgoing edges.
    }
    const TimeUs my_lms = tbl.edges.at(out_it->second).lms_us;
    TimeUs total = backlog_.channel_residual_us;
    for (const QueuedMessageInfo& qm : backlog_.queued_messages) {
        const DAGUrgencyTable& qtbl = table_for(qm.job_id);
        const auto eit = qtbl.edges.find({qm.src_task_id, qm.dst_task_id});
        if (eit != qtbl.edges.end() && eit->second.lms_us <= my_lms) {
            total += qm.ser_time_us;
        }
    }
    return total;
}

double BranchAdaptiveCPUScheduler::dispatch_key(const ReadyTaskRef& ref) const {
    const TimeUs lst = table_for(ref.job_id).tasks.at(ref.task_id).lst_us;
    if (alpha_ == 0.0) {
        return static_cast<double>(lst);
    }
    const TimeUs q_net = estimated_backlog_us(ref.task_id, ref.job_id);
    return static_cast<double>(lst) - alpha_ * static_cast<double>(q_net);
}

void BranchAdaptiveCPUScheduler::on_task_ready(const ReadyTaskRef& task) {
    ready_.push_back(task);
}

bool BranchAdaptiveCPUScheduler::has_ready_tasks() const { return !ready_.empty(); }

std::optional<ReadyTaskRef> BranchAdaptiveCPUScheduler::select_next_task(TimeUs /*now_us*/) {
    if (alpha_ == 0.0) {
        // Exact integer comparison for P1-Core (zero floating-point rounding).
        return pop_best(ready_, [this](const ReadyTaskRef& a, const ReadyTaskRef& b) {
            const TimeUs la = table_for(a.job_id).tasks.at(a.task_id).lst_us;
            const TimeUs lb = table_for(b.job_id).tasks.at(b.task_id).lst_us;
            if (la != lb) {
                return la < lb;
            }
            return task_tie_break_less(a, b);
        });
    }
    return pop_best(ready_, [this](const ReadyTaskRef& a, const ReadyTaskRef& b) {
        const double ka = dispatch_key(a);
        const double kb = dispatch_key(b);
        if (ka != kb) {
            return ka < kb;
        }
        return task_tie_break_less(a, b);
    });
}

bool BranchAdaptiveCPUScheduler::is_higher_priority(const ReadyTaskRef& candidate,
                                                    const ReadyTaskRef& running) const {
    if (alpha_ == 0.0) {
        return table_for(candidate.job_id).tasks.at(candidate.task_id).lst_us <
               table_for(running.job_id).tasks.at(running.task_id).lst_us;
    }
    return dispatch_key(candidate) < dispatch_key(running);
}

BranchAdaptiveNetworkScheduler::BranchAdaptiveNetworkScheduler(
    BranchAdaptiveSharedState* shared)
    : state_(shared ? shared : &owned_state_) {}

void BranchAdaptiveNetworkScheduler::reset() {
    if (state_ == &owned_state_) {
        owned_state_.reset();
    } else {
        state_->reset();
    }
    ready_.clear();
}

void BranchAdaptiveNetworkScheduler::on_job_registered(const DAG& dag, BitsPerSec bw,
                                                       CommMode cm) {
    state_->register_job(dag, bw, cm);
}

void BranchAdaptiveNetworkScheduler::on_branch_resolved(
    JobId job_id, const DAG& dag, BitsPerSec bw,
    const std::set<std::pair<TaskId, TaskId>>& pruned_edges,
    const std::set<TaskId>& pruned_tasks,
    CommMode cm) {
    state_->update_on_branch(job_id, dag, bw, pruned_edges, pruned_tasks, cm);
}

const DAGUrgencyTable& BranchAdaptiveNetworkScheduler::table_for(JobId job_id) const {
    return state_->table(job_id);
}

void BranchAdaptiveNetworkScheduler::on_message_ready(const ReadyMessageRef& msg) {
    ready_.push_back(msg);
}

bool BranchAdaptiveNetworkScheduler::has_ready_messages() const { return !ready_.empty(); }

std::vector<ReadyMessageRef> BranchAdaptiveNetworkScheduler::pending_messages() const {
    return ready_;
}

std::optional<ReadyMessageRef> BranchAdaptiveNetworkScheduler::select_next_message(
    TimeUs /*now_us*/) {
    return pop_best(ready_, [this](const ReadyMessageRef& a, const ReadyMessageRef& b) {
        const TimeUs la =
            table_for(a.job_id).edges.at({a.src_task_id, a.dst_task_id}).lms_us;
        const TimeUs lb =
            table_for(b.job_id).edges.at({b.src_task_id, b.dst_task_id}).lms_us;
        if (la != lb) {
            return la < lb;
        }
        return msg_tie_break_less(a, b);
    });
}

}  // namespace sim
