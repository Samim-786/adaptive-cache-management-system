// FIFOCache.h
// -----------------------------------------------------------------------------
// First-In-First-Out (FIFO) eviction policy.
//
// Data structures:
//   - std::queue<int>            : records insertion order (front = oldest)
//   - std::unordered_set<int>    : O(1) membership test for hit/miss detection
//
// Note: On a hit, FIFO does NOT reorder anything -- eviction order is purely
// based on insertion time, regardless of subsequent accesses.
//
// Time Complexity: O(1) average for both hits and misses.
// -----------------------------------------------------------------------------
#pragma once

#include "CachePolicy.h"
#include <queue>
#include <unordered_set>

class FIFOCache : public CachePolicy {
private:
    std::queue<int> insertionOrder;   // tracks arrival order for eviction
    std::unordered_set<int> present;  // O(1) membership check

public:
    explicit FIFOCache(size_t cap);

    void access(int page) override;
    std::vector<int> getCacheState() const override;
    std::string name() const override;
    void reset(size_t newCapacity) override;
};
