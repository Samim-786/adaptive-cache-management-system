// LRUCache.cpp
#include "LRUCache.h"

LRUCache::LRUCache(size_t cap) : CachePolicy(cap) {}

void LRUCache::access(int page) {
    auto it = lookup.find(page);

    if (it != lookup.end()) {
        // ---- HIT: move accessed page to the front (most recently used) ----
        ++hits;
        order.splice(order.begin(), order, it->second); // O(1) relocation
        // splice does not invalidate iterators, so lookup[page] stays valid
        return;
    }

    // ---- MISS ----
    ++misses;

    if (lookup.size() >= capacity && capacity > 0) {
        // Evict the least recently used page (back of the list)
        int lruPage = order.back();
        evictedItems.push_back(lruPage);
        lookup.erase(lruPage);
        order.pop_back();
    }

    if (capacity > 0) {
        order.push_front(page);
        lookup[page] = order.begin();
    }
}

std::vector<int> LRUCache::getCacheState() const {
    // Front (MRU) -> Back (LRU)
    return std::vector<int>(order.begin(), order.end());
}

std::string LRUCache::name() const {
    return "LRU (Least Recently Used)";
}

void LRUCache::reset(size_t newCapacity) {
    CachePolicy::reset(newCapacity);
    order.clear();
    lookup.clear();
}
