// MRUCache.cpp
#include "MRUCache.h"

MRUCache::MRUCache(size_t cap) : CachePolicy(cap) {}

void MRUCache::access(int page) {
    auto it = lookup.find(page);

    if (it != lookup.end()) {
        // ---- HIT: move to front (it is now the most recently used) ----
        ++hits;
        order.splice(order.begin(), order, it->second);
        return;
    }

    // ---- MISS ----
    ++misses;

    if (capacity == 0) return;

    if (lookup.size() >= capacity) {
        // Evict the MOST recently used page (front of the list)
        int mruPage = order.front();
        evictedItems.push_back(mruPage);
        lookup.erase(mruPage);
        order.pop_front();
    }

    order.push_front(page);
    lookup[page] = order.begin();
}

std::vector<int> MRUCache::getCacheState() const {
    return std::vector<int>(order.begin(), order.end());
}

std::string MRUCache::name() const {
    return "MRU (Most Recently Used)";
}

void MRUCache::reset(size_t newCapacity) {
    CachePolicy::reset(newCapacity);
    order.clear();
    lookup.clear();
}
