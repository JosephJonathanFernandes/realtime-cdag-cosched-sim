cmake_minimum_required(VERSION 3.16)

project(cdag_cosched_sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(sim_core STATIC
    src/dag.cpp
    src/branch_manager.cpp
    src/cpu_manager.cpp
    src/network_manager.cpp
    src/urgency.cpp
    src/schedulability.cpp
    src/admission.cpp
    src/trace_export.cpp
    src/dag_io.cpp
    src/workload_generator.cpp
    src/fifo_scheduler.cpp
    src/fifo_network_scheduler.cpp
    src/edf_scheduler.cpp
    src/co_schedulers.cpp
    src/simulation_engine.cpp
)

target_include_directories(sim_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(sim_core PRIVATE /W4 /WX)
else()
    target_compile_options(sim_core PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

include(FetchContent)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(m1_tests
    tests/m1_tests.cpp
)

target_link_libraries(m1_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m1_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m1_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

include(GoogleTest)
gtest_discover_tests(m1_tests)

add_executable(m2_tests
    tests/m2_tests.cpp
)

target_link_libraries(m2_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m2_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m2_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m2_tests)

add_executable(m3_tests
    tests/m3_tests.cpp
)

target_link_libraries(m3_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m3_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m3_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m3_tests)

add_executable(m4_tests
    tests/m4_tests.cpp
)

target_link_libraries(m4_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m4_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m4_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m4_tests)

add_executable(m5_tests
    tests/m5_tests.cpp
)

target_link_libraries(m5_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m5_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m5_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m5_tests)

add_executable(exp_runner
    src/experiment_runner.cpp
)

target_link_libraries(exp_runner
    PRIVATE
        sim_core
)

if(MSVC)
    target_compile_options(exp_runner PRIVATE /W4 /WX)
else()
    target_compile_options(exp_runner PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

add_executable(m6_tests
    tests/m6_tests.cpp
)

target_link_libraries(m6_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m6_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m6_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m6_tests)

add_executable(m7_tests
    tests/m7_tests.cpp
)

target_link_libraries(m7_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m7_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m7_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m7_tests)

add_executable(m8_tests
    tests/m8_tests.cpp
)

target_link_libraries(m8_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m8_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m8_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m8_tests)

add_executable(m9_tests
    tests/m9_tests.cpp
)

target_link_libraries(m9_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m9_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m9_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m9_tests)

add_executable(m10_tests
    tests/m10_tests.cpp
)

target_link_libraries(m10_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m10_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m10_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m10_tests)

add_executable(m11_tests
    tests/m11_tests.cpp
)

target_link_libraries(m11_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m11_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m11_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m11_tests)

add_executable(m12_tests
    tests/m12_tests.cpp
)

target_link_libraries(m12_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m12_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m12_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m12_tests)

add_executable(m13_tests
    tests/m13_tests.cpp
)

target_link_libraries(m13_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m13_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m13_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m13_tests)

add_executable(m14_tests
    tests/m14_tests.cpp
)

target_link_libraries(m14_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m14_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m14_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m14_tests)

add_executable(m15_tests
    tests/m15_tests.cpp
)

target_link_libraries(m15_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m15_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m15_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m15_tests)

add_executable(m16_tests
    tests/m16_tests.cpp
)

target_link_libraries(m16_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m16_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m16_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m16_tests)

add_executable(m17_tests
    tests/m17_tests.cpp
)

target_link_libraries(m17_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m17_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m17_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m17_tests)

add_executable(m19_tests
    tests/m19_tests.cpp
)

target_link_libraries(m19_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m19_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m19_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m19_tests)

add_executable(m20_tests
    tests/m20_tests.cpp
)

target_link_libraries(m20_tests
    PRIVATE
        sim_core
        GTest::gtest_main
)

if(MSVC)
    target_compile_options(m20_tests PRIVATE /W4 /WX)
else()
    target_compile_options(m20_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

gtest_discover_tests(m20_tests)
