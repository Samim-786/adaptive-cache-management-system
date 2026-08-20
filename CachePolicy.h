// CachePolicy.h
// -----------------------------------------------------------------------------
// Abstract base class that defines the common interface every cache eviction
// policy (LRU, LFU, FIFO, MRU, Random) must implement. This enables runtime
// polymorphism so the CacheSimulator can operate on a CachePolicy* pointer
// regardless of the concrete strategy chosen by the user.
// -----------------------------------------------------------------------------
#pragma once

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

class CachePolicy {
protected:
    size_t capacity;                     // Maximum number of items the cache can hold
    size_t hits;                         // Number of cache hits
    size_t misses;                       // Number of cache misses
    std::vector<int> evictedItems;       // History of evicted page IDs (in eviction order)

public:
    explicit CachePolicy(size_t cap)
        : capacity(cap), hits(0), misses(0) {}

    virtual ~CachePolicy() = default;

    // Process a single page access request according to the concrete policy.
    // Must update hits/misses and evictedItems internally.
    virtual void access(int page) = 0;

    // Returns a snapshot of the items currently stored in the cache.
    // The ordering is policy-specific (e.g. MRU-first for LRU/MRU caches).
    virtual std::vector<int> getCacheState() const = 0;

    // Human readable name of the policy, used for menus and reports.
    virtual std::string name() const = 0;

    // Resets hit/miss/eviction statistics. Derived classes should override
    // this to also clear their internal data structures, calling
    // CachePolicy::resetStats() first.
    virtual void reset(size_t newCapacity) { capacity = newCapacity; resetStats(); }

    // ---- Shared statistics accessors (common to every policy) -------------
    size_t getHits() const { return hits; }
    size_t getMisses() const { return misses; }
    size_t getCapacity() const { return capacity; }
    size_t getTotalRequests() const { return hits + misses; }

    double getHitRatio() const {
        size_t total = getTotalRequests();
        return total == 0 ? 0.0 : (static_cast<double>(hits) / static_cast<double>(total)) * 100.0;
    }

    const std::vector<int>& getEvictedItems() const { return evictedItems; }

    // Pretty-prints the current cache statistics and contents to stdout.
    void displayState() const {
        std::cout << "\n----- " << name() << " Cache State -----\n";
        std::cout << "Capacity      : " << capacity << "\n";
        std::cout << "Hits          : " << hits << "\n";
        std::cout << "Misses        : " << misses << "\n";
        std::cout << "Hit Ratio     : " << getHitRatio() << " %\n";

        std::cout << "Evicted Items : ";
        if (evictedItems.empty()) {
            std::cout << "(none)";
        } else {
            for (size_t i = 0; i < evictedItems.size(); ++i) {
                std::cout << evictedItems[i] << (i + 1 < evictedItems.size() ? ", " : "");
            }
        }
        std::cout << "\n";

        std::cout << "Current Cache : [ ";
        for (int page : getCacheState()) {
            std::cout << page << " ";
        }
        std::cout << "]\n";
        std::cout << "----------------------------------\n";
    }

protected:
    // Clears only the statistics; derived classes clear their own containers.
    void resetStats() {
        hits = 0;
        misses = 0;
        evictedItems.clear();
    }
};
