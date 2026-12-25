// ============================================================================
// B10. Associative Container Selection Matrix & Dual-Index Architecture
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> B Associative
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <map>, <set>, <string>, <unordered_map>, <unordered_set>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Complete STL Associative Matrix & Generic Container Helpers
//     Phase 1: 9-Way Selection Matrix (Ordered, Unordered & Sorted Vector)
//     Phase 2: Generic Template Helpers (containsKey, getOrDefault, eraseIf)
//
//   LEVEL 2 — Decision Engine, Dual-Index Engine & FlatSortedMap
//     Phase 3: Programmatic Container Recommendation Engine
//     Phase 4: Dual-Index Leaderboard (unordered_map + ordered set)
//     Phase 5: FlatSortedMap (Cache-Friendly Sorted Vector Alternative)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Ordered (set / map / multi*)     : O(log N) ops, Red-Black Tree
//   - Unordered (unordered_*)          : O(1) avg ops, Hash Table
//   - FlatSortedMap (static read-heavy): O(log N) lookup, contiguous cache!
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: THE COMPLETE ASSOCIATIVE CONTAINER MATRIX
// ============================================================================
//
// +----------------------+----------+------+------+---------+----------------+
// | Container            | Lookup   |Order | Dups | Payload | Invalidation   |
// +----------------------+----------+------+------+---------+----------------+
// | std::set<K>          | O(log N) | Yes  | No   | No      | Other it valid |
// | std::multiset<K>     | O(log N) | Yes  | Yes  | No      | Other it valid |
// | std::map<K,V>        | O(log N) | Yes  | No   | Yes     | Other it valid |
// | std::multimap<K,V>   | O(log N) | Yes  | Yes  | Yes     | Other it valid |
// | std::unordered_set   | O(1) avg | No   | No   | No      | Rehash -> it!  |
// | std::unordered_multi*| O(1) avg | No   | Yes  | No/Yes  | Rehash -> it!  |
// | std::unordered_map   | O(1) avg | No   | No   | Yes     | Rehash -> it!  |
// | FlatSortedVector     | O(log N) | Yes  | Opt  | Opt     | Insert/erase!  |
// +----------------------+----------+------+------+---------+----------------+
//
// Rule of Thumb:
//   1. Need `lower_bound` / `upper_bound` / sorted iteration? -> Ordered (`set`/`map`).
//   2. Only need fast exact-key lookup / deduplication?      -> Unordered (`unordered_*`).
//   3. Built once, queried 1M times, small keys?            -> `FlatSortedMap` (vector).

// ============================================================================
// LEVEL 1 — PHASE 2: GENERIC TEMPLATE HELPERS ACROSS ALL CONTAINERS
// ============================================================================

// [SIMPLE-1] Uniform `containsKey` (polyfilling C++20 `.contains()` in C++17):
template <typename AssocContainer, typename Key>
bool containsKey(const AssocContainer& c, const Key& k) {
    return c.find(k) != c.end();
}

// [SIMPLE-2] Safe map lookup returning `defaultVal` without inserting missing key:
template <typename MapType, typename Key, typename Value>
Value getOrDefault(const MapType& m, const Key& k, const Value& defaultVal) {
    auto it = m.find(k);
    return (it != m.end()) ? it->second : defaultVal;
}

// [MEDIUM-1] Generic `eraseIf` (polyfilling C++20 `std::erase_if` for all
// ordered and unordered associative containers in C++17!):
// Works on set, multiset, map, multimap, unordered_set, unordered_map, etc.
template <typename AssocContainer, typename Pred>
size_t eraseIf(AssocContainer& c, Pred pred) {
    size_t removed = 0;
    for (auto it = c.begin(); it != c.end();) {
        if (pred(*it)) {
            it = c.erase(it);
            ++removed;
        } else {
            ++it;
        }
    }
    return removed;
}

// ============================================================================
// LEVEL 2 — PHASE 3: PROGRAMMATIC CONTAINER DECISION ENGINE
// ============================================================================

struct WorkloadRequirements {
    bool needsSortedOrder;
    bool needsRangeQueries;
    bool allowDuplicateKeys;
    bool hasKeyValuePayload;
    bool isStaticReadMostly;
};

std::string recommendContainer(const WorkloadRequirements& req) {
    if (req.isStaticReadMostly && !req.allowDuplicateKeys) {
        return req.hasKeyValuePayload
            ? "FlatSortedMap (sorted std::vector<pair<K, V>>)"
            : "Sorted std::vector<K> + std::binary_search";
    }
    if (req.needsSortedOrder || req.needsRangeQueries) {
        if (req.hasKeyValuePayload) {
            return req.allowDuplicateKeys ? "std::multimap" : "std::map";
        }
        return req.allowDuplicateKeys ? "std::multiset" : "std::set";
    }
    if (req.hasKeyValuePayload) {
        return req.allowDuplicateKeys
            ? "std::unordered_multimap"
            : "std::unordered_map";
    }
    return req.allowDuplicateKeys
        ? "std::unordered_multiset"
        : "std::unordered_set";
}

// ============================================================================
// LEVEL 2 — PHASE 4: DUAL-INDEX LEADERBOARD (UNORDERED_MAP + ORDERED SET)
// ============================================================================
// Classic System Design Pattern:
//   Sometimes ONE container isn't enough!
//   Suppose you need BOTH:
//     - O(1) update/lookup of a player's score by `id`
//     - O(log N) Top-K leaderboard and range-count of scores in `[lo, hi]`
//   Solution: Pair `std::unordered_map<int, int> scoreById_` with
//             `std::set<std::pair<int, int>> ranked_` storing `(-score, id)`!
//   On `setScore(id, newScore)`:
//     1. If `id` already exists with `oldScore`, erase `(-oldScore, id)` from `ranked_`.
//     2. Update `scoreById_[id] = newScore`.
//     3. Insert `(-newScore, id)` into `ranked_`.

class LeaderboardEngine {
public:
    void setScore(int id, int newScore) {
        if (auto it = scoreById_.find(id); it != scoreById_.end()) {
            ranked_.erase({-it->second, id});
            it->second = newScore;
        } else {
            scoreById_.emplace(id, newScore);
        }
        ranked_.emplace(-newScore, id);
    }

    bool removePlayer(int id) {
        auto it = scoreById_.find(id);
        if (it == scoreById_.end()) return false;
        ranked_.erase({-it->second, id});
        scoreById_.erase(it);
        return true;
    }

    std::pair<bool, int> getScore(int id) const {
        auto it = scoreById_.find(id);
        if (it == scoreById_.end()) return {false, 0};
        return {true, it->second};
    }

    // Returns top-K `(id, score)` pairs in O(K) time!
    std::vector<std::pair<int, int>> topK(size_t k) const {
        std::vector<std::pair<int, int>> out;
        out.reserve(std::min(k, ranked_.size()));
        for (auto it = ranked_.begin();
             it != ranked_.end() && out.size() < k; ++it) {
            out.emplace_back(it->second, -it->first);
        }
        return out;
    }

    size_t size() const { return scoreById_.size(); }

private:
    std::unordered_map<int, int> scoreById_;
    std::set<std::pair<int, int>> ranked_; // (-score, id)
};

// ============================================================================
// LEVEL 2 — PHASE 5: FLATSORTEDMAP (CACHE-FRIENDLY SORTED VECTOR)
// ============================================================================
// `std::map` allocates 1 heap node (~48 bytes) per entry, causing pointer-chasing
// cache misses. When entries are loaded in a batch and queried frequently, a
// sorted `std::vector<std::pair<K, V>>` uses ~4x less memory and is often
// 3-5x faster for lookups despite O(log N) binary search!

template <typename K, typename V>
class FlatSortedMap {
public:
    void insertBulk(std::vector<std::pair<K, V>> items) {
        data_ = std::move(items);
        std::sort(data_.begin(), data_.end(),
                  [](const auto& a, const auto& b) { return a.first < b.first; });
        // Deduplicate keeping last/first occurrence
        auto newEnd = std::unique(
            data_.begin(), data_.end(),
            [](const auto& a, const auto& b) { return a.first == b.first; });
        data_.erase(newEnd, data_.end());
    }

    const V* find(const K& key) const {
        auto it = std::lower_bound(
            data_.begin(), data_.end(), key,
            [](const std::pair<K, V>& elem, const K& k) {
                return elem.first < k;
            });
        if (it != data_.end() && it->first == key) {
            return &it->second;
        }
        return nullptr;
    }

    size_t size() const { return data_.size(); }

private:
    std::vector<std::pair<K, V>> data_;
};

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced Dual-Index LeaderboardEngine ===\n";
    // 1. setScore(1, 88), setScore(2, 95), setScore(3, 76)
    //    ranked_ = {(-95, 2), (-88, 1), (-76, 3)}
    // 2. setScore(3, 99) -> erases (-76, 3), updates map[3]=99, inserts (-99, 3)
    //    ranked_ = {(-99, 3), (-95, 2), (-88, 1)}
    // 3. topK(2) -> [(3, 99), (2, 95)]
    LeaderboardEngine lb;
    lb.setScore(1, 88);
    lb.setScore(2, 95);
    lb.setScore(3, 76);
    lb.setScore(3, 99);
    auto top2 = lb.topK(2);
    std::cout << "  Top 2: ";
    for (const auto& [id, score] : top2) {
        std::cout << "(id=" << id << ", score=" << score << ") ";
    }
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Container Recommendation Samples ===\n";
    std::cout << "  Read-only static KV -> "
              << recommendContainer({true, true, false, true, true}) << "\n";
    std::cout << "  Fast dedup stream   -> "
              << recommendContainer({false, false, false, false, false}) << "\n";
}

void runSelfTests() {
    // Phase 2 tests: Generic helpers across set, map, unordered_map
    std::set<int> activeIDs = {1, 2, 3, 4};
    std::map<int, int> latestScore = {{1, 88}, {2, 95}, {3, 76}, {4, 60}};
    assert(containsKey(activeIDs, 2) && !containsKey(activeIDs, 99));
    assert(getOrDefault(latestScore, 2, -1) == 95);
    assert(getOrDefault(latestScore, 99, -1) == -1);

    assert(eraseIf(activeIDs, [](int id) { return id % 2 == 0; }) == 2);
    assert((activeIDs == std::set<int>{1, 3}));

    std::unordered_map<std::string, int> umap = {{"a", 5}, {"b", 20}, {"c", 8}};
    assert(eraseIf(umap, [](const auto& kv) { return kv.second < 10; }) == 2);
    assert(umap.size() == 1 && containsKey(umap, "b"));

    // Phase 3 tests: Recommendation engine
    assert(recommendContainer({true, false, false, true, false}) == "std::map");
    assert(recommendContainer({false, false, true, false, false}) ==
           "std::unordered_multiset");

    // Phase 4 tests: LeaderboardEngine
    LeaderboardEngine lb;
    lb.setScore(1, 88);
    lb.setScore(2, 95);
    lb.setScore(3, 76);
    lb.setScore(3, 99);
    assert((lb.getScore(3) == std::pair<bool, int>{true, 99}));
    assert((lb.topK(2) == std::vector<std::pair<int, int>>{{3, 99}, {2, 95}}));
    assert(lb.removePlayer(2) && !lb.getScore(2).first && lb.size() == 2);

    // Phase 5 tests: FlatSortedMap
    FlatSortedMap<int, std::string> fmap;
    fmap.insertBulk({{30, "C"}, {10, "A"}, {20, "B"}, {20, "B_dup"}});
    assert(fmap.size() == 3);
    assert(fmap.find(20) != nullptr && *fmap.find(20) == "B");
    assert(fmap.find(99) == nullptr);

    std::cout << "\n[PASS] All B10 container selection & dual-index assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
