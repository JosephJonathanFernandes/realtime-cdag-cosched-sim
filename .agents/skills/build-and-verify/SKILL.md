---
name: build-and-verify
description: >-
  Builds realtime-cdag-cosched-sim with MSYS2 UCRT64 GCC and Ninja, runs the
  standalone strict C++17 syntax check, and executes the full CTest suite. Use
  whenever source, header, test, or CMakeLists.txt files are modified or when
  validating milestone completion.
---

# Build and Verify

Follow these steps from the repository root (`cdag-cosched-sim/`).

## Steps

1. Prepend the MSYS2 UCRT64 toolchain to `PATH` (required on Windows 11 for GCC 16.2.0 and runtime DLL loading):
   ```powershell
   $env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"
   ```
2. Configure (only if `build/` does not exist or generator cache was cleared):
   ```powershell
   cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=C:/msys64/ucrt64/bin/gcc.exe -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe
   ```
3. Run the standalone strict syntax check across all implementation files in `src/`:
   ```powershell
   g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude -fsyntax-only src/dag.cpp src/branch_manager.cpp src/cpu_manager.cpp src/network_manager.cpp src/urgency.cpp src/workload_generator.cpp src/fifo_scheduler.cpp src/fifo_network_scheduler.cpp src/edf_scheduler.cpp src/co_schedulers.cpp src/simulation_engine.cpp
   ```
   (Update the file list when new `src/*.cpp` files are added.)
4. Build all CMake targets (fails on any compiler warning because `-Werror` / `/WX` is enabled):
   ```powershell
   cmake --build build
   ```
5. Execute the full CTest suite:
   ```powershell
   ctest --test-dir build --output-on-failure
   ```
6. Report the exact build outcome and verbatim CTest summary (`N/N tests passed`). Never claim a test passed unless step 5 actually ran and exited `0`.
