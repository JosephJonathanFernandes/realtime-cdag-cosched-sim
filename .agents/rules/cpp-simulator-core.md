---
trigger: glob
globs:
  - "include/sim/**/*.hpp"
  - "src/**/*.cpp"
---

# C++ Simulator Core Invariants

When editing core headers or implementations:

1. **Overflow-safe integer arithmetic:** Guard every addition or multiplication on `TimeUs`, `Bits`, or `BitsPerSec` (e.g., check `delta > std::numeric_limits<TimeUs>::max() - base` before adding) and throw `std::overflow_error` rather than allowing signed overflow.
2. **Resource ownership verification:** `CPUResourceManager::release()` and `NetworkResourceManager::release()` must verify resource bounds, busy state, exact owning IDs, and exact scheduled end timestamp before freeing the slot.
3. **Pipelined network separation:** Channel occupancy covers serialization `[start, start + T_ser)` only. Propagation latency `L` must never block the channel from transmitting the next message.
4. **Zero-size message semantics:** `M == 0, L == 0` bypasses the channel and delivers at `now_us` (drained in Phase 1 before Phase 2 dispatch); `M == 0, L > 0` bypasses channel serialization and delivers at overflow-checked `now_us + L`.
5. **Single-transition state guards:** Throw `std::logic_error` on duplicate task readiness, completing a non-running task, duplicate message delivery, or dependency counter underflow.
6. **Portable C++17:** Do not introduce compiler-specific extensions (`__int128`, MSVC intrinsics) or non-standard headers; keep everything clean under `-Wall -Wextra -Wpedantic -Werror`.
