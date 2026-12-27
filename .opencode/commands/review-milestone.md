---
description: Audit current changes or a specified milestone with the read-only reviewer subagent.
agent: reviewer
subtask: true
---

Review target: `$ARGUMENTS` (if empty, audit the current `git status` and `git diff` against `HEAD`).

Current repository status:
!`git status --short`

Inspect the relevant files under `include/sim/`, `src/`, `tests/`, `CMakeLists.txt`, and `docs/SPEC_NOTES.md`, then return severity-grouped findings (`Critical`, `Medium`, `Low`) and a final approval verdict using your reviewer checklist.
