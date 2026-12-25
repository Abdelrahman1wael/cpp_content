// ============================================================================
// B08. std::unordered_multiset — Hash Bag, Single Erase & Bag Algebra
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> B Associative
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <iterator>, <string>, <unordered_set>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Hash Bag Internals, Contiguous Equal Keys & Erasure
//     Phase 1: Contiguous Equal-Key Clustering, count(), equal_range() & clear()
//     Phase 2: erase(val) vs erase(find(val)) & Bounded-Count Erasure
//
//   LEVEL 2 — O(N) Bag Algebra, Inventory Matching & Trade-offs
//     Phase 3: Multiset Bag Intersection (min(freqA, freqB)) in O(N + M)
//     Phase 4: Most Frequent Element & Token-Pool Consumption (Ransom Note)
//     Phase 5: Custom Struct Hash Bag & unordered_multiset vs unordered_map<T,int>
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - insert / find / erase(it) : O(1) average
//   - count(x) / erase(x)       : O(freq(x)) average
//   - bagIntersection           : O(N + M) average
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: HASH BAG INTERNALS & EQUAL-KEY CLUSTERING
// ============================================================================
// `std::unordered_multiset<T>` is a hash table that allows duplicate elements:
//   1. `ms.insert(x)` always inserts a new node and returns `iterator`.
//   2. C++ Standard Guarantee: all elements with the same key are stored
//      ADJACENTLY in the same bucket, so `ms.equal_range(x)` spans all copies
//      of `x` in O(1) average lookup + O(freq(x)) traversal!
//   3. `ms.clear()` destroys all elements (`size() == 0`) while keeping
//      `bucket_count()` intact; call `ms.rehash(0)` if you want to shrink.

void demonstrateUnorderedMultisetBasics() {
    std::cout << "=== Phase 1: std::unordered_multiset Basics ===\n";
    std::unordered_multiset<int> pool = {10, 8, 10, 9, 10, 7};
    pool.reserve(16);

    std::cout << "  Total items: " << pool.size()
              << ", count(10)=" << pool.count(10)
              << ", buckets=" << pool.bucket_count() << "\n";

    auto [first, last] = pool.equal_range(10);
    std::cout << "  Clustered 10s via equal_range: ";
    for (auto it = first; it != last; ++it) std::cout << *it << " ";
    std::cout << "\n";
}

// ============================================================================
// LEVEL 1 — PHASE 2: ERASE(VAL) VS ERASE(IT) & BOUNDED ERASURE
// ============================================================================

// [SIMPLE-1] Erase at most ONE occurrence of `val` in O(1) average time.
bool eraseOneFromPool(std::unordered_multiset<int>& pool, int val) {
    auto it = pool.find(val);
    if (it == pool.end()) return false;
    pool.erase(it); // Only removes this single node!
    return true;
}

// [SIMPLE-2] Erase up to `limit` occurrences of `val`.
size_t eraseUpToKFromPool(std::unordered_multiset<int>& pool,
                          int val, size_t limit) {
    auto [it, endIt] = pool.equal_range(val);
    size_t erased = 0;
    while (it != endIt && erased < limit) {
        it = pool.erase(it);
        ++erased;
    }
    return erased;
}

// ============================================================================
// LEVEL 2 — PHASE 3: MULTISET BAG INTERSECTION & PERMUTATION CHECK
// ============================================================================

// [MEDIUM-1] Multiset Bag Intersection (LeetCode 350):
// Returns each shared element `min(freqA, freqB)` times in O(N + M) average!
// Strategy: build an `unordered_multiset` from the smaller vector, then for
// each `x` in the larger vector, if `find(x)` succeeds, emit `x` and erase
// THAT single iterator!
std::vector<int> bagIntersection(const std::vector<int>& a,
                                 const std::vector<int>& b) {
    if (a.size() > b.size()) return bagIntersection(b, a);
    std::unordered_multiset<int> pool(a.begin(), a.end());
    std::vector<int> out;

    for (int x : b) {
        auto it = pool.find(x);
        if (it != pool.end()) {
            out.push_back(x);
            pool.erase(it); // Consume one matching copy
        }
    }
    return out;
}

// [MEDIUM-2] Check if two vectors are permutations of each other (same multiset)
// in O(N) average time without sorting!
bool arePermutations(const std::vector<int>& a, const std::vector<int>& b) {
    if (a.size() != b.size()) return false;
    std::unordered_multiset<int> pool(a.begin(), a.end());
    for (int x : b) {
        auto it = pool.find(x);
        if (it == pool.end()) return false;
        pool.erase(it);
    }
    return pool.empty();
}

// ============================================================================
// LEVEL 2 — PHASE 4: MOST FREQUENT ELEMENT & TOKEN-POOL CONSUMPTION
// ============================================================================

// [MEDIUM-3] Find the most frequent value in an `unordered_multiset` without
// building a separate frequency map, by walking contiguous equal-key groups!
// Note: Because `unordered_multiset` guarantees equal keys are adjacent, we can
// walk `it` until `*it != key` to measure each group's size in O(N) total!
std::pair<int, size_t> mostFrequentInPool(const std::unordered_multiset<int>& pool) {
    assert(!pool.empty());
    int bestVal = 0;
    size_t bestCount = 0;

    for (auto it = pool.begin(); it != pool.end();) {
        const int key = *it;
        size_t count = 0;
        while (it != pool.end() && *it == key) {
            ++count;
            ++it;
        }
        if (count > bestCount || (count == bestCount && key < bestVal)) {
            bestCount = count;
            bestVal = key;
        }
    }
    return {bestVal, bestCount};
}

// [HARD-1] Token-Pool / Ransom-Note Feasibility Check:
// Returns true if `requiredTokens` can all be formed by consuming tokens
// from `availablePool` (each token in `availablePool` can be used at most once).
bool canFulfillFromPool(const std::vector<std::string>& availablePool,
                        const std::vector<std::string>& requiredTokens) {
    if (requiredTokens.size() > availablePool.size()) return false;
    std::unordered_multiset<std::string> bag(availablePool.begin(),
                                             availablePool.end());
    for (const auto& req : requiredTokens) {
        auto it = bag.find(req);
        if (it == bag.end()) return false;
        bag.erase(it);
    }
    return true;
}

// ============================================================================
// LEVEL 2 — PHASE 5: CUSTOM HASH BAG & ARCHITECTURE TRADE-OFFS
// ============================================================================
// TRADE-OFF: `std::unordered_multiset<T>` vs `std::unordered_map<T, size_t>`:
//   - If you have 1,000,000 copies of the number `42`, `unordered_multiset`
//     allocates 1,000,000 linked-list nodes, whereas `unordered_map<int, size_t>`
//     stores `{42: 1000000}` in ONE node!
//   - Prefer `unordered_multiset<T>` when multiplicity per key is small, when
//     you need individual node handles (`extract()`), or when storing distinct
//     objects that only compare equal on a subset of fields!

struct EventTag {
    int category;
    int code;
    bool operator==(const EventTag& o) const {
        return category == o.category && code == o.code;
    }
};

struct EventTagHash {
    size_t operator()(const EventTag& t) const noexcept {
        size_t h1 = std::hash<int>{}(t.category);
        size_t h2 = std::hash<int>{}(t.code);
        return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));
    }
};

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== Phase 6A: Traced `bagIntersection` ===\n";
    // a = {4, 9, 4, 5}, b = {9, 4, 9, 8, 4}
    // Smaller is `a` -> pool = {4, 4, 5, 9}
    // Walk `b`:
    //   9 -> found in pool -> emit 9, erase one 9 -> pool={4, 4, 5}
    //   4 -> found in pool -> emit 4, erase one 4 -> pool={4, 5}
    //   9 -> not found -> skip
    //   8 -> not found -> skip
    //   4 -> found in pool -> emit 4, erase one 4 -> pool={5}
    // Result: {9, 4, 4} (two 4s and one 9!).
    auto inter = bagIntersection({4, 9, 4, 5}, {9, 4, 9, 8, 4});
    std::cout << "  Bag intersection: ";
    for (int x : inter) std::cout << x << " ";
    std::cout << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    std::unordered_multiset<int> pool = {10, 8, 10, 9, 10, 7};
    assert(pool.size() == 6 && pool.count(10) == 3);
    assert(eraseOneFromPool(pool, 10) && pool.count(10) == 2);
    assert(!eraseOneFromPool(pool, 999));
    assert(eraseUpToKFromPool(pool, 10, 1) == 1 && pool.count(10) == 1);
    pool.clear();
    assert(pool.empty());

    // Phase 3 tests: bagIntersection & arePermutations
    auto inter = bagIntersection({4, 9, 4, 5}, {9, 4, 9, 8, 4});
    std::sort(inter.begin(), inter.end());
    assert((inter == std::vector<int>{4, 4, 9}));

    assert(arePermutations({1, 2, 2, 3}, {3, 2, 1, 2}));
    assert(!arePermutations({1, 2, 2}, {1, 1, 2}));

    // Phase 4 tests: mostFrequentInPool & canFulfillFromPool
    std::unordered_multiset<int> scores = {5, 10, 8, 10, 7, 10, 8};
    assert((mostFrequentInPool(scores) == std::pair<int, size_t>{10, 3}));

    assert(canFulfillFromPool({"a", "b", "a", "c"}, {"a", "a", "c"}));
    assert(!canFulfillFromPool({"a", "b", "c"}, {"a", "a"}));

    // Phase 5 tests: Custom EventTagHash bag
    std::unordered_multiset<EventTag, EventTagHash> events;
    events.insert({1, 200});
    events.insert({1, 200});
    events.insert({2, 404});
    assert(events.count({1, 200}) == 2 && events.count({2, 404}) == 1);

    std::cout << "\n[PASS] All B08 std::unordered_multiset assertions passed!\n";
}

int main() {
    demonstrateUnorderedMultisetBasics();
    runTracedExamples();
    runSelfTests();
    return 0;
}
