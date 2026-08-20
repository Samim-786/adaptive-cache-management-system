// FIFOCache.cpp
#include "FIFOCache.h"

FIFOCache::FIFOCache(size_t cap) : CachePolicy(cap) {}

void FIFOCache::access(int page) {
    if (present.find(page) != present.end()) {
        // ---- HIT: FIFO order is untouched regardless of access ----
        ++hits;
        return;
    }

    // ---- MISS ----
    ++misses;

    if (capacity == 0) return;

    if (present.size() >= capacity) {
        int oldest = insertionOrder.front();
        insertionOrder.pop();
        present.erase(oldest);
        evictedItems.push_back(oldest);
    }

    insertionOrder.push(page);
    present.insert(page);
}

std::vector<int> FIFOCache::getCacheState() const {
    // std::queue has no iterators, so copy it to expose contents (oldest -> newest)
    std::queue<int> copy = insertionOrder;
    std::vector<int> result;
    result.reserve(copy.size());
    while (!copy.empty()) {
        result.push_back(copy.front());
        copy.pop();
    }
    return result;
}

std::string FIFOCache::name() const {
    return "FIFO (First In First Out)";
}

void FIFOCache::reset(size_t newCapacity) {
    CachePolicy::reset(newCapacity);
    std::queue<int> empty;
    std::swap(insertionOrder, empty);
    present.clear();
}
