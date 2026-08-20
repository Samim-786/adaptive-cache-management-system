// CacheSimulator.cpp
#include "CacheSimulator.h"
#include "LRUCache.h"
#include "LFUCache.h"
#include "FIFOCache.h"
#include "MRUCache.h"
#include "RandomCache.h"

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

// -----------------------------------------------------------------------------
// Input helpers
// -----------------------------------------------------------------------------

size_t CacheSimulator::promptCapacity() {
    long long cap = -1;
    while (true) {
        std::cout << "Enter cache capacity (positive integer): ";
        if (std::cin >> cap && cap > 0) {
            break;
        }
        std::cout << "Invalid input. Please enter a positive integer.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return static_cast<size_t>(cap);
}

int CacheSimulator::promptPolicyChoice() {
    int choice = -1;
    std::cout << "\nSelect Cache Policy:\n";
    std::cout << "  1. LRU   (Least Recently Used)\n";
    std::cout << "  2. LFU   (Least Frequently Used)\n";
    std::cout << "  3. FIFO  (First In First Out)\n";
    std::cout << "  4. MRU   (Most Recently Used)\n";
    std::cout << "  5. Random Replacement\n";
    std::cout << "Choice: ";

    while (!(std::cin >> choice) || choice < 1 || choice > 5) {
        std::cout << "Invalid choice. Enter a number between 1 and 5: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return choice;
}

std::vector<int> CacheSimulator::promptPageRequests() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Enter page requests as space-separated integers\n";
    std::cout << "(e.g. 1 2 3 1 4 2 5 1): ";

    std::string line;
    std::getline(std::cin, line);

    std::vector<int> pages;
    std::istringstream iss(line);
    int value;
    while (iss >> value) {
        pages.push_back(value);
    }

    // Retry once if the user pressed Enter without typing anything.
    while (pages.empty()) {
        std::cout << "No pages entered. Please enter at least one page: ";
        std::getline(std::cin, line);
        std::istringstream retry(line);
        while (retry >> value) pages.push_back(value);
    }

    return pages;
}

std::unique_ptr<CachePolicy> CacheSimulator::createPolicy(int choice, size_t capacity) {
    switch (choice) {
        case 1: return std::make_unique<LRUCache>(capacity);
        case 2: return std::make_unique<LFUCache>(capacity);
        case 3: return std::make_unique<FIFOCache>(capacity);
        case 4: return std::make_unique<MRUCache>(capacity);
        case 5: return std::make_unique<RandomCache>(capacity);
        default: return nullptr;
    }
}

// -----------------------------------------------------------------------------
// Interactive single-policy simulation
// -----------------------------------------------------------------------------

void CacheSimulator::interactiveSimulationMenu() {
    size_t capacity = promptCapacity();
    int policyChoice = promptPolicyChoice();
    std::vector<int> pages = promptPageRequests();

    std::unique_ptr<CachePolicy> cache = createPolicy(policyChoice, capacity);
    if (!cache) {
        std::cout << "Failed to create cache policy.\n";
        return;
    }

    std::cout << "\nProcessing " << pages.size() << " page requests using "
              << cache->name() << " policy...\n";

    auto start = std::chrono::high_resolution_clock::now();
    for (int page : pages) {
        cache->access(page);
    }
    auto end = std::chrono::high_resolution_clock::now();
    double elapsedMs = std::chrono::duration<double, std::milli>(end - start).count();

    cache->displayState();
    std::cout << "Execution Time: " << std::fixed << std::setprecision(4)
              << elapsedMs << " ms\n";
}

// -----------------------------------------------------------------------------
// Benchmark mode: run the same workload through every policy
// -----------------------------------------------------------------------------

void CacheSimulator::benchmarkMenu() {
    size_t capacity = promptCapacity();
    std::vector<int> pages = promptPageRequests();

    std::vector<std::unique_ptr<CachePolicy>> policies;
    policies.push_back(std::make_unique<LRUCache>(capacity));
    policies.push_back(std::make_unique<LFUCache>(capacity));
    policies.push_back(std::make_unique<FIFOCache>(capacity));
    policies.push_back(std::make_unique<MRUCache>(capacity));
    policies.push_back(std::make_unique<RandomCache>(capacity));

    std::vector<BenchmarkResult> results;
    results.reserve(policies.size());

    std::cout << "\nRunning benchmark across all policies on the same workload ("
              << pages.size() << " requests, capacity " << capacity << ")...\n";

    for (auto& policy : policies) {
        auto start = std::chrono::high_resolution_clock::now();
        for (int page : pages) {
            policy->access(page);
        }
        auto end = std::chrono::high_resolution_clock::now();
        double elapsedMs = std::chrono::duration<double, std::milli>(end - start).count();

        results.push_back(BenchmarkResult{
            policy->name(),
            policy->getHits(),
            policy->getMisses(),
            policy->getHitRatio(),
            elapsedMs
        });

        // Show full per-policy detail too, in addition to the summary table.
        policy->displayState();
        std::cout << "Execution Time: " << std::fixed << std::setprecision(4)
                  << elapsedMs << " ms\n";
    }

    printBenchmarkTable(results);
}

void CacheSimulator::printBenchmarkTable(const std::vector<BenchmarkResult>& results) {
    std::cout << "\n================= BENCHMARK SUMMARY =================\n";
    std::cout << std::left
               << std::setw(28) << "Policy"
               << std::right
               << std::setw(8)  << "Hits"
               << std::setw(10) << "Misses"
               << std::setw(12) << "Hit Ratio"
               << std::setw(14) << "Time (ms)" << "\n";
    std::cout << std::string(72, '-') << "\n";

    for (const auto& r : results) {
        std::cout << std::left
                   << std::setw(28) << r.policyName
                   << std::right
                   << std::setw(8)  << r.hits
                   << std::setw(10) << r.misses
                   << std::setw(11) << std::fixed << std::setprecision(2) << r.hitRatio << "%"
                   << std::setw(12) << std::fixed << std::setprecision(4) << r.executionTimeMs << " ";
        std::cout << "\n";
    }
    std::cout << std::string(72, '=') << "\n";

    // Highlight the best hit ratio for convenience.
    auto best = std::max_element(results.begin(), results.end(),
        [](const BenchmarkResult& a, const BenchmarkResult& b) {
            return a.hitRatio < b.hitRatio;
        });
    if (best != results.end()) {
        std::cout << "Best Hit Ratio : " << best->policyName
                  << " (" << std::fixed << std::setprecision(2) << best->hitRatio << "%)\n";
    }
}

// -----------------------------------------------------------------------------
// Top-level run loop
// -----------------------------------------------------------------------------

void CacheSimulator::run() {
    while (true) {
        std::cout << "\n============================================\n";
        std::cout << "   Adaptive Cache Management System\n";
        std::cout << "============================================\n";
        std::cout << "1. Simulate a single cache policy\n";
        std::cout << "2. Benchmark & compare all cache policies\n";
        std::cout << "3. Exit\n";
        std::cout << "Select an option: ";

        int option;
        if (!(std::cin >> option)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (option) {
            case 1:
                interactiveSimulationMenu();
                break;
            case 2:
                benchmarkMenu();
                break;
            case 3:
                std::cout << "Exiting Adaptive Cache Management System. Goodbye!\n";
                return;
            default:
                std::cout << "Invalid option. Please choose 1-3.\n";
        }
    }
}
