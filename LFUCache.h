// LFUCache.h
// -----------------------------------------------------------------------------
// Least Frequently Used (LFU) eviction policy with O(1) average operations.
//
// Data structures:
//   - std::unordered_map<int, int> pageFreq        : page -> access frequency
//   - std::unordered_map<int, std::list<int>> freqBuckets
//        frequency -> list of pages currently at that frequency
//        (list order within a bucket acts as an LRU tie-breaker)
//   - std::unordered_map<int, std::list<int>::iterator> pageIter
//        page -> iterator into its current frequency bucket (O(1) removal)
//   - size_t minFreq : tracks the smallest frequency currently present,
//        so eviction always happens in O(1).
//
// Time Complexity: O(1) average for access (hit or miss).
// -----------------------------------------------------------------------------
#pragma once

#include "CachePolicy.h"
#include <list>
#include <unordered_map>

class LFUCache : public CachePolicy {
private:
    std::unordered_map<int, int> pageFreq;                       // page -> frequency
    std::unordered_map<int, std::list<int>> freqBuckets;         // frequency -> pages
    std::unordered_map<int, std::list<int>::iterator> pageIter;  // page -> position in bucket
    size_t minFreq;

    void touch(int page); // bumps a page's frequency by one, relocating buckets

public:
    explicit LFUCache(size_t cap);

    void access(int page) override;
    std::vector<int> getCacheState() const override;
    std::string name() const override;
    void reset(size_t newCapacity) override;
};
