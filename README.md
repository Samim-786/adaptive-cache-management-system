Author: Samim Aktar

# Adaptive Cache Management System

A C++17, menu-driven console application that implements and benchmarks five
classic cache eviction policies — **LRU**, **LFU**, **FIFO**, **MRU**, and
**Random Replacement** — behind a common object-oriented interface.

---

## 1. Project Overview

Caches are size-limited, and once they are full, something has to be evicted
to make room for a new item. *Which* item gets evicted is decided by a
**replacement policy**. This project lets you:

- Enter a cache capacity and a stream of "page requests" (page/key IDs).
- Pick a policy and watch it process the stream, tracking hits, misses,
  evictions, and the live cache contents.
- Run the **same** workload through **all five policies at once** and get a
  side-by-side benchmark table (hit ratio + execution time), so you can see
  which strategy performs best for a given access pattern.

The system is built for correctness (each policy is textbook-accurate) and
for performance (every policy runs in **O(1) average time per access**).

---

## 2. Architecture

The project follows classic OOP: an abstract base class defines the
contract, and each policy is a self-contained derived class. `CacheSimulator`
is the only class that knows about menus/console I/O; the cache classes never
touch `std::cin`/`std::cout` except for the shared `displayState()` helper
inherited from the base class.

```
AdaptiveCacheManagementSystem/
├── CachePolicy.h        Abstract base class (interface + shared stats logic)
├── LRUCache.h/.cpp       Least Recently Used
├── LFUCache.h/.cpp       Least Frequently Used
├── FIFOCache.h/.cpp      First In First Out
├── MRUCache.h/.cpp       Most Recently Used
├── RandomCache.h/.cpp    Random Replacement
├── CacheSimulator.h/.cpp Menu-driven UI, workload input, benchmarking
├── main.cpp              Entry point
├── Makefile               Build helper
└── README.md
```

### Class diagram (conceptual)

```
                     ┌────────────────────┐
                     │    CachePolicy      │  (abstract)
                     │--------------------│
                     │ #capacity           │
                     │ #hits, #misses      │
                     │ #evictedItems        │
                     │--------------------│
                     │ +access(page)=0     │
                     │ +getCacheState()=0   │
                     │ +name()=0            │
                     │ +displayState()      │
                     │ +getHitRatio()        │
                     └─────────▲───────────┘
        ┌───────────┬──────────┼──────────┬────────────┐
        │            │          │           │            │
   ┌────┴───┐   ┌────┴───┐  ┌───┴────┐  ┌───┴───┐   ┌────┴─────┐
   │LRUCache│   │LFUCache│  │FIFOCache│  │MRUCache│   │RandomCache│
   └────────┘   └────────┘  └────────┘  └────────┘   └──────────┘
```

`CacheSimulator` holds cache objects behind `std::unique_ptr<CachePolicy>`,
so the whole system operates through **runtime polymorphism** — the
simulator never needs to know which concrete policy it's driving.

---

## 3. Cache Policies

| Policy | Eviction Rule | Core Data Structures |
|--------|---------------|----------------------|
| **LRU** | Evict the item that hasn't been used for the longest time | `std::list<int>` (recency order) + `std::unordered_map<int, list::iterator>` |
| **LFU** | Evict the item with the smallest access frequency (ties → least recently used) | `std::unordered_map` for frequency + frequency-bucketed `std::list`s + a tracked `minFreq` |
| **FIFO** | Evict the item that arrived first, regardless of usage | `std::queue<int>` (arrival order) + `std::unordered_set<int>` (membership) |
| **MRU** | Evict the item that was used *most* recently | `std::list<int>` (recency order) + `std::unordered_map<int, list::iterator>` |
| **Random** | Evict a uniformly random item currently in the cache | `std::vector<int>` + `std::unordered_map<int,size_t>` (index) + `std::mt19937` |

### Why these data structures?

- **LRU/MRU** use a doubly linked list (`std::list`) so that moving an item
  to the front on a hit, and removing an item from the back/front on
  eviction, are both O(1) — no shifting of elements. The `unordered_map`
  gives O(1) translation from a page ID to its list node.
- **LFU** uses the well-known *O(1) LFU* technique: pages are grouped into
  "frequency buckets" (`frequency -> list of pages`). A `minFreq` counter
  always points at the lowest non-empty bucket, so eviction never has to
  scan for the minimum frequency.
- **FIFO** only cares about arrival order and membership, so a `queue` +
  `unordered_set` is the leanest structure that supports both in O(1).
- **Random** stores pages in a `vector` for O(1) random-index access, and
  removes an evicted entry with the classic *swap-with-last, then pop_back*
  trick to avoid shifting elements.

---

## 4. Time Complexity

| Operation | LRU | LFU | FIFO | MRU | Random |
|-----------|-----|-----|------|-----|--------|
| Hit       | O(1) | O(1) | O(1) | O(1) | O(1) |
| Miss (no eviction) | O(1) | O(1) | O(1) | O(1) | O(1) |
| Miss (with eviction) | O(1) | O(1) amortized | O(1) | O(1) | O(1) |
| Space     | O(capacity) | O(capacity) | O(capacity) | O(capacity) | O(capacity) |

All five policies process a workload of *n* requests in **O(n) total time**
on average, which is what makes the head-to-head benchmark meaningful — the
differences you see in "Execution Time" reflect constant-factor overhead
(e.g. LFU's extra bucket bookkeeping) rather than asymptotic complexity.

---

## 5. Building

### Option A: Makefile
```bash
make          # builds ./adaptive_cache
make run      # builds and runs
make clean    # removes build artifacts
```

### Option B: Direct g++
```bash
g++ -std=c++17 -Wall -Wextra -O2 -o adaptive_cache \
    main.cpp CacheSimulator.cpp LRUCache.cpp LFUCache.cpp \
    FIFOCache.cpp MRUCache.cpp RandomCache.cpp
```

Requires a C++17-capable compiler (GCC ≥ 7, Clang ≥ 5, MSVC ≥ 19.14).

---

## 6. Usage

Run the executable and follow the on-screen menu:

```
============================================
   Adaptive Cache Management System
============================================
1. Simulate a single cache policy
2. Benchmark & compare all cache policies
3. Exit
Select an option:
```

- **Option 1** asks for a capacity, a policy, and a sequence of page
  requests (space-separated integers), then prints the final cache state
  and statistics.
- **Option 2** asks for a capacity and a page request sequence once, then
  runs it through *all five* policies and prints a comparison table.

---

## 7. Example Output

Workload: capacity = `3`, requests = `1 2 3 1 4 2 5 1 2 3 4 1 6 2 3`

```
----- LRU (Least Recently Used) Cache State -----
Capacity      : 3
Hits          : 2
Misses        : 13
Hit Ratio     : 13.3333 %
Evicted Items : 2, 3, 1, 4, 5, 1, 4, 2, 5, 4, 1
Current Cache : [ 3 2 6 ]
----------------------------------
Execution Time: 0.0050 ms
```

Benchmark summary for the same workload across every policy:

```
================= BENCHMARK SUMMARY =================
Policy                          Hits    Misses   Hit Ratio     Time (ms)
------------------------------------------------------------------------
LRU (Least Recently Used)          2        13      13.33%      0.0050
LFU (Least Frequently Used)        5        10      33.33%      0.0051
FIFO (First In First Out)          2        13      13.33%      0.0017
MRU (Most Recently Used)           6         9      40.00%      0.0018
Random Replacement                 7         8      46.67%      0.0135
========================================================================
Best Hit Ratio : Random Replacement (46.67%)
```

> Note: `RandomCache`'s exact hit/miss counts and execution time will vary
> slightly between runs since it uses a seeded `std::mt19937` PRNG. All
> other policies are fully deterministic for a given workload.

---

## 8. Design Notes / Encapsulation

- All internal containers (`order`, `pageFreq`, `insertionOrder`, etc.) are
  `private`/`protected` — never exposed directly. External code can only
  observe cache contents through `getCacheState()`, which returns a
  read-only snapshot (`std::vector<int>`).
- Shared bookkeeping (hit/miss counters, eviction history, hit-ratio math,
  and the `displayState()` pretty-printer) lives once in `CachePolicy`,
  so every derived class gets it for free and stays focused purely on its
  eviction logic.
- `CacheSimulator` owns policy instances via `std::unique_ptr<CachePolicy>`
  — RAII guarantees clean-up, and polymorphism means adding a 6th policy
  later only requires a new derived class plus one line in
  `CacheSimulator::createPolicy()`.

---

## 9. Future Improvements

- **Thread safety**: add a mutex-guarded variant for concurrent access from
  multiple threads (useful for simulating multi-client cache servers).
- **Adaptive/hybrid policies**: implement ARC (Adaptive Replacement Cache)
  or a Segmented LRU that blends recency and frequency signals.
- **File/CSV workload input**: allow page request sequences to be loaded
  from a trace file instead of typed in, for large-scale benchmarking.
- **Persistent metrics export**: dump benchmark results to CSV/JSON for
  plotting hit-ratio curves across varying capacities.
- **Unit tests**: add a GoogleTest/Catch2 suite covering edge cases
  (capacity = 0, repeated identical requests, single-item capacity).
- **Weighted/variable-size items**: extend the model beyond uniform "page"
  units to support byte-sized cache entries.

---

## 10. License

Provided as-is for educational and portfolio purposes.
