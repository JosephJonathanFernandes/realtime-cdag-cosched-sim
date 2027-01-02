#include "sim/co_schedulers.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <tuple>

#include "sim/network_manager.hpp"

namespace sim {

namespace {

std::tuple<JobId, TaskId, TaskId> msg_key(const ReadyMessageRef& m) {
    return std::make_tuple(m.job_id, m.src_task_id, m.dst_task_id);
}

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

std::vector<ReadyMessageRef> active_to_vec(
    const std::map<std::tuple<JobId, TaskId, TaskId>, ReadyMessageRef>& active) {
    std::vector<ReadyMessageRef> out;
    out.reserve(active.size());
    for (const auto& kv : active) {
        out.push_back(kv.second);
    }
    return out;
}

}  // namespace

// ============================================================================
// B2: EDFNetworkScheduler (O(log N) heap)
// ============================================================================

bool EDFNetworkScheduler::Greater::operator()(const Entry& a, const Entry& b) const {
    if (a.msg.job_deadline_us != b.msg.job_deadline_us) {
        return a.msg.job_deadline_us > b.msg.job_deadline_us;
    }
    return msg_tie_break_less(b.msg, a.msg);
}

void EDFNetworkScheduler::reset() {
    heap_ = {};
    active_.clear();
}

void EDFNetworkScheduler::on_message_ready(const ReadyMessageRef& msg) {
    active_[msg_key(msg)] = msg;
    heap_.push(Entry{msg});
}

bool EDFNetworkScheduler::has_ready_messages() const { return !active_.empty(); }
std::vector<ReadyMessageRef> EDFNetworkScheduler::pending_messages() const {
    return active_to_vec(active_);
}

std::optional<ReadyMessageRef> EDFNetworkScheduler::select_next_message(
    TimeUs /*now_us*/) {
    if (heap_.empty()) {
        return std::nullopt;
    }
    const ReadyMessageRef next = heap_.top().msg;
    heap_.pop();
    active_.erase(msg_key(next));
    return next;
}

// ============================================================================
// B3: CriticalPathCPUScheduler / CriticalPathNetworkScheduler (O(log N) heap)
// ============================================================================

bool CriticalPathCPUScheduler::Greater::operator()(const Entry& a,
                                                   const Entry& b) const {
    if (a.w_rem != b.w_rem) {
        return a.w_rem < b.w_rem;  // Larger W_rem first.
    }
    return task_tie_break_less(b.task, a.task);
}

void CriticalPathCPUScheduler::reset() {
    tables_.clear();
    heap_ = {};
}

void CriticalPathCPUScheduler::on_job_registered(const DAG& dag, BitsPerSec bw,
                                                 CommMode cm) {
    tables_[dag.job_id()] = compute_dag_urgency(dag, bw, {}, {}, cm);
}

void CriticalPathCPUScheduler::on_task_ready(const ReadyTaskRef& task) {
    const TimeUs w = tables_.at(task.job_id).tasks.at(task.task_id).w_rem_us;
    heap_.push(Entry{w, task});
}

bool CriticalPathCPUScheduler::has_ready_tasks() const { return !heap_.empty(); }

std::optional<ReadyTaskRef> CriticalPathCPUScheduler::select_next_task(
    TimeUs /*now_us*/) {
    if (heap_.empty()) {
        return std::nullopt;
    }
    const ReadyTaskRef next = heap_.top().task;
    heap_.pop();
    return next;
}

bool CriticalPathCPUScheduler::is_higher_priority(const ReadyTaskRef& candidate,
                                                  const ReadyTaskRef& running) const {
    return tables_.at(candidate.job_id).tasks.at(candidate.task_id).w_rem_us >
           tables_.at(running.job_id).tasks.at(running.task_id).w_rem_us;
}

bool CriticalPathNetworkScheduler::Greater::operator()(const Entry& a,
                                                       const Entry& b) const {
    if (a.w_rem != b.w_rem) {
        return a.w_rem < b.w_rem;
    }
    return msg_tie_break_less(b.msg, a.msg);
}

void CriticalPathNetworkScheduler::reset() {
    tables_.clear();
    heap_ = {};
    active_.clear();
}

void CriticalPathNetworkScheduler::on_job_registered(const DAG& dag, BitsPerSec bw,
                                                     CommMode cm) {
    tables_[dag.job_id()] = compute_dag_urgency(dag, bw, {}, {}, cm);
}

void CriticalPathNetworkScheduler::on_message_ready(const ReadyMessageRef& msg) {
    const TimeUs w =
        tables_.at(msg.job_id).edges.at({msg.src_task_id, msg.dst_task_id}).w_rem_us;
    active_[msg_key(msg)] = msg;
    heap_.push(Entry{w, msg});
}

bool CriticalPathNetworkScheduler::has_ready_messages() const { return !active_.empty(); }
std::vector<ReadyMessageRef> CriticalPathNetworkScheduler::pending_messages() const {
    return active_to_vec(active_);
}

std::optional<ReadyMessageRef> CriticalPathNetworkScheduler::select_next_message(
    TimeUs /*now_us*/) {
    if (heap_.empty()) {
        return std::nullopt;
    }
    const ReadyMessageRef next = heap_.top().msg;
    heap_.pop();
    active_.erase(msg_key(next));
    return next;
}

// ============================================================================
// B4: HighestLevelCPUScheduler (O(log N) heap)
// ============================================================================

bool HighestLevelCPUScheduler::Greater::operator()(const Entry& a,
                                                   const Entry& b) const {
    if (a.hop_level != b.hop_level) {
        return a.hop_level < b.hop_level;  // Larger hop_level first.
    }
    return task_tie_break_less(b.task, a.task);
}

void HighestLevelCPUScheduler::reset() {
    tables_.clear();
    heap_ = {};
}

void HighestLevelCPUScheduler::on_job_registered(const DAG& dag, BitsPerSec bw,
                                                 CommMode cm) {
    tables_[dag.job_id()] = compute_dag_urgency(dag, bw, {}, {}, cm);
}

void HighestLevelCPUScheduler::on_task_ready(const ReadyTaskRef& task) {
    const std::uint32_t lvl = tables_.at(task.job_id).tasks.at(task.task_id).hop_level;
    heap_.push(Entry{lvl, task});
}

bool HighestLevelCPUScheduler::has_ready_tasks() const { return !heap_.empty(); }

std::optional<ReadyTaskRef> HighestLevelCPUScheduler::select_next_task(
    TimeUs /*now_us*/) {
    if (heap_.empty()) {
        return std::nullopt;
    }
    const ReadyTaskRef next = heap_.top().task;
    heap_.pop();
    return next;
}

bool HighestLevelCPUScheduler::is_higher_priority(const ReadyTaskRef& candidate,
                                                  const ReadyTaskRef& running) const {
    return tables_.at(candidate.job_id).tasks.at(candidate.task_id).hop_level >
           tables_.at(running.job_id).tasks.at(running.task_id).hop_level;
}

// ============================================================================
// B5: StaticCAECPUScheduler / StaticCAENetworkScheduler (O(log N) heap)
// ============================================================================

bool StaticCAECPUScheduler::Greater::operator()(const Entry& a, const Entry& b) const {
    if (a.lst != b.lst) {
        return a.lst > b.lst;  // Smaller LST first.
    }
    return task_tie_break_less(b.task, a.task);
}

void StaticCAECPUScheduler::reset() {
    tables_.clear();
    heap_ = {};
}

void StaticCAECPUScheduler::on_job_registered(const DAG& dag, BitsPerSec bw,
                                              CommMode cm) {
    tables_[dag.job_id()] = compute_dag_urgency(dag, bw, {}, {}, cm);
}

void StaticCAECPUScheduler::on_task_ready(const ReadyTaskRef& task) {
    const TimeUs lst = tables_.at(task.job_id).tasks.at(task.task_id).lst_us;
    heap_.push(Entry{lst, task});
}

bool StaticCAECPUScheduler::has_ready_tasks() const { return !heap_.empty(); }

std::optional<ReadyTaskRef> StaticCAECPUScheduler::select_next_task(TimeUs /*now_us*/) {
    if (heap_.empty()) {
        return std::nullopt;
    }
    const ReadyTaskRef next = heap_.top().task;
    heap_.pop();
    return next;
}

bool StaticCAECPUScheduler::is_higher_priority(const ReadyTaskRef& candidate,
                                               const ReadyTaskRef& running) const {
    return tables_.at(candidate.job_id).tasks.at(candidate.task_id).lst_us <
           tables_.at(running.job_id).tasks.at(running.task_id).lst_us;
}

bool StaticCAENetworkScheduler::Greater::operator()(const Entry& a,
                                                    const Entry& b) const {
    if (a.lms != b.lms) {
        return a.lms > b.lms;  // Smaller LMS first.
    }
    return msg_tie_break_less(b.msg, a.msg);
}

void StaticCAENetworkScheduler::reset() {
    tables_.clear();
    heap_ = {};
    active_.clear();
}

void StaticCAENetworkScheduler::on_job_registered(const DAG& dag, BitsPerSec bw,
                                                  CommMode cm) {
    tables_[dag.job_id()] = compute_dag_urgency(dag, bw, {}, {}, cm);
}

void StaticCAENetworkScheduler::on_message_ready(const ReadyMessageRef& msg) {
    const TimeUs lms =
        tables_.at(msg.job_id).edges.at({msg.src_task_id, msg.dst_task_id}).lms_us;
    active_[msg_key(msg)] = msg;
    heap_.push(Entry{lms, msg});
}

bool StaticCAENetworkScheduler::has_ready_messages() const { return !active_.empty(); }
std::vector<ReadyMessageRef> StaticCAENetworkScheduler::pending_messages() const {
    return active_to_vec(active_);
}

std::optional<ReadyMessageRef> StaticCAENetworkScheduler::select_next_message(
    TimeUs /*now_us*/) {
    if (heap_.empty()) {
        return std::nullopt;
    }
    const ReadyMessageRef next = heap_.top().msg;
    heap_.pop();
    active_.erase(msg_key(next));
    return next;
}

// ============================================================================
// P1: BranchAdaptiveSharedState, CPU & Network Schedulers
// ============================================================================

void BranchAdaptiveSharedState::reset() {
    tables_.clear();
    versions_.clear();
}

void BranchAdaptiveSharedState::register_job(const DAG& dag, BitsPerSec bw,
                                             CommMode cm) {
    tables_[dag.job_id()] = compute_dag_urgency(dag, bw, {}, {}, cm);
    versions_[dag.job_id()] = 0;
}

void BranchAdaptiveSharedState::update_on_branch(
    JobId job_id, const DAG& dag, BitsPerSec bw,
    const std::set<std::pair<TaskId, TaskId>>& pruned_edges,
    const std::set<TaskId>& pruned_tasks,
    CommMode cm) {
    tables_[job_id] = compute_dag_urgency(dag, bw, pruned_edges, pruned_tasks, cm);
    ++versions_[job_id];
}

const DAGUrgencyTable& BranchAdaptiveSharedState::table(JobId job_id) const {
    return tables_.at(job_id);
}

std::uint64_t BranchAdaptiveSharedState::version(JobId job_id) const {
    const auto it = versions_.find(job_id);
    return (it == versions_.end()) ? 0 : it->second;
}

bool BranchAdaptiveCPUScheduler::HeapGreater::operator()(const HeapEntry& a,
                                                         const HeapEntry& b) const {
    if (a.lst != b.lst) {
        return a.lst > b.lst;  // Smaller LST first.
    }
    return task_tie_break_less(b.task, a.task);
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
    heap_ = {};
    local_versions_.clear();
    active_tasks_.clear();
    ready_backlog_.clear();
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
    if (alpha_ == 0.0) {
        const std::uint64_t ver = ++local_versions_[job_id];
        const DAGUrgencyTable& tbl = state_->table(job_id);
        for (const auto& kv : active_tasks_) {
            if (kv.first.first != job_id) {
                continue;
            }
            const auto tit = tbl.tasks.find(kv.first.second);
            if (tit != tbl.tasks.end()) {
                heap_.push(HeapEntry{tit->second.lst_us, ver, kv.second});
            }
        }
    }
}

void BranchAdaptiveCPUScheduler::on_network_state_update(const NetworkBacklogView& view) {
    backlog_ = view;
}

const DAGUrgencyTable& BranchAdaptiveCPUScheduler::table_for(JobId job_id) const {
    return state_->table(job_id);
}

void BranchAdaptiveCPUScheduler::discard_stale_top() {
    while (!heap_.empty()) {
        const HeapEntry& top = heap_.top();
        const auto key = std::make_pair(top.task.job_id, top.task.task_id);
        const auto vit = local_versions_.find(top.task.job_id);
        const std::uint64_t cur_ver = (vit == local_versions_.end()) ? 0 : vit->second;
        if (active_tasks_.find(key) == active_tasks_.end() || top.version != cur_ver) {
            heap_.pop();
        } else {
            break;
        }
    }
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
    if (alpha_ == 0.0) {
        const TimeUs lst = table_for(task.job_id).tasks.at(task.task_id).lst_us;
        const auto vit = local_versions_.find(task.job_id);
        const std::uint64_t cur_ver = (vit == local_versions_.end()) ? 0 : vit->second;
        active_tasks_[std::make_pair(task.job_id, task.task_id)] = task;
        heap_.push(HeapEntry{lst, cur_ver, task});
    } else {
        ready_backlog_.push_back(task);
    }
}

bool BranchAdaptiveCPUScheduler::has_ready_tasks() const {
    return (alpha_ == 0.0) ? !active_tasks_.empty() : !ready_backlog_.empty();
}

std::optional<ReadyTaskRef> BranchAdaptiveCPUScheduler::select_next_task(
    TimeUs /*now_us*/) {
    if (alpha_ == 0.0) {
        discard_stale_top();
        if (heap_.empty()) {
            return std::nullopt;
        }
        const ReadyTaskRef next = heap_.top().task;
        heap_.pop();
        active_tasks_.erase(std::make_pair(next.job_id, next.task_id));
        return next;
    }
    return pop_best(ready_backlog_, [this](const ReadyTaskRef& a, const ReadyTaskRef& b) {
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

bool BranchAdaptiveNetworkScheduler::HeapGreater::operator()(const HeapEntry& a,
                                                             const HeapEntry& b) const {
    if (a.lms != b.lms) {
        return a.lms > b.lms;  // Smaller LMS first.
    }
    return msg_tie_break_less(b.msg, a.msg);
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
    heap_ = {};
    local_versions_.clear();
    active_.clear();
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
    const std::uint64_t ver = ++local_versions_[job_id];
    const DAGUrgencyTable& tbl = state_->table(job_id);
    for (const auto& kv : active_) {
        const ReadyMessageRef& m = kv.second;
        if (m.job_id != job_id) {
            continue;
        }
        const auto eit = tbl.edges.find({m.src_task_id, m.dst_task_id});
        if (eit != tbl.edges.end()) {
            heap_.push(HeapEntry{eit->second.lms_us, ver, m});
        }
    }
}

const DAGUrgencyTable& BranchAdaptiveNetworkScheduler::table_for(JobId job_id) const {
    return state_->table(job_id);
}

void BranchAdaptiveNetworkScheduler::discard_stale_top() {
    while (!heap_.empty()) {
        const HeapEntry& top = heap_.top();
        const auto vit = local_versions_.find(top.msg.job_id);
        const std::uint64_t cur_ver = (vit == local_versions_.end()) ? 0 : vit->second;
        if (active_.find(msg_key(top.msg)) == active_.end() || top.version != cur_ver) {
            heap_.pop();
        } else {
            break;
        }
    }
}

void BranchAdaptiveNetworkScheduler::on_message_ready(const ReadyMessageRef& msg) {
    const TimeUs lms =
        table_for(msg.job_id).edges.at({msg.src_task_id, msg.dst_task_id}).lms_us;
    const auto vit = local_versions_.find(msg.job_id);
    const std::uint64_t cur_ver = (vit == local_versions_.end()) ? 0 : vit->second;
    active_[msg_key(msg)] = msg;
    heap_.push(HeapEntry{lms, cur_ver, msg});
}

bool BranchAdaptiveNetworkScheduler::has_ready_messages() const {
    return !active_.empty();
}

std::vector<ReadyMessageRef> BranchAdaptiveNetworkScheduler::pending_messages() const {
    return active_to_vec(active_);
}

std::optional<ReadyMessageRef> BranchAdaptiveNetworkScheduler::select_next_message(
    TimeUs /*now_us*/) {
    discard_stale_top();
    if (heap_.empty()) {
        return std::nullopt;
    }
    const ReadyMessageRef next = heap_.top().msg;
    heap_.pop();
    active_.erase(msg_key(next));
    return next;
}

// ============================================================================
// P2-Hybrid: Channel-Normalized Congestion-Adaptive Hybrid Co-Scheduler
// ============================================================================

bool HybridCongestionCPUScheduler::LstGreater::operator()(const LstEntry& a,
                                                          const LstEntry& b) const {
    if (a.lst != b.lst) {
        return a.lst > b.lst;  // Smaller LST first.
    }
    return task_tie_break_less(b.task, a.task);
}

bool HybridCongestionCPUScheduler::EdfGreater::operator()(const EdfEntry& a,
                                                          const EdfEntry& b) const {
    if (a.task.job_deadline_us != b.task.job_deadline_us) {
        return a.task.job_deadline_us > b.task.job_deadline_us;
    }
    return task_tie_break_less(b.task, a.task);
}

HybridCongestionCPUScheduler::HybridCongestionCPUScheduler(
    std::size_t per_channel_threshold,
    BranchAdaptiveSharedState* shared,
    HybridMetric metric)
    : per_channel_threshold_(per_channel_threshold),
      metric_(metric),
      congested_(per_channel_threshold == 0),
      state_(shared ? shared : &owned_state_) {}

std::size_t HybridCongestionCPUScheduler::enter_threshold() const {
    if (metric_ == HybridMetric::BacklogTimeUs) {
        return per_channel_threshold_;
    }
    return per_channel_threshold_ *
           static_cast<std::size_t>(num_channels_ > 0 ? num_channels_ : 1u);
}

std::size_t HybridCongestionCPUScheduler::exit_threshold() const {
    if (per_channel_threshold_ == 0) {
        return 0;
    }
    const std::size_t half = enter_threshold() / 2;
    return half > 0 ? half : 1;
}

void HybridCongestionCPUScheduler::update_congestion_state(std::size_t signal) {
    if (per_channel_threshold_ == 0) {
        congested_ = true;
    } else if (!congested_ && signal >= enter_threshold()) {
        congested_ = true;
    } else if (congested_ && signal < exit_threshold()) {
        congested_ = false;
    }
}

void HybridCongestionCPUScheduler::reset() {
    if (state_ == &owned_state_) {
        owned_state_.reset();
    } else {
        state_->reset();
    }
    num_channels_ = 1;
    queued_net_count_ = 0;
    congested_ = (per_channel_threshold_ == 0);
    lst_heap_ = {};
    edf_heap_ = {};
    local_versions_.clear();
    active_tasks_.clear();
}

void HybridCongestionCPUScheduler::on_job_registered(const DAG& dag, BitsPerSec bw,
                                                     CommMode cm) {
    state_->register_job(dag, bw, cm);
}

void HybridCongestionCPUScheduler::on_branch_resolved(
    JobId job_id, const DAG& dag, BitsPerSec bw,
    const std::set<std::pair<TaskId, TaskId>>& pruned_edges,
    const std::set<TaskId>& pruned_tasks,
    CommMode cm) {
    state_->update_on_branch(job_id, dag, bw, pruned_edges, pruned_tasks, cm);
    const std::uint64_t ver = ++local_versions_[job_id];
    const DAGUrgencyTable& tbl = state_->table(job_id);
    for (const auto& kv : active_tasks_) {
        const ReadyTaskRef& t = kv.second;
        if (t.job_id != job_id) {
            continue;
        }
        const auto tit = tbl.tasks.find(t.task_id);
        if (tit != tbl.tasks.end()) {
            lst_heap_.push(LstEntry{tit->second.lst_us, ver, t});
        }
    }
}

void HybridCongestionCPUScheduler::on_network_state_update(
    const NetworkBacklogView& view) {
    num_channels_ = (view.num_channels > 0) ? view.num_channels : 1u;
    queued_net_count_ = view.queued_messages.size();
    if (metric_ == HybridMetric::BacklogTimeUs) {
        std::uint64_t total_ser = 0;
        for (const QueuedMessageInfo& qm : view.queued_messages) {
            if (qm.ser_time_us > 0) {
                total_ser += static_cast<std::uint64_t>(qm.ser_time_us);
            }
        }
        const std::uint64_t res = (view.channel_residual_us > 0)
                                      ? static_cast<std::uint64_t>(view.channel_residual_us)
                                      : 0ULL;
        const std::uint64_t drain_us =
            res + total_ser / static_cast<std::uint64_t>(num_channels_);
        update_congestion_state(static_cast<std::size_t>(drain_us));
    } else {
        update_congestion_state(queued_net_count_);
    }
}

const DAGUrgencyTable& HybridCongestionCPUScheduler::table_for(JobId job_id) const {
    return state_->table(job_id);
}

void HybridCongestionCPUScheduler::discard_stale_lst_top() {
    while (!lst_heap_.empty()) {
        const LstEntry& top = lst_heap_.top();
        const auto vit = local_versions_.find(top.task.job_id);
        const std::uint64_t cur_ver = (vit == local_versions_.end()) ? 0 : vit->second;
        if (active_tasks_.find({top.task.job_id, top.task.task_id}) ==
                active_tasks_.end() ||
            top.version != cur_ver) {
            lst_heap_.pop();
        } else {
            break;
        }
    }
}

void HybridCongestionCPUScheduler::discard_stale_edf_top() {
    while (!edf_heap_.empty()) {
        const EdfEntry& top = edf_heap_.top();
        if (active_tasks_.find({top.task.job_id, top.task.task_id}) ==
            active_tasks_.end()) {
            edf_heap_.pop();
        } else {
            break;
        }
    }
}

void HybridCongestionCPUScheduler::on_task_ready(const ReadyTaskRef& task) {
    const TimeUs lst = table_for(task.job_id).tasks.at(task.task_id).lst_us;
    const auto vit = local_versions_.find(task.job_id);
    const std::uint64_t cur_ver = (vit == local_versions_.end()) ? 0 : vit->second;
    active_tasks_[{task.job_id, task.task_id}] = task;
    lst_heap_.push(LstEntry{lst, cur_ver, task});
    edf_heap_.push(EdfEntry{task});
}

bool HybridCongestionCPUScheduler::has_ready_tasks() const {
    return !active_tasks_.empty();
}

std::optional<ReadyTaskRef> HybridCongestionCPUScheduler::select_next_task(
    TimeUs /*now_us*/) {
    if (active_tasks_.empty()) {
        return std::nullopt;
    }
    if (congested_) {
        discard_stale_edf_top();
        if (edf_heap_.empty()) {
            return std::nullopt;
        }
        const ReadyTaskRef next = edf_heap_.top().task;
        edf_heap_.pop();
        active_tasks_.erase({next.job_id, next.task_id});
        return next;
    }
    discard_stale_lst_top();
    if (lst_heap_.empty()) {
        return std::nullopt;
    }
    const ReadyTaskRef next = lst_heap_.top().task;
    lst_heap_.pop();
    active_tasks_.erase({next.job_id, next.task_id});
    return next;
}

bool HybridCongestionCPUScheduler::is_higher_priority(
    const ReadyTaskRef& candidate,
    const ReadyTaskRef& running) const {
    if (congested_) {
        return candidate.job_deadline_us < running.job_deadline_us;
    }
    return table_for(candidate.job_id).tasks.at(candidate.task_id).lst_us <
           table_for(running.job_id).tasks.at(running.task_id).lst_us;
}

bool HybridCongestionNetworkScheduler::LmsGreater::operator()(const LmsEntry& a,
                                                              const LmsEntry& b) const {
    if (a.lms != b.lms) {
        return a.lms > b.lms;  // Smaller LMS first.
    }
    return msg_tie_break_less(b.msg, a.msg);
}

bool HybridCongestionNetworkScheduler::EdfGreater::operator()(const EdfEntry& a,
                                                              const EdfEntry& b) const {
    if (a.msg.job_deadline_us != b.msg.job_deadline_us) {
        return a.msg.job_deadline_us > b.msg.job_deadline_us;
    }
    return msg_tie_break_less(b.msg, a.msg);
}

HybridCongestionNetworkScheduler::HybridCongestionNetworkScheduler(
    std::size_t per_channel_threshold,
    BranchAdaptiveSharedState* shared,
    HybridMetric metric)
    : per_channel_threshold_(per_channel_threshold),
      metric_(metric),
      congested_(per_channel_threshold == 0),
      state_(shared ? shared : &owned_state_) {}

std::size_t HybridCongestionNetworkScheduler::enter_threshold() const {
    if (metric_ == HybridMetric::BacklogTimeUs) {
        return per_channel_threshold_;
    }
    return per_channel_threshold_ *
           static_cast<std::size_t>(num_channels_ > 0 ? num_channels_ : 1u);
}

std::size_t HybridCongestionNetworkScheduler::exit_threshold() const {
    if (per_channel_threshold_ == 0) {
        return 0;
    }
    const std::size_t half = enter_threshold() / 2;
    return half > 0 ? half : 1;
}

std::size_t HybridCongestionNetworkScheduler::current_signal() const {
    if (metric_ == HybridMetric::BacklogTimeUs) {
        const std::uint64_t ch =
            static_cast<std::uint64_t>(num_channels_ > 0 ? num_channels_ : 1u);
        const std::uint64_t qser =
            (queued_ser_us_ > 0) ? static_cast<std::uint64_t>(queued_ser_us_) : 0ULL;
        return static_cast<std::size_t>(qser / ch);
    }
    return active_.size();
}

void HybridCongestionNetworkScheduler::update_congestion_state(std::size_t signal) {
    if (per_channel_threshold_ == 0) {
        congested_ = true;
    } else if (!congested_ && signal >= enter_threshold()) {
        congested_ = true;
    } else if (congested_ && signal < exit_threshold()) {
        congested_ = false;
    }
}

void HybridCongestionNetworkScheduler::reset() {
    if (state_ == &owned_state_) {
        owned_state_.reset();
    } else {
        state_->reset();
    }
    num_channels_ = 1;
    bandwidth_bps_ = 0;
    queued_ser_us_ = 0;
    congested_ = (per_channel_threshold_ == 0);
    lms_heap_ = {};
    edf_heap_ = {};
    local_versions_.clear();
    active_.clear();
}

void HybridCongestionNetworkScheduler::on_network_config(std::uint32_t num_channels) {
    num_channels_ = (num_channels > 0) ? num_channels : 1u;
    update_congestion_state(current_signal());
}

void HybridCongestionNetworkScheduler::on_job_registered(const DAG& dag, BitsPerSec bw,
                                                         CommMode cm) {
    if (bw > 0) {
        bandwidth_bps_ = bw;
    }
    state_->register_job(dag, bw, cm);
}

void HybridCongestionNetworkScheduler::on_branch_resolved(
    JobId job_id, const DAG& dag, BitsPerSec bw,
    const std::set<std::pair<TaskId, TaskId>>& pruned_edges,
    const std::set<TaskId>& pruned_tasks,
    CommMode cm) {
    state_->update_on_branch(job_id, dag, bw, pruned_edges, pruned_tasks, cm);
    const std::uint64_t ver = ++local_versions_[job_id];
    const DAGUrgencyTable& tbl = state_->table(job_id);
    for (const auto& kv : active_) {
        const ReadyMessageRef& m = kv.second;
        if (m.job_id != job_id) {
            continue;
        }
        const auto eit = tbl.edges.find({m.src_task_id, m.dst_task_id});
        if (eit != tbl.edges.end()) {
            lms_heap_.push(LmsEntry{eit->second.lms_us, ver, m});
        }
    }
}

const DAGUrgencyTable& HybridCongestionNetworkScheduler::table_for(JobId job_id) const {
    return state_->table(job_id);
}

void HybridCongestionNetworkScheduler::discard_stale_lms_top() {
    while (!lms_heap_.empty()) {
        const LmsEntry& top = lms_heap_.top();
        const auto vit = local_versions_.find(top.msg.job_id);
        const std::uint64_t cur_ver = (vit == local_versions_.end()) ? 0 : vit->second;
        if (active_.find(msg_key(top.msg)) == active_.end() || top.version != cur_ver) {
            lms_heap_.pop();
        } else {
            break;
        }
    }
}

void HybridCongestionNetworkScheduler::discard_stale_edf_top() {
    while (!edf_heap_.empty()) {
        const EdfEntry& top = edf_heap_.top();
        if (active_.find(msg_key(top.msg)) == active_.end()) {
            edf_heap_.pop();
        } else {
            break;
        }
    }
}

void HybridCongestionNetworkScheduler::on_message_ready(const ReadyMessageRef& msg) {
    const TimeUs lms =
        table_for(msg.job_id).edges.at({msg.src_task_id, msg.dst_task_id}).lms_us;
    const auto vit = local_versions_.find(msg.job_id);
    const std::uint64_t cur_ver = (vit == local_versions_.end()) ? 0 : vit->second;
    active_[msg_key(msg)] = msg;
    if (msg.size_bits > 0 && bandwidth_bps_ > 0) {
        queued_ser_us_ += compute_serialization_time_us(msg.size_bits, bandwidth_bps_);
    }
    lms_heap_.push(LmsEntry{lms, cur_ver, msg});
    edf_heap_.push(EdfEntry{msg});
    update_congestion_state(current_signal());
}

bool HybridCongestionNetworkScheduler::has_ready_messages() const {
    return !active_.empty();
}

std::vector<ReadyMessageRef> HybridCongestionNetworkScheduler::pending_messages() const {
    return active_to_vec(active_);
}

std::optional<ReadyMessageRef> HybridCongestionNetworkScheduler::select_next_message(
    TimeUs /*now_us*/) {
    if (active_.empty()) {
        return std::nullopt;
    }
    update_congestion_state(current_signal());
    ReadyMessageRef chosen;
    if (congested_) {
        discard_stale_edf_top();
        if (edf_heap_.empty()) {
            return std::nullopt;
        }
        chosen = edf_heap_.top().msg;
        edf_heap_.pop();
    } else {
        discard_stale_lms_top();
        if (lms_heap_.empty()) {
            return std::nullopt;
        }
        chosen = lms_heap_.top().msg;
        lms_heap_.pop();
    }
    if (chosen.size_bits > 0 && bandwidth_bps_ > 0) {
        const TimeUs ser = compute_serialization_time_us(chosen.size_bits, bandwidth_bps_);
        queued_ser_us_ = std::max<TimeUs>(0, queued_ser_us_ - ser);
    }
    active_.erase(msg_key(chosen));
    update_congestion_state(current_signal());
    return chosen;
}

// ============================================================================
// P4-Hetero: Slack-Preserving Heterogeneous Co-Scheduler
// ============================================================================

std::optional<CoreId> HeteroAwareCPUScheduler::select_core(
    const ReadyTaskRef& task,
    const std::vector<CoreId>& idle_cores,
    const std::vector<std::uint32_t>& core_speeds_pct,
    TimeUs now_us) const {
    if (idle_cores.size() <= 1 || !has_ready_tasks()) {
        // Work-conserving guard: never leave a fast BIG core idle when no other
        // ready task is waiting to use it.
        return std::nullopt;
    }
    std::uint32_t min_s = core_speeds_pct[idle_cores.front()];
    std::uint32_t max_s = min_s;
    for (CoreId c : idle_cores) {
        min_s = std::min(min_s, core_speeds_pct[c]);
        max_s = std::max(max_s, core_speeds_pct[c]);
    }
    if (min_s == max_s) {
        return std::nullopt;  // Homogeneous idle cores: default fastest/lowest ID.
    }

    const TaskUrgency& tu = table_for(task.job_id).tasks.at(task.task_id);
    const TimeUs c_v = std::max<TimeUs>(1, tu.w_rem_us - tu.w_after_us);

    auto scaled_dur = [&](std::uint32_t sp) -> TimeUs {
        if (sp == 100u) {
            return c_v;
        }
        const std::uint64_t b = static_cast<std::uint64_t>(c_v);
        const std::uint64_t s = static_cast<std::uint64_t>(sp);
        const std::uint64_t q = b / s;
        const std::uint64_t r = b % s;
        const std::uint64_t res = q * 100ULL + (r == 0ULL ? 0ULL : ((r * 100ULL - 1ULL) / s + 1ULL));
        return static_cast<TimeUs>(res > 0ULL ? res : 1ULL);
    };

    std::optional<CoreId> slowest_feasible;
    for (CoreId c : idle_cores) {
        const TimeUs dur = scaled_dur(core_speeds_pct[c]);
        if (now_us <= tu.lct_us && dur <= (tu.lct_us - now_us)) {
            if (!slowest_feasible.has_value() ||
                core_speeds_pct[c] < core_speeds_pct[*slowest_feasible]) {
                slowest_feasible = c;
            }
        }
    }
    if (slowest_feasible.has_value()) {
        return slowest_feasible;
    }
    return std::nullopt;  // Tight/late task: fall back to fastest idle BIG core.
}

// ============================================================================
// P5-Energy: Slack-Reclaiming Energy-Aware Co-Scheduler
// ============================================================================

std::optional<CoreId> EnergyAwareCPUScheduler::select_core(
    const ReadyTaskRef& task,
    const std::vector<CoreId>& idle_cores,
    const std::vector<std::uint32_t>& core_speeds_pct,
    TimeUs now_us) const {
    if (idle_cores.size() <= 1) {
        return std::nullopt;
    }
    std::uint32_t min_s = core_speeds_pct[idle_cores.front()];
    std::uint32_t max_s = min_s;
    for (CoreId c : idle_cores) {
        min_s = std::min(min_s, core_speeds_pct[c]);
        max_s = std::max(max_s, core_speeds_pct[c]);
    }
    if (min_s == max_s) {
        return std::nullopt;
    }

    const TaskUrgency& tu = table_for(task.job_id).tasks.at(task.task_id);
    const TimeUs c_v = std::max<TimeUs>(1, tu.w_rem_us - tu.w_after_us);

    auto scaled_dur = [&](std::uint32_t sp) -> TimeUs {
        if (sp == 100u) {
            return c_v;
        }
        const std::uint64_t b = static_cast<std::uint64_t>(c_v);
        const std::uint64_t s = static_cast<std::uint64_t>(sp);
        const std::uint64_t q = b / s;
        const std::uint64_t r = b % s;
        const std::uint64_t res = q * 100ULL + (r == 0ULL ? 0ULL : ((r * 100ULL - 1ULL) / s + 1ULL));
        return static_cast<TimeUs>(res > 0ULL ? res : 1ULL);
    };

    std::optional<CoreId> slowest_feasible;
    for (CoreId c : idle_cores) {
        const TimeUs dur = scaled_dur(core_speeds_pct[c]);
        if (now_us <= tu.lct_us && dur <= (tu.lct_us - now_us)) {
            if (!slowest_feasible.has_value() ||
                core_speeds_pct[c] < core_speeds_pct[*slowest_feasible]) {
                slowest_feasible = c;
            }
        }
    }
    if (slowest_feasible.has_value()) {
        return slowest_feasible;
    }
    return std::nullopt;
}

// ============================================================================
// P6-Weighted: Criticality/Weight-Aware Branch-Adaptive Co-Scheduler
// ============================================================================

namespace {

double weighted_urgency_key(TimeUs urgency_us, TimeUs now_us, std::uint32_t weight) {
    const double w = static_cast<double>(weight > 0 ? weight : 1u);
    const double slack = static_cast<double>(urgency_us - now_us);
    return (slack >= 0.0) ? (slack / w) : (slack * w);
}

}  // namespace

WeightedBranchAdaptiveCPUScheduler::WeightedBranchAdaptiveCPUScheduler(
    BranchAdaptiveSharedState* shared)
    : state_(shared ? shared : &owned_state_) {}

void WeightedBranchAdaptiveCPUScheduler::reset() {
    if (state_ == &owned_state_) {
        owned_state_.reset();
    } else {
        state_->reset();
    }
    ready_.clear();
}

void WeightedBranchAdaptiveCPUScheduler::on_job_registered(const DAG& dag, BitsPerSec bw,
                                                           CommMode cm) {
    state_->register_job(dag, bw, cm);
}

void WeightedBranchAdaptiveCPUScheduler::on_branch_resolved(
    JobId job_id, const DAG& dag, BitsPerSec bw,
    const std::set<std::pair<TaskId, TaskId>>& pruned_edges,
    const std::set<TaskId>& pruned_tasks,
    CommMode cm) {
    state_->update_on_branch(job_id, dag, bw, pruned_edges, pruned_tasks, cm);
}

double WeightedBranchAdaptiveCPUScheduler::dispatch_key(const ReadyTaskRef& ref,
                                                        TimeUs now_us) const {
    const TimeUs lst = state_->table(ref.job_id).tasks.at(ref.task_id).lst_us;
    return weighted_urgency_key(lst, now_us, ref.job_weight);
}

void WeightedBranchAdaptiveCPUScheduler::on_task_ready(const ReadyTaskRef& task) {
    ready_.push_back(task);
}

bool WeightedBranchAdaptiveCPUScheduler::has_ready_tasks() const { return !ready_.empty(); }

std::optional<ReadyTaskRef> WeightedBranchAdaptiveCPUScheduler::select_next_task(
    TimeUs now_us) {
    return pop_best(ready_, [this, now_us](const ReadyTaskRef& a, const ReadyTaskRef& b) {
        const double ka = dispatch_key(a, now_us);
        const double kb = dispatch_key(b, now_us);
        if (ka != kb) {
            return ka < kb;
        }
        return task_tie_break_less(a, b);
    });
}

bool WeightedBranchAdaptiveCPUScheduler::is_higher_priority(
    const ReadyTaskRef& candidate,
    const ReadyTaskRef& running) const {
    return dispatch_key(candidate, 0) < dispatch_key(running, 0);
}

WeightedBranchAdaptiveNetworkScheduler::WeightedBranchAdaptiveNetworkScheduler(
    BranchAdaptiveSharedState* shared)
    : state_(shared ? shared : &owned_state_) {}

void WeightedBranchAdaptiveNetworkScheduler::reset() {
    if (state_ == &owned_state_) {
        owned_state_.reset();
    } else {
        state_->reset();
    }
    active_.clear();
}

void WeightedBranchAdaptiveNetworkScheduler::on_job_registered(const DAG& dag, BitsPerSec bw,
                                                               CommMode cm) {
    state_->register_job(dag, bw, cm);
}

void WeightedBranchAdaptiveNetworkScheduler::on_branch_resolved(
    JobId job_id, const DAG& dag, BitsPerSec bw,
    const std::set<std::pair<TaskId, TaskId>>& pruned_edges,
    const std::set<TaskId>& pruned_tasks,
    CommMode cm) {
    state_->update_on_branch(job_id, dag, bw, pruned_edges, pruned_tasks, cm);
}

double WeightedBranchAdaptiveNetworkScheduler::dispatch_key(const ReadyMessageRef& msg,
                                                            TimeUs now_us) const {
    const TimeUs lms =
        state_->table(msg.job_id).edges.at({msg.src_task_id, msg.dst_task_id}).lms_us;
    return weighted_urgency_key(lms, now_us, msg.job_weight);
}

void WeightedBranchAdaptiveNetworkScheduler::on_message_ready(const ReadyMessageRef& msg) {
    active_[msg_key(msg)] = msg;
}

bool WeightedBranchAdaptiveNetworkScheduler::has_ready_messages() const {
    return !active_.empty();
}

std::vector<ReadyMessageRef> WeightedBranchAdaptiveNetworkScheduler::pending_messages() const {
    return active_to_vec(active_);
}

std::optional<ReadyMessageRef> WeightedBranchAdaptiveNetworkScheduler::select_next_message(
    TimeUs now_us) {
    if (active_.empty()) {
        return std::nullopt;
    }
    auto best_it = active_.begin();
    double best_k = dispatch_key(best_it->second, now_us);
    for (auto it = std::next(active_.begin()); it != active_.end(); ++it) {
        const double k = dispatch_key(it->second, now_us);
        if (k < best_k || (k == best_k && msg_tie_break_less(it->second, best_it->second))) {
            best_it = it;
            best_k = k;
        }
    }
    ReadyMessageRef chosen = best_it->second;
    active_.erase(best_it);
    return chosen;
}

}  // namespace sim
