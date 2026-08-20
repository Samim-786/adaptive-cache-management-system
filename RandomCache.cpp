// RandomCache.cpp
#include "RandomCache.h"
#include <chrono>

RandomCache::RandomCache(size_t cap)
    : CachePolicy(cap),
      rng(static_cast<unsigned int>(
          std::chrono::steady_clock::now().time_since_epoch().count())) {}

void RandomCache::removeAtIndex(size_t idx) {
    // Swap-and-pop for O(1) removal from an unordered vector
    size_t lastIdx = pages.size() - 1;
    int movedPage = pages[lastIdx];

    pages[idx] = movedPage;
    indexOf[movedPage] = idx;

    pages.pop_back();
}

void RandomCache::access(int page) {
    auto it = indexOf.find(page);

    if (it != indexOf.end()) {
        // ---- HIT: random policy needs no reordering ----
        ++hits;
        return;
    }

    // ---- MISS ----
    ++misses;

    if (capacity == 0) return;

    if (pages.size() >= capacity) {
        std::uniform_int_distribution<size_t> dist(0, pages.size() - 1);
        size_t evictIdx = dist(rng);
        int evictedPage = pages[evictIdx];

        evictedItems.push_back(evictedPage);
        indexOf.erase(evictedPage);
        removeAtIndex(evictIdx);
    }

    pages.push_back(page);
    indexOf[page] = pages.size() - 1;
}

std::vector<int> RandomCache::getCacheState() const {
    return pages;
}

std::string RandomCache::name() const {
    return "Random Replacement";
}

void RandomCache::reset(size_t newCapacity) {
    CachePolicy::reset(newCapacity);
    pages.clear();
    indexOf.clear();
}
