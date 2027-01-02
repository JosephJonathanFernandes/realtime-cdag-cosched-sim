#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "sim/co_schedulers.hpp"
#include "sim/dag.hpp"
#include "sim/simulation_engine.hpp"
#include "sim/trace_export.hpp"

namespace sim {
namespace {

TEST(M15Tests, ChromeTraceExportsValidEventsAndMetadata) {
    DAG d(1, 0, 500);
    d.add_branch_task(1, 10, 2);
    d.add_task(2, 40, GuardPredicate{{{1, 0}}});
    d.add_task(3, 15, GuardPredicate{{{1, 1}}});
    d.add_edge(1, 2, 20, 5, GuardPredicate{{{1, 0}}});
    d.add_edge(1, 3, 10, 5, GuardPredicate{{{1, 1}}});

    BranchAdaptiveSharedState shared;
    BranchAdaptiveCPUScheduler cpu(0.0, &shared);
    BranchAdaptiveNetworkScheduler net(&shared);
    SimulationEngine eng(2, cpu, 1'000'000, net, 1);
    eng.add_dag(d, BranchOutcomeMap{{1, 0}});
    const SimulationResult res = eng.run();

    const std::filesystem::path tmp =
        std::filesystem::temp_directory_path() / "cdag_m15_trace_test.json";
    write_chrome_trace_json(res, tmp.string(), "P1_Core");

    std::ifstream in(tmp);
    ASSERT_TRUE(in.is_open());
    std::ostringstream ss;
    ss << in.rdbuf();
    const std::string content = ss.str();
    in.close();
    std::filesystem::remove(tmp);

    EXPECT_NE(content.find("\"traceEvents\""), std::string::npos);
    EXPECT_NE(content.find("\"J1:T1\""), std::string::npos);
    EXPECT_NE(content.find("\"J1:1->2\""), std::string::npos);
    EXPECT_NE(content.find("\"Branch J1:T1=0\""), std::string::npos);
    EXPECT_NE(content.find("\"P1_Core (CPU)\""), std::string::npos);
}

TEST(M15Tests, ChromeTraceThrowsOnUnwritablePath) {
    SimulationResult empty;
    EXPECT_THROW(
        write_chrome_trace_json(empty, "nonexistent_dir_xyz/trace.json"),
        std::runtime_error);
}

}  // namespace
}  // namespace sim
