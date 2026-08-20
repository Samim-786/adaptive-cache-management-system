// CacheSimulator.h
// -----------------------------------------------------------------------------
// Drives the console menu, owns cache policy objects via smart pointers, and
// implements the benchmarking mode that runs the same workload against every
// policy and prints a comparison table.
// -----------------------------------------------------------------------------
#pragma once

#include "CachePolicy.h"
#include <memory>
#include <string>
#include <vector>

class CacheSimulator {
public:
    CacheSimulator() = default;

    // Entry point: shows the top-level menu loop until the user exits.
    void run();

private:
    // ---- Menu screens ----
    void interactiveSimulationMenu();
    void benchmarkMenu();

    // ---- Helpers ----
    static size_t promptCapacity();
    static std::vector<int> promptPageRequests();
    static std::unique_ptr<CachePolicy> createPolicy(int choice, size_t capacity);
    static int promptPolicyChoice();

    struct BenchmarkResult {
        std::string policyName;
        size_t hits;
        size_t misses;
        double hitRatio;
        double executionTimeMs;
    };

    static void printBenchmarkTable(const std::vector<BenchmarkResult>& results);
};
