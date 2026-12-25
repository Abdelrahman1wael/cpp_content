// ============================================================================
// B07. std::unordered_map — O(1) Lookup, Subarray Sum K & LRU Cache
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> B Associative
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <list>, <string>, <unordered_map>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Hash Map Fundamentals, Safe Lookup & C++17 Insertion
//     Phase 1: find() vs operator[] Silent-Insert Pitfall & reserve()
//     Phase 2: C++17 try_emplace / insert_or_assign, Two-Sum & First Unique
//
//   LEVEL 2 — Classic O(N) HashMap Patterns & O(1) LRU Cache
//     Phase 3: Grouping by Canonical Key (Group Anagrams)
//     Phase 4: Prefix Sum + HashMap (Count Subarrays with Sum == K)
//     Phase 5: O(1) LRU Cache (std::list + std::unordered_map + splice)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - find / insert / try_emplace / erase : O(1) average
//   - Two-Sum / Subarray Sum == K         : O(N) average time, O(N) space
//   - LRUCache::get / LRUCache::put       : O(1) average time
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <list>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: FIND() VS OPERATOR[] & RESERVE()
// ============================================================================
// Just like `std::map`, `unordered_map::operator[](k)` INSERTS `{k, Value{}}`
// whenever `k` is missing. For read-only lookups, ALWAYS use `.find(k)` or `.at(k)`.
//
// Performance tip:
//   `m.max_load_factor(0.75f);`
//   `m.reserve(expectedCount);`
//   Keeping load factor <= 0.75 reduces hash collisions and avoids rehashes!

void demonstrateSafeLookup() {
    std::cout << "=== Phase 1: Safe O(1) Lookup ===\n";
    std::unordered_map<int, std::string> directory;
    directory.max_load_factor(0.75f);
    directory.reserve(16);
    directory.emplace(101, "Maya");
    directory.emplace(102, "Tariq");

    for (int query : {101, 999}) {
        if (auto it = directory.find(query); it != directory.end()) {
            std::cout << "  " << query << " -> " << it->second << "\n";
        } else {
            std::cout << "  " << query << " -> Not found (size still "
                      << directory.size() << ")\n";
        }
    }
}

// ============================================================================
// LEVEL 1 — PHASE 2: C++17 INSERTION, TWO-SUM & FIRST UNIQUE (SIMPLE -> MED)
// ============================================================================

// [SIMPLE-1] Two-Sum Returning Indices in O(N) average time, O(N) space:
// Stores `value -> index` as we scan left-to-right so we never match `i` with `i`.
std::pair<int, int> twoSumIndices(const std::vector<int>& nums, int target) {
    std::unordered_map<int, int> indexByVal;
    indexByVal.reserve(nums.size());

    for (size_t i = 0; i < nums.size(); ++i) {
        int need = target - nums[i];
        if (auto it = indexByVal.find(need); it != indexByVal.end()) {
            return {it->second, static_cast<int>(i)};
        }
        // try_emplace keeps the earliest index if duplicate values appear
        indexByVal.try_emplace(nums[i], static_cast<int>(i));
    }
    return {-1, -1};
}

// [SIMPLE-2] First Non-Repeating Character Index in O(N) time:
int firstUniqueCharIndex(const std::string& s) {
    std::unordered_map<char, int> freq;
    for (char ch : s) ++freq[ch];
    for (size_t i = 0; i < s.size(); ++i) {
        if (freq[s[i]] == 1) return static_cast<int>(i);
    }
    return -1;
}

// ============================================================================
// LEVEL 2 — PHASE 3: GROUPING BY CANONICAL KEY (MEDIUM)
// ============================================================================

// [MEDIUM-1] Group Anagrams in O(N * L log L) time:
// Two strings are anagrams iff their sorted character sequences are identical.
// Using the sorted string as the `unordered_map` key groups all anagrams
// into buckets in a single pass.
std::vector<std::vector<std::string>> groupAnagrams(
    const std::vector<std::string>& words) {
    std::unordered_map<std::string, std::vector<std::string>> buckets;
    buckets.reserve(words.size());

    for (const std::string& w : words) {
        std::string key = w;
        std::sort(key.begin(), key.end());
        buckets[std::move(key)].push_back(w);
    }

    std::vector<std::vector<std::string>> groups;
    groups.reserve(buckets.size());
    for (auto& [key, list] : buckets) {
        (void)key;
        groups.push_back(std::move(list));
    }
    return groups;
}

// ============================================================================
// LEVEL 2 — PHASE 4: PREFIX SUM + HASHMAP (SUBARRAY SUM EQUALS K)
// ============================================================================

// [HARD-1] Count Contiguous Subarrays Whose Sum Equals `k` (LeetCode 560):
// Works even with NEGATIVE numbers and zeros (where sliding window fails!).
// Core Identity:
//   `sum(j .. i) == k`  <=>  `pref[i] - pref[j - 1] == k`
//                        <=>  `pref[j - 1] == pref[i] - k`
// So at each index `i` with running prefix sum `running`:
//   1. Look up `running - k` in `prefixFreq` and add its frequency to `count`.
//   2. Increment `prefixFreq[running]`.
// CRITICAL: Initialize `prefixFreq[0] = 1` so subarrays starting at index 0
//           with `running == k` are counted!
// Complexity: O(N) average time, O(N) space.
int countSubarraysWithSumK(const std::vector<int>& nums, int k) {
    std::unordered_map<long long, int> prefixFreq;
    prefixFreq.reserve(nums.size() + 1);
    prefixFreq[0] = 1;

    long long running = 0;
    int total = 0;
    for (int x : nums) {
        running += x;
        if (auto it = prefixFreq.find(running - k); it != prefixFreq.end()) {
            total += it->second;
        }
        ++prefixFreq[running];
    }
    return total;
}

// ============================================================================
// LEVEL 2 — PHASE 5: O(1) LRU CACHE (LIST + UNORDERED_MAP + SPLICE)
// ============================================================================
// Least Recently Used (LRU) Cache with fixed `capacity`:
//   - `std::list<std::pair<int, int>> order_`: doubly linked list holding
//     `(key, value)` from MOST recently used (front) to LEAST recently used (back).
//   - `std::unordered_map<int, ListIter> pos_`: maps `key -> list iterator` in O(1).
//   - `order_.splice(order_.begin(), order_, it)` moves an existing node to the
//     front in O(1) with ZERO heap allocations and WITHOUT invalidating `it`!

class LRUCache {
public:
    explicit LRUCache(size_t capacity) : cap_(capacity) {
        assert(capacity > 0);
        pos_.reserve(capacity);
    }

    // Returns `{true, value}` if present (and promotes to front), else `{false, -1}`.
    std::pair<bool, int> get(int key) {
        auto it = pos_.find(key);
        if (it == pos_.end()) return {false, -1};
        order_.splice(order_.begin(), order_, it->second);
        return {true, it->second->second};
    }

    void put(int key, int value) {
        if (auto it = pos_.find(key); it != pos_.end()) {
            it->second->second = value;
            order_.splice(order_.begin(), order_, it->second);
            return;
        }
        if (order_.size() == cap_) {
            int evictedKey = order_.back().first;
            order_.pop_back();
            pos_.erase(evictedKey);
        }
        order_.emplace_front(key, value);
        pos_[key] = order_.begin();
    }

    size_t size() const { return order_.size(); }

private:
    using ListIter = std::list<std::pair<int, int>>::iterator;
    size_t cap_;
    std::list<std::pair<int, int>> order_;
    std::unordered_map<int, ListIter> pos_;
};

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== Phase 6A: Traced `countSubarraysWithSumK` (k=3) ===\n";
    // Input: {1, 2, -1, 1, 2}, k = 3
    // Init: prefixFreq = {0: 1}, running = 0, total = 0
    //   x= 1: running=1, need=-2 (none),        prefixFreq={0:1, 1:1}
    //   x= 2: running=3, need= 0 (+1 -> tot=1), prefixFreq={0:1, 1:1, 3:1}
    //   x=-1: running=2, need=-1 (none),        prefixFreq={0:1, 1:1, 3:1, 2:1}
    //   x= 1: running=3, need= 0 (+1 -> tot=2), prefixFreq={0:1, 1:1, 3:2, 2:1}
    //   x= 2: running=5, need= 2 (+1 -> tot=3), prefixFreq={0:1, 1:1, 3:2, 2:1, 5:1}
    // Subarrays summing to 3: [1,2], [1,2,-1,1], [2,-1,1,2]... wait:
    //   [1,2]=3 (at x=2), [1,2,-1,1]=3 (at x=1), and [1,2] at end (running=5, 5-2=3 -> [1,2])!
    //   Total = 3!
    int cnt = countSubarraysWithSumK({1, 2, -1, 1, 2}, 3);
    std::cout << "  Subarrays with sum 3 = " << cnt << "\n";

    std::cout << "\n=== Phase 6B: Traced LRUCache (cap=2) ===\n";
    //   put(1, 10) -> order: [(1,10)]
    //   put(2, 20) -> order: [(2,20), (1,10)]
    //   get(1)     -> returns 10, splices (1,10) to front: [(1,10), (2,20)]
    //   put(3, 30) -> cap full! Evicts back (2,20), inserts (3,30): [(3,30), (1,10)]
    //   get(2)     -> miss!
    LRUCache cache(2);
    cache.put(1, 10);
    cache.put(2, 20);
    std::cout << "  get(1)=" << cache.get(1).second << "\n";
    cache.put(3, 30);
    std::cout << "  get(2) hit? " << (cache.get(2).first ? "yes" : "no")
              << ", get(3)=" << cache.get(3).second << "\n";
}

void runSelfTests() {
    // Phase 2 tests: Two-Sum & First Unique
    assert((twoSumIndices({2, 7, 11, 15}, 9) == std::pair<int, int>{0, 1}));
    assert((twoSumIndices({3, 3}, 6) == std::pair<int, int>{0, 1}));
    assert((twoSumIndices({1, 2, 3}, 99) == std::pair<int, int>{-1, -1}));

    assert(firstUniqueCharIndex("leetcode") == 0);
    assert(firstUniqueCharIndex("loveleetcode") == 2);
    assert(firstUniqueCharIndex("aabb") == -1);

    // Phase 3 tests: Group Anagrams
    auto groups = groupAnagrams({"eat", "tea", "tan", "ate", "nat", "bat"});
    assert(groups.size() == 3);

    // Phase 4 tests: Subarray Sum == K
    assert(countSubarraysWithSumK({1, 2, -1, 1, 2}, 3) == 3);
    assert(countSubarraysWithSumK({1, 1, 1}, 2) == 2);
    assert(countSubarraysWithSumK({0, 0, 0}, 0) == 6);

    // Phase 5 tests: LRUCache
    LRUCache lru(2);
    lru.put(1, 100);
    lru.put(2, 200);
    assert((lru.get(1) == std::pair<bool, int>{true, 100}));
    lru.put(3, 300); // Evicts key 2
    assert(!lru.get(2).first);
    lru.put(1, 111); // Updates key 1 and promotes to MRU
    lru.put(4, 400); // Evicts key 3 (since 1 was promoted!)
    assert(!lru.get(3).first);
    assert((lru.get(1) == std::pair<bool, int>{true, 111}));
    assert((lru.get(4) == std::pair<bool, int>{true, 400}));

    std::cout << "\n[PASS] All B07 std::unordered_map assertions passed!\n";
}

int main() {
    demonstrateSafeLookup();
    runTracedExamples();
    runSelfTests();
    return 0;
}
