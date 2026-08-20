// LRUCache.h
// -----------------------------------------------------------------------------
// Least Recently Used (LRU) eviction policy.
//
// Data structures:
//   - std::list<int>                                  : maintains recency order
//        front() = Most Recently Used (MRU), back() = Least Recently Used (LRU)
//   - std::unordered_map<int, std::list<int>::iterator>: O(1) lookup of a page's
//        position inside the list.
//
// Time Complexity: O(1) average for both hits and misses (lookup + splice).
// -----------------------------------------------------------------------------
#pragma once

#include "CachePolicy.h"
#include <list>
#include <unordered_map>

class LRUCache : public CachePolicy {
private:
    std::list<int> order;                                   // recency-ordered list of pages
    std::unordered_map<int, std::list<int>::iterator> lookup; // page -> iterator into 'order'

public:
    explicit LRUCache(size_t cap);

    void access(int page) override;
    std::vector<int> getCacheState() const override;
    std::string name() const override;
    void reset(size_t newCapacity) override;
};
