---
trigger: model_decision
description: >-
  Applies when writing research claims, documentation, README updates,
  literature notes, baseline comparisons, or interpreting simulation metrics.
---

# Research Integrity Rules

1. **Simulation != formal proof:** Never describe empirical `DMR = 0%`, mean tardiness, or `max_observed_tardiness_us` as a formal schedulability guarantee or mathematically proven worst-case bound.
2. **No unverified citations or novelty claims:** Never invent paper titles, authors, venues, or DOIs. Frame identified literature gaps as testable working hypotheses unless exhaustively verified.
3. **No unproved optimality claims:** Do not claim `GlobalEDFScheduler` or any proposed heuristic is optimal for non-preemptive, precedence-constrained, or networked DAG workloads without mathematical proof.
4. **Fair-comparison labeling:** Explicitly note when a baseline (e.g., non-preemptive Global EDF) is a literature-inspired adaptation standardized to this simulator's execution model rather than a faithful reproduction of an originally preemptive or offline method.
5. **Report regressions honestly:** Document workload regimes where a proposed heuristic ties or performs worse than simpler baselines.
