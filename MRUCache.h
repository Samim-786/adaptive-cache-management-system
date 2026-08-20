// MRUCache.h
// -----------------------------------------------------------------------------
// Most Recently Used (MRU) eviction policy.
//
// Data structures:
//   - std::list<int>                                   : recency order,
//        front() = Most Recently Used, back() = Least Recently Used
//   - std::unordered_map<int, std::list<int>::iterator> : O(1) lookup
//
// Unlike LRU, when the cache is full MRU evicts the item that was used most
// recently (front of the list) instead of the least recently used one.
//
// Time Complexity: O(1) average for both hits and misses.
// -----------------------------------------------------------------------------
#pragma once

#include "CachePolicy.h"
#include <list>
#include <unordered_map>

class MRUCache : public CachePolicy {
private:
    std::list<int> order;                                    // front = MRU, back = LRU
    std::unordered_map<int, std::list<int>::iterator> lookup; // page -> iterator

public:
    explicit MRUCache(size_t cap);

    void access(int page) override;
    std::vector<int> getCacheState() const override;
    std::string name() const override;
    void reset(size_t newCapacity) override;
};
