---
description: Run standalone strict GCC syntax check, CMake+Ninja build, and full CTest suite.
---

Follow `.agents/skills/build-and-verify/SKILL.md`:

1. Prepend `C:\msys64\ucrt64\bin` to `PATH`.
2. Run the strict C++17 syntax check on all `src/*.cpp` files (`-std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude -fsyntax-only`).
3. Run `cmake --build build` (configure with Ninja first only if `build/` is missing).
4. Run `ctest --test-dir build --output-on-failure`.
5. Report exact compiler exit status and verbatim CTest summary.
