// ============================================================================
// B01. std::pair<T1, T2> — Deep Dive, Patterns & Multi-Criteria Ranking
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> B Associative
// Standard: C++17 (<utility>, <algorithm>, <tuple>, <vector>, <cassert>)
//
// WHAT THIS FILE COVERS:
//   1. Anatomy & Memory Layout of std::pair<T1, T2>
//   2. Construction: braces, std::make_pair, C++17 CTAD, std::piecewise_construct
//   3. Unpacking: .first/.second, std::tie / std::ignore, C++17 structured bindings
//   4. Lexicographical Comparison & Strict Weak Ordering in std::sort
//   5. [SIMPLE]   Multi-criteria sorting (score descending, ID ascending)
//   6. [MEDIUM]   Aligned & two-pointer ID-merged delta computation
//   7. [MEDIUM]   Grouping & aggregating sorted pair streams
//   8. [HARD]     Top-K selection via std::partial_sort (O(N log K))
//   9. [HARD]     Interval merging & sweep-line events using std::pair<int, int>
//  10. [HARD]     Index-preserving sort (coordinate / rank mapping)
//  11. Step-by-step traced walkthroughs & <cassert> self-test suite
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <limits>
#include <set>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

// ============================================================================
// SECTION 1: CONSTRUCTION, UNPACKING & C++17 ERGONOMICS
// ============================================================================
// std::pair<T1, T2> is a minimal struct-like class template in <utility>:
//   template <class T1, class T2>
//   struct pair {
//       T1 first;
//       T2 second;
//       ...
//   };
//
// Key properties:
//   - Direct public members: `p.first` and `p.second` (O(1) access, zero overhead).
//   - Value semantics: copying a pair copies both members; moving moves both.
//   - Swap: `std::swap(p1, p2)` or `p1.swap(p2)` swaps first with first, second
//     with second.
//   - C++17 Class Template Argument Deduction (CTAD):
//       std::pair p(101, 95.5);   // deduced as std::pair<int, double>
//   - C++17 Structured Bindings:
//       auto [id, score] = p;     // copies members into named bindings
//       const auto& [idRef, sRef] = p; // binds by const reference (no copy)

struct HeavyTag {
    int code;
    std::string label;
    HeavyTag(int c, std::string l) : code(c), label(std::move(l)) {}
};

void demonstratePairBasics() {
    std::cout << "=== 1. Construction & Unpacking ===\n";

    // 1a. Explicit type, brace initialization, and std::make_pair
    std::pair<int, int> p1{101, 88};
    auto p2 = std::make_pair(102, 92); // deduces std::pair<int, int>

    // 1b. C++17 CTAD (no need for make_pair or explicit angle brackets)
    std::pair p3(103, std::string("Alpha"));

    // 1c. C++17 structured bindings (read-only ref vs mutable ref)
    const auto& [id3, name3] = p3;
    std::cout << "  p3 = (" << id3 << ", " << name3 << ")\n";

    auto& [id1, score1] = p1;
    score1 += 2; // Mutates p1.second directly!
    std::cout << "  p1 after +2 via structured binding ref = ("
              << p1.first << ", " << p1.second << ")\n";

    // 1d. std::tie + std::ignore (useful when assigning into existing variables)
    int extractedScore = 0;
    std::tie(std::ignore, extractedScore) = p2;
    std::cout << "  p2.second via std::tie = " << extractedScore << "\n";

    // 1e. std::piecewise_construct: constructs `first` and `second` in-place
    //     from separate argument tuples without creating temporary objects.
    std::pair<HeavyTag, std::string> p4(
        std::piecewise_construct,
        std::forward_as_tuple(7, "Core"),
        std::forward_as_tuple(5, '*') // constructs std::string(5, '*') -> "*****"
    );
    std::cout << "  piecewise_construct: (" << p4.first.code << ":"
              << p4.first.label << ", " << p4.second << ")\n";

    // 1f. Swapping pairs
    std::swap(p1, p2);
    std::cout << "  after swap(p1, p2): p1=(" << p1.first << "," << p1.second
              << "), p2=(" << p2.first << "," << p2.second << ")\n";
}

// ============================================================================
// SECTION 2: LEXICOGRAPHICAL COMPARISON & STRICT WEAK ORDERING
// ============================================================================
// By default, std::pair defines all six relational operators (<, <=, >, >=, ==, !=)
// lexicographically:
//   a < b  is equivalent to:
//     (a.first < b.first) || (!(b.first < a.first) && (a.second < b.second))
//
// That means:
//   (10, 99) < (20, 1)   -> true   (because 10 < 20)
//   (10, 5)  < (10, 8)   -> true   (first ties, 5 < 8)
//   (10, 8)  < (10, 8)   -> false  (irreflexive)
//
// CRITICAL RULE FOR CUSTOM COMPARATORS (Strict Weak Ordering):
//   A comparator `cmp(a, b)` passed to std::sort MUST return `false` when a == b
//   (irreflexivity). Never write `a.second >= b.second`! Using `>=` breaks
//   strict weak ordering and can cause out-of-bounds memory reads / crashes.
//   Always use strict `<` or `>`.

// [SIMPLE] Sort (id, score) descending by score, tie-break ascending by id.
// Complexity: O(N log N) comparisons, O(log N) stack space (Introsort).
void sortLeaderboard(std::vector<std::pair<int, int>>& records) {
    std::sort(records.begin(), records.end(),
              [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
                  if (a.second != b.second) {
                      return a.second > b.second; // Higher score comes first
                  }
                  return a.first < b.first;       // Tie-break: smaller ID first
              });
}

// Alternative trick using std::pair's built-in lexicographical order:
//   Negate the primary key if sorting descending!
//   Comparing std::pair(-a.second, a.first) < std::pair(-b.second, b.first)
//   automatically gives descending score, ascending ID (watch out for INT_MIN).
void sortLeaderboardViaNegatedKey(std::vector<std::pair<int, int>>& records) {
    std::sort(records.begin(), records.end(),
              [](const auto& a, const auto& b) {
                  return std::pair(-a.second, a.first) <
                         std::pair(-b.second, b.first);
              });
}

// ============================================================================
// SECTION 3: PAIRING, MERGING & DELTA COMPUTATION (MEDIUM)
// ============================================================================

// [MEDIUM-1] Index-aligned delta computation:
// Given two parallel vectors of (id, score) pairs, compute (id, followUp - base)
// wherever baseline[i].first == followUp[i].first.
// Complexity: O(min(N, M)) time, O(min(N, M)) output space.
std::vector<std::pair<int, int>> computeProgressDeltas(
    const std::vector<std::pair<int, int>>& baseline,
    const std::vector<std::pair<int, int>>& followUp) {
    std::vector<std::pair<int, int>> deltas;
    const size_t limit = std::min(baseline.size(), followUp.size());
    deltas.reserve(limit);

    for (size_t i = 0; i < limit; ++i) {
        if (baseline[i].first == followUp[i].first) {
            deltas.emplace_back(baseline[i].first,
                                followUp[i].second - baseline[i].second);
        }
    }
    return deltas;
}

// [MEDIUM-2] General ID-merged delta computation (Two-Pointer Merge):
// Real datasets often have missing IDs or unsorted records.
// Strategy:
//   1. Copy and sort both lists by `.first` (ID ascending).
//   2. Walk two pointers `i` and `j`:
//        - If b[i].first < f[j].first: advance `i` (no follow-up for this ID)
//        - If f[j].first < b[i].first: advance `j` (no baseline for this ID)
//        - If equal: record `(id, f[j].second - b[i].second)`, advance both.
// Complexity: O(N log N + M log M) for sorting, O(N + M) for the merge pass.
std::vector<std::pair<int, int>> computeMergedDeltasById(
    std::vector<std::pair<int, int>> baseline,
    std::vector<std::pair<int, int>> followUp) {
    auto byId = [](const auto& a, const auto& b) {
        return a.first < b.first;
    };
    std::sort(baseline.begin(), baseline.end(), byId);
    std::sort(followUp.begin(), followUp.end(), byId);

    std::vector<std::pair<int, int>> deltas;
    size_t i = 0;
    size_t j = 0;
    while (i < baseline.size() && j < followUp.size()) {
        if (baseline[i].first < followUp[j].first) {
            ++i;
        } else if (followUp[j].first < baseline[i].first) {
            ++j;
        } else {
            deltas.emplace_back(baseline[i].first,
                                followUp[j].second - baseline[i].second);
            ++i;
            ++j;
        }
    }
    return deltas;
}

// [MEDIUM-3] Group & sum values by key using sorted pairs:
// Given arbitrary (key, value) pairs, aggregate total value per distinct key
// without allocating a hash map or tree map.
// Complexity: O(N log N) time, O(1) extra space beyond output.
std::vector<std::pair<int, long long>> aggregateByKey(
    std::vector<std::pair<int, int>> items) {
    if (items.empty()) return {};

    // Sort by key ascending (default pair::operator< sorts by first, then second)
    std::sort(items.begin(), items.end());

    std::vector<std::pair<int, long long>> grouped;
    grouped.emplace_back(items[0].first, static_cast<long long>(items[0].second));

    for (size_t i = 1; i < items.size(); ++i) {
        if (items[i].first == grouped.back().first) {
            grouped.back().second += items[i].second;
        } else {
            grouped.emplace_back(items[i].first,
                                 static_cast<long long>(items[i].second));
        }
    }
    return grouped;
}

// ============================================================================
// SECTION 4: TOP-K SELECTION, INTERVALS & INDEX-PRESERVING SORT (HARD)
// ============================================================================

// [HARD-1] Return top-K records whose gain >= minGain.
// Optimization over full sort:
//   Uses std::partial_sort when k < filtered.size(), which runs in O(M log K)
//   instead of O(M log M), where M is the number of filtered records.
std::vector<std::pair<int, int>> topImprovedRecords(
    const std::vector<std::pair<int, int>>& deltas, int minGain, size_t k) {
    if (k == 0) return {};

    std::vector<std::pair<int, int>> filtered;
    filtered.reserve(deltas.size());
    for (const auto& p : deltas) {
        if (p.second >= minGain) {
            filtered.push_back(p);
        }
    }

    auto cmp = [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    };

    const size_t topCount = std::min(k, filtered.size());
    std::partial_sort(filtered.begin(),
                      filtered.begin() + static_cast<std::ptrdiff_t>(topCount),
                      filtered.end(), cmp);
    filtered.resize(topCount);
    return filtered;
}

// [HARD-2] Merge overlapping closed intervals represented as pair<start, end>:
// Classic interview & systems pattern:
//   1. Sort intervals lexicographically (by start ascending, then end ascending).
//   2. Maintain `merged`: if current.start <= merged.back().second, extend
//      `merged.back().second = max(merged.back().second, current.second)`.
//   3. Otherwise push a new disjoint interval.
// Complexity: O(N log N) time.
std::vector<std::pair<int, int>> mergeIntervals(
    std::vector<std::pair<int, int>> intervals) {
    if (intervals.empty()) return {};

    std::sort(intervals.begin(), intervals.end());
    std::vector<std::pair<int, int>> merged;
    merged.push_back(intervals[0]);

    for (size_t i = 1; i < intervals.size(); ++i) {
        if (intervals[i].first <= merged.back().second) {
            merged.back().second =
                std::max(merged.back().second, intervals[i].second);
        } else {
            merged.push_back(intervals[i]);
        }
    }
    return merged;
}

// [HARD-3] Sweep-line maximum overlap using event pairs (coordinate, delta):
// For each half-open interval [start, end), emit (start, +1) and (end, -1).
// Sorting pairs lexicographically places `-1` (departures) BEFORE `+1`
// (arrivals) at the exact same coordinate! That guarantees [1, 3) and [3, 5)
// do NOT falsely overlap at coordinate 3.
// Complexity: O(N log N) time.
int maxConcurrentIntervals(const std::vector<std::pair<int, int>>& halfOpen) {
    std::vector<std::pair<int, int>> events;
    events.reserve(halfOpen.size() * 2);

    for (const auto& [start, end] : halfOpen) {
        if (start < end) {
            events.emplace_back(start, +1);
            events.emplace_back(end, -1);
        }
    }

    std::sort(events.begin(), events.end());

    int current = 0;
    int best = 0;
    for (const auto& [coord, delta] : events) {
        (void)coord;
        current += delta;
        best = std::max(best, current);
    }
    return best;
}

// [HARD-4] Index-preserving sort (Rank / Coordinate Compression):
// Given raw values `[40, 10, 40, 25]`, pair each with its original index:
//   `(40, 0), (10, 1), (40, 2), (25, 3)`
// After sorting:
//   `(10, 1), (25, 3), (40, 0), (40, 2)`
// Now we know both the sorted order AND where each element originally lived,
// and we can assign dense 0-based ranks `[2, 0, 2, 1]` in O(N log N).
std::vector<int> computeDenseRanks(const std::vector<int>& values) {
    const size_t n = values.size();
    std::vector<std::pair<int, size_t>> indexed;
    indexed.reserve(n);
    for (size_t i = 0; i < n; ++i) {
        indexed.emplace_back(values[i], i);
    }

    std::sort(indexed.begin(), indexed.end());

    std::vector<int> ranks(n, 0);
    int currentRank = 0;
    for (size_t i = 0; i < n; ++i) {
        if (i > 0 && indexed[i].first != indexed[i - 1].first) {
            ++currentRank;
        }
        ranks[indexed[i].second] = currentRank;
    }
    return ranks;
}

// [HARD-5] Binary Search on a Sorted Vector of Pairs (`std::lower_bound`):
// Given `(id, score)` pairs sorted by `id` ascending, find the score for
// `targetId` in O(log N) without writing a custom comparator by probing with
// `{targetId, INT_MIN}`! (Every real pair with `.first == targetId` is >=
// `{targetId, INT_MIN}`.)
std::pair<bool, int> lookupBySortedPairId(
    const std::vector<std::pair<int, int>>& sortedById, int targetId) {
    auto it = std::lower_bound(
        sortedById.begin(), sortedById.end(),
        std::pair<int, int>{targetId, std::numeric_limits<int>::min()}
    );
    if (it != sortedById.end() && it->first == targetId) {
        return {true, it->second};
    }
    return {false, 0};
}

// [HARD-6] Using `std::pair` as a Key in Associative Containers:
//   - `std::set<std::pair<int, int>>` and `std::map<std::pair<int, int>, V>`
//     work out of the box because `std::pair` defines `operator<`.
//   - `std::unordered_map<std::pair<int, int>, V>` FAILS to compile unless you
//     supply a custom hash functor, because the C++17 STL has no `std::hash`
//     specialization for `std::pair`!
struct PairHash {
    size_t operator()(const std::pair<int, int>& p) const noexcept {
        size_t h1 = std::hash<int>{}(p.first);
        size_t h2 = std::hash<int>{}(p.second);
        // Boost-style hash combine avoids symmetry collisions like (1,2) == (2,1)
        return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));
    }
};

// ============================================================================
// SECTION 5: STEP-BY-STEP TRACED WALKTHROUGHS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== 2. Traced Example A: Leaderboard Multi-Criteria Sort ===\n";
    // Input:
    //   (103, 86), (101, 86), (102, 72), (104, 90)
    // Comparator:
    //   score descending, then id ascending.
    // Step-by-step comparison outcome:
    //   1. (104, 90) has highest score (90)               -> rank 0
    //   2. (101, 86) vs (103, 86): scores tie at 86,
    //      101 < 103 so (101, 86) precedes (103, 86)      -> rank 1, rank 2
    //   3. (102, 72) has lowest score (72)                -> rank 3
    std::vector<std::pair<int, int>> board = {
        {103, 86}, {101, 86}, {102, 72}, {104, 90}
    };
    sortLeaderboard(board);
    std::cout << "  Sorted board: ";
    for (const auto& [id, score] : board) {
        std::cout << "(" << id << "," << score << ") ";
    }
    std::cout << "\n";

    std::cout << "\n=== 3. Traced Example B: Two-Pointer ID-Merged Deltas ===\n";
    // Baseline (unsorted): {(105, 50), (101, 70), (103, 80)}
    //   -> sorted by ID:   [(101, 70), (103, 80), (105, 50)]
    // FollowUp (unsorted): {(103, 92), (102, 60), (101, 85)}
    //   -> sorted by ID:   [(101, 85), (102, 60), (103, 92)]
    // Trace (i in baseline, j in followUp):
    //   Step 1: i=0 (101,70), j=0 (101,85) -> IDs match (101) -> emit (101, +15), i=1, j=1
    //   Step 2: i=1 (103,80), j=1 (102,60) -> 102 < 103        -> advance j=2
    //   Step 3: i=1 (103,80), j=2 (103,92) -> IDs match (103) -> emit (103, +12), i=2, j=3
    //   Loop ends (j == 3). ID 105 had no follow-up; ID 102 had no baseline.
    auto mergedDeltas = computeMergedDeltasById(
        {{105, 50}, {101, 70}, {103, 80}},
        {{103, 92}, {102, 60}, {101, 85}}
    );
    std::cout << "  Merged deltas: ";
    for (const auto& [id, delta] : mergedDeltas) {
        std::cout << "(" << id << ", +" << delta << ") ";
    }
    std::cout << "\n";

    std::cout << "\n=== 4. Traced Example C: Interval Merge ===\n";
    // Input:  {(5, 8), (1, 3), (2, 6), (10, 12)}
    // Sorted: [(1, 3), (2, 6), (5, 8), (10, 12)]
    // Trace:
    //   Start: merged = [(1, 3)]
    //   (2, 6):  2 <= 3 (overlaps!) -> merged.back() becomes (1, max(3, 6)) = (1, 6)
    //   (5, 8):  5 <= 6 (overlaps!) -> merged.back() becomes (1, max(6, 8)) = (1, 8)
    //   (10,12): 10 > 8 (disjoint!)  -> push (10, 12)
    // Output: [(1, 8), (10, 12)]
    auto merged = mergeIntervals({{5, 8}, {1, 3}, {2, 6}, {10, 12}});
    std::cout << "  Merged intervals: ";
    for (const auto& [s, e] : merged) {
        std::cout << "[" << s << "," << e << "] ";
    }
    std::cout << "\n";
}

// ============================================================================
// SECTION 6: SELF-TESTS (<cassert>)
// ============================================================================

void runSelfTests() {
    // Test 1: Lexicographical comparison sanity
    assert((std::pair<int, int>{10, 99} < std::pair<int, int>{20, 1}));
    assert((std::pair<int, int>{10, 5} < std::pair<int, int>{10, 8}));
    assert(!(std::pair<int, int>{10, 8} < std::pair<int, int>{10, 8}));

    // Test 2: sortLeaderboard & negated-key equivalence
    std::vector<std::pair<int, int>> r1 = {{103, 86}, {101, 86}, {102, 72}, {104, 90}};
    auto r2 = r1;
    sortLeaderboard(r1);
    sortLeaderboardViaNegatedKey(r2);
    std::vector<std::pair<int, int>> expectedBoard = {{104, 90}, {101, 86}, {103, 86}, {102, 72}};
    assert(r1 == expectedBoard);
    assert(r2 == expectedBoard);

    // Test 3: Index-aligned computeProgressDeltas
    std::vector<std::pair<int, int>> base = {{101, 74}, {102, 68}, {103, 81}};
    std::vector<std::pair<int, int>> fup  = {{101, 86}, {102, 72}, {103, 90}};
    auto deltas = computeProgressDeltas(base, fup);
    assert((deltas == std::vector<std::pair<int, int>>{{101, 12}, {102, 4}, {103, 9}}));

    // Test 4: Two-pointer computeMergedDeltasById
    auto mergedDeltas = computeMergedDeltasById(
        {{105, 50}, {101, 70}, {103, 80}},
        {{103, 92}, {102, 60}, {101, 85}}
    );
    assert((mergedDeltas == std::vector<std::pair<int, int>>{{101, 15}, {103, 12}}));

    // Test 5: topImprovedRecords (Top-K with minGain filter)
    auto top2 = topImprovedRecords(deltas, 5, 2);
    assert((top2 == std::vector<std::pair<int, int>>{{101, 12}, {103, 9}}));
    assert(topImprovedRecords(deltas, 50, 3).empty());
    assert(topImprovedRecords(deltas, 0, 0).empty());

    // Test 6: aggregateByKey
    auto agg = aggregateByKey({{2, 10}, {1, 5}, {2, 20}, {3, 7}, {1, 3}});
    assert((agg == std::vector<std::pair<int, long long>>{{1, 8}, {2, 30}, {3, 7}}));

    // Test 7: mergeIntervals & maxConcurrentIntervals
    auto iv = mergeIntervals({{5, 8}, {1, 3}, {2, 6}, {10, 12}});
    assert((iv == std::vector<std::pair<int, int>>{{1, 8}, {10, 12}}));
    assert(maxConcurrentIntervals({{1, 3}, {3, 5}, {2, 4}, {2, 6}}) == 3);

    // Test 8: computeDenseRanks (index-preserving sort)
    assert((computeDenseRanks({40, 10, 40, 25}) == std::vector<int>{2, 0, 2, 1}));

    // Test 9: Binary search on sorted pair vector & PairHash unordered_map
    std::vector<std::pair<int, int>> sortedPairs = {{10, 500}, {20, 750}, {35, 900}};
    assert((lookupBySortedPairId(sortedPairs, 20) == std::pair<bool, int>{true, 750}));
    assert(!lookupBySortedPairId(sortedPairs, 25).first);

    std::set<std::pair<int, int>> orderedSet = {{2, 1}, {1, 5}, {1, 2}};
    assert(orderedSet.begin()->first == 1 && orderedSet.begin()->second == 2);

    std::unordered_map<std::pair<int, int>, int, PairHash> gridCounts;
    gridCounts[{3, 4}] = 10;
    gridCounts[{4, 3}] = 20; // Distinct from {3, 4}
    assert((gridCounts[{3, 4}] == 10 && gridCounts[{4, 3}] == 20));

    std::cout << "\n[PASS] All std::pair self-tests passed!\n";
}

int main() {
    demonstratePairBasics();
    runTracedExamples();
    runSelfTests();
    return 0;
}
