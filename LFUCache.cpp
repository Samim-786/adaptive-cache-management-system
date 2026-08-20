// LFUCache.cpp
#include "LFUCache.h"
#include <algorithm>

LFUCache::LFUCache(size_t cap) : CachePolicy(cap), minFreq(0) {}

void LFUCache::touch(int page) {
    int freq = pageFreq[page];

    // Remove the page from its current frequency bucket
    freqBuckets[freq].erase(pageIter[page]);
    if (freqBuckets[freq].empty()) {
        freqBuckets.erase(freq);
        if (minFreq == static_cast<size_t>(freq)) {
            ++minFreq; // the old minimum bucket is now empty
        }
    }

    // Insert into the next frequency bucket
    int newFreq = freq + 1;
    pageFreq[page] = newFreq;
    freqBuckets[newFreq].push_front(page);
    pageIter[page] = freqBuckets[newFreq].begin();
}

void LFUCache::access(int page) {
    if (capacity == 0) {
        ++misses;
        return;
    }

    auto it = pageFreq.find(page);
    if (it != pageFreq.end()) {
        // ---- HIT ----
        ++hits;
        touch(page);
        return;
    }

    // ---- MISS ----
    ++misses;

    if (pageFreq.size() >= capacity) {
        // Evict the least frequently used page; ties broken by LRU
        // (back of the minFreq bucket = least recently used among equals)
        int evictPage = freqBuckets[minFreq].back();
        freqBuckets[minFreq].pop_back();
        if (freqBuckets[minFreq].empty()) {
            freqBuckets.erase(minFreq);
        }
        pageFreq.erase(evictPage);
        pageIter.erase(evictPage);
        evictedItems.push_back(evictPage);
    }

    // Insert the new page with frequency 1
    pageFreq[page] = 1;
    freqBuckets[1].push_front(page);
    pageIter[page] = freqBuckets[1].begin();
    minFreq = 1;
}

std::vector<int> LFUCache::getCacheState() const {
    // Report pages grouped from highest frequency to lowest for readability
    std::vector<std::pair<int, int>> items; // (page, freq)
    items.reserve(pageFreq.size());
    for (const auto& kv : pageFreq) {
        items.emplace_back(kv.first, kv.second);
    }
    std::sort(items.begin(), items.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });

    std::vector<int> result;
    result.reserve(items.size());
    for (const auto& kv : items) result.push_back(kv.first);
    return result;
}

std::string LFUCache::name() const {
    return "LFU (Least Frequently Used)";
}

void LFUCache::reset(size_t newCapacity) {
    CachePolicy::reset(newCapacity);
    pageFreq.clear();
    freqBuckets.clear();
    pageIter.clear();
    minFreq = 0;
}
