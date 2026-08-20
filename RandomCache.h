// RandomCache.h
// -----------------------------------------------------------------------------
// Random Replacement (RR) eviction policy.
//
// Data structures:
//   - std::vector<int>                        : holds current cache pages,
//        enabling O(1) random-index selection for eviction.
//   - std::unordered_map<int, size_t>          : page -> index in the vector,
//        so both lookup and removal ("swap with last, pop_back") are O(1).
//
// Time Complexity: O(1) average for both hits and misses.
// -----------------------------------------------------------------------------
#pragma once

#include "CachePolicy.h"
#include <random>
#include <unordered_map>

class RandomCache : public CachePolicy {
private:
    std::vector<int> pages;                  // current cache contents (unordered)
    std::unordered_map<int, size_t> indexOf; // page -> index into 'pages'
    mutable std::mt19937 rng;                // Mersenne Twister PRNG (seeded once)

public:
    explicit RandomCache(size_t cap);

    void access(int page) override;
    std::vector<int> getCacheState() const override;
    std::string name() const override;
    void reset(size_t newCapacity) override;

private:
    void removeAtIndex(size_t idx);
};
