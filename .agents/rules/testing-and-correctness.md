---
trigger: glob
globs:
  - "tests/**/*.cpp"
  - "CMakeLists.txt"
---

# Testing & CMake Rules

1. **Milestone test separation:** Keep each milestone's tests in `tests/m<N>_tests.cpp` with its own CMake executable registered via `gtest_discover_tests(m<N>_tests)` so earlier milestone regressions stay isolated and easy to trace.
2. **Required test coverage for new behavior:**
   - Hand-calculated exact timestamps (`start_us`, `ser_end_us`, `delivery_us`, `finish_us`, `makespan_us`).
   - Exact boundary cases (e.g., `F_k == d_k` on-time vs. `F_k == d_k + 1` miss, `TimeUs::max()` overflow vs. exact fit).
   - Negative/invalid-input validation tests expecting `std::invalid_argument`, `std::logic_error`, or `std::overflow_error`.
   - Determinism test asserting identical histories across two independent runs.
3. **Strict compiler warnings:** Apply `/W4 /WX` (MSVC) and `-Wall -Wextra -Wpedantic -Werror` (GCC/Clang) to every library and test target in `CMakeLists.txt`.
4. **Do not weaken existing tests:** Never loosen assertions in earlier `m*_tests.cpp` files to make new code pass; document any intentional contract change in `docs/SPEC_NOTES.md`.
