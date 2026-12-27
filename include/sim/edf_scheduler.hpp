#pragma once

#include <queue>
#include <vector>

#include "sim/cpu_scheduler.hpp"

namespace sim {

// Global Earliest Deadline First (EDF) CPU scheduler baseline.
// Note: Standard baseline policy adapted to non-preemptive DAG execution;
// not claimed optimal for non-preemptive DAGs or precedence-constrained tasks.
//
// Deterministic min-heap priority order (ascending):
//   1. Owning job's absolute deadline (job_deadline_us)
//   2. Ready timestamp (ready_time_us)
//   3. Job ID (job_id)
//   4. Task ID (task_id)
//   5. Enqueue sequence (enqueue_seq)
class GlobalEDFScheduler : public ICPUScheduler {
public:
    void reset() override;
    void on_task_ready(const ReadyTaskRef& task) override;
    bool has_ready_tasks() const override;
    std::optional<ReadyTaskRef> select_next_task(TimeUs now_us) override;
    bool is_higher_priority(const ReadyTaskRef& candidate,
                            const ReadyTaskRef& running) const override;

private:
    struct ReadyTaskGreater {
        bool operator()(const ReadyTaskRef& a, const ReadyTaskRef& b) const {
            if (a.job_deadline_us != b.job_deadline_us) {
                return a.job_deadline_us > b.job_deadline_us;
            }
            if (a.ready_time_us != b.ready_time_us) {
                return a.ready_time_us > b.ready_time_us;
            }
            if (a.job_id != b.job_id) {
                return a.job_id > b.job_id;
            }
            if (a.task_id != b.task_id) {
                return a.task_id > b.task_id;
            }
            return a.enqueue_seq > b.enqueue_seq;
        }
    };

    std::priority_queue<ReadyTaskRef, std::vector<ReadyTaskRef>, ReadyTaskGreater> queue_;
};

}  // namespace sim
