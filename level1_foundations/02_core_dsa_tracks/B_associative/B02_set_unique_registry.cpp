// ============================================================================
// B02. std::set & std::multiset — Red-Black Tree, Set Algebra & Range Bounds
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> B Associative
// Standard: C++17 (<algorithm>, <cassert>, <cmath>, <cstddef>, <functional>, <iostream>, <iterator>, <set>, <string>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Red-Black Tree Internals, Insert/Erase & Set Algebra
//     Phase 1: Tree Node Stability, Immutability of Keys & insert().second
//     Phase 2: Deduplication & Set Algebra (Union, Intersection, Difference)
//
//   LEVEL 2 — Bounds, Custom Comparators, Multiset & C++17 Node Handles
//     Phase 3: lower_bound / upper_bound, Closest Value & First Missing ID (MEX)
//     Phase 4: Custom Comparators, Equivalence & Transparent Lookup (std::less<>)
//     Phase 5: std::multiset Pitfalls, Disjoint Interval Tracker & C++17 merge()
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - insert / erase / find / lower_bound / upper_bound : O(log N)
//   - std::set_intersection / set_union / set_difference: O(N + M)
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <functional>
#include <iostream>
#include <iterator>
#include <set>
#include <string>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: RED-BLACK TREE BASICS & KEY IMMUTABILITY
// ============================================================================
// `std::set<T>` is a self-balancing Binary Search Tree (Red-Black Tree):
//   - Elements are always stored in sorted order (by `<` or custom comparator).
//   - Keys are IMMUTABLE (`*it` is `const T&`) because mutating a key in-place
//     would silently corrupt the BST ordering invariant.
//   - Pointer & iterator stability: inserting or erasing OTHER elements never
//     invalidates iterators/references to remaining elements!
//   - `s.insert(x)` returns `std::pair<iterator, bool>` where `.second` is
//     `true` if `x` was newly inserted, or `false` if `x` was already present.

void demonstrateSetBasics() {
    std::cout << "=== Phase 1: std::set Insert, Erase & Iterator Stability ===\n";
    std::set<int> reg;

    auto [it1, inserted1] = reg.insert(102);
    auto [it2, inserted2] = reg.insert(102); // Duplicate!
    assert(inserted1 && !inserted2 && it1 == it2);

    reg.insert({105, 101, 103});
    // `it1` (pointing to 102) is STILL valid after inserting 105, 101, 103!
    std::cout << "  Sorted registry: ";
    for (int id : reg) std::cout << id << " ";
    std::cout << "| *it1=" << *it1 << "\n";
}

// ============================================================================
// LEVEL 1 — PHASE 2: DEDUPLICATION & SET ALGEBRA (SIMPLE -> MEDIUM)
// ============================================================================

// [SIMPLE-1] Count unique IDs from an unsorted log in O(N log N) time.
int countUniqueIds(const std::vector<int>& log) {
    return static_cast<int>(std::set<int>(log.begin(), log.end()).size());
}

// [MEDIUM-1] Set Intersection (A n B) in O(N + M) using `std::set_intersection`:
// Faster than calling `b.count(x)` for every `x` in `a` (which is O(N log M))
// when both sets are similar in size.
std::vector<int> setIntersection(const std::set<int>& a, const std::set<int>& b) {
    std::vector<int> common;
    std::set_intersection(a.begin(), a.end(),
                          b.begin(), b.end(),
                          std::back_inserter(common));
    return common;
}

// [MEDIUM-2] Set Union (A u B) and Set Difference (A \ B) in O(N + M).
std::vector<int> setUnion(const std::set<int>& a, const std::set<int>& b) {
    std::vector<int> out;
    std::set_union(a.begin(), a.end(), b.begin(), b.end(), std::back_inserter(out));
    return out;
}

std::vector<int> setDifference(const std::set<int>& a, const std::set<int>& b) {
    std::vector<int> out;
    std::set_difference(a.begin(), a.end(), b.begin(), b.end(), std::back_inserter(out));
    return out;
}

// [MEDIUM-3] Symmetric Difference (elements in A or B, but NOT both) in O(N + M).
std::vector<int> setSymmetricDifference(const std::set<int>& a,
                                        const std::set<int>& b) {
    std::vector<int> out;
    std::set_symmetric_difference(a.begin(), a.end(),
                                  b.begin(), b.end(),
                                  std::back_inserter(out));
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 3: LOWER_BOUND, CLOSEST VALUE & FIRST MISSING ID
// ============================================================================
// IMPORTANT: Always call `s.lower_bound(x)` (the member function, O(log N)),
// NEVER `std::lower_bound(s.begin(), s.end(), x)` (which is O(N) on a tree
// because `std::set::iterator` is bidirectional, NOT random-access!).

// [MEDIUM-4] Erase all elements in `[lo, hi]` using `lower_bound` + `upper_bound`.
size_t eraseRangeInclusive(std::set<int>& s, int lo, int hi) {
    if (lo > hi) return 0;
    auto first = s.lower_bound(lo); // First element >= lo
    auto last = s.upper_bound(hi);  // First element > hi
    size_t count = static_cast<size_t>(std::distance(first, last));
    s.erase(first, last);
    return count;
}

// [HARD-1] Find the closest value to `target` in O(log N) time:
// `it = s.lower_bound(target)` gives the smallest value >= target.
// Its predecessor `std::prev(it)` (if `it != s.begin()`) gives the largest
// value < target. The closest value MUST be one of those two!
std::pair<bool, int> closestValue(const std::set<int>& s, int target) {
    if (s.empty()) return {false, 0};
    auto it = s.lower_bound(target);
    if (it == s.begin()) return {true, *it};
    if (it == s.end()) return {true, *std::prev(it)};

    int upper = *it;
    int lower = *std::prev(it);
    // Tie-break: prefer smaller value on exact tie
    if (std::abs(target - lower) <= std::abs(upper - target)) {
        return {true, lower};
    }
    return {true, upper};
}

// [HARD-2] First missing integer >= `startId` (MEX-style gap finder):
// Starts at `lower_bound(startId)` and walks until `*it != expected`.
int firstMissingIdFrom(const std::set<int>& activeIds, int startId) {
    int expected = startId;
    for (auto it = activeIds.lower_bound(startId); it != activeIds.end(); ++it) {
        if (*it != expected) return expected;
        ++expected;
    }
    return expected;
}

// ============================================================================
// LEVEL 2 — PHASE 4: CUSTOM COMPARATORS, EQUIVALENCE & TRANSPARENT LOOKUP
// ============================================================================
// EQUIVALENCE vs EQUALITY:
//   `std::set` never calls `operator==`! Two keys `a` and `b` are considered
//   equivalent (duplicates) if `!cmp(a, b) && !cmp(b, a)`.
//   Pitfall: If you sort Tasks by `priority` ONLY in a `std::set`, two different
//   tasks with the SAME priority will be treated as duplicates and rejected!
//   Always include a unique tie-breaker (like `id`) in your comparator!

struct TaskKey {
    int priority;
    int id;
};

struct TaskKeyCmp {
    bool operator()(const TaskKey& a, const TaskKey& b) const {
        if (a.priority != b.priority) return a.priority > b.priority; // High first
        return a.id < b.id;                                          // Unique tie-break
    }
};

// C++14/17 Transparent Comparator (`std::less<>` / `is_transparent`):
// `std::set<std::string, std::less<>>` lets you call `dict.find("alpha")`
// using a `const char*` WITHOUT allocating a temporary `std::string`!
void demonstrateTransparentLookup() {
    std::set<std::string, std::less<>> dict = {"alpha", "beta", "gamma"};
    // Compares `std::string` against `const char*` directly (zero allocation):
    assert(dict.find("beta") != dict.end());
    assert(dict.find("delta") == dict.end());
}

// ============================================================================
// LEVEL 2 — PHASE 5: MULTISET PITFALLS, DISJOINT INTERVALS & C++17 MERGE
// ============================================================================

// [HARD-3] `std::multiset` single-copy erase pitfall:
//   - `ms.erase(val)` removes ALL occurrences of `val` and returns count removed.
//   - To remove ONLY ONE occurrence of `val`, call `ms.erase(it)` on the
//     iterator returned by `ms.find(val)`!
bool eraseOneFromMultiset(std::multiset<int>& ms, int val) {
    auto it = ms.find(val);
    if (it == ms.end()) return false;
    ms.erase(it); // Erases ONLY this single node!
    return true;
}

// [HARD-4] Disjoint Interval Calendar (`IntervalSet`) using `std::set`:
// Stores non-overlapping half-open intervals `[start, end)` sorted by `start`.
// `addIfFree(start, end)` checks overlap in O(log N) using `lower_bound`:
//   - Let `next = intervals_.lower_bound({start, end})`.
//   - If `next != end()` and `next->first < end`, it overlaps the right neighbor.
//   - If `next != begin()` and `std::prev(next)->second > start`, it overlaps
//     the left neighbor.
class DisjointIntervalSet {
public:
    bool book(int start, int end) {
        if (start >= end) return false;
        auto next = intervals_.lower_bound({start, end});
        if (next != intervals_.end() && next->first < end) {
            return false; // Overlaps next interval
        }
        if (next != intervals_.begin() && std::prev(next)->second > start) {
            return false; // Overlaps previous interval
        }
        intervals_.emplace(start, end);
        return true;
    }

    size_t count() const { return intervals_.size(); }

private:
    std::set<std::pair<int, int>> intervals_;
};

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== Phase 6A: Traced `closestValue` ===\n";
    // Set: {10, 25, 40, 60}, target = 30
    //   1. `it = s.lower_bound(30)` -> points to 40 (upper = 40)
    //   2. `prev(it)`               -> points to 25 (lower = 25)
    //   3. Compare |30 - 25| = 5 vs |40 - 30| = 10 -> returns 25!
    std::set<int> s = {10, 25, 40, 60};
    auto res = closestValue(s, 30);
    std::cout << "  Closest to 30 in {10, 25, 40, 60} -> " << res.second << "\n";

    std::cout << "\n=== Phase 6B: Traced `firstMissingIdFrom` ===\n";
    // Active: {101, 102, 104, 105}, startId = 101
    //   it=101 == expected(101) -> expected=102
    //   it=102 == expected(102) -> expected=103
    //   it=104 != expected(103) -> returns 103!
    std::cout << "  First missing from 101 -> "
              << firstMissingIdFrom({101, 102, 104, 105}, 101) << "\n";

    std::cout << "\n=== Phase 6C: C++17 `merge()` Zero-Allocation Transfer ===\n";
    // `a.merge(b)` splices tree nodes directly from `b` into `a` without
    // allocating or copying! Any duplicate keys stay in `b`.
    std::set<int> a = {1, 3, 5};
    std::set<int> b = {2, 3, 4};
    a.merge(b); // a={1,2,3,4,5}, b={3} (duplicate 3 stayed in b!)
    std::cout << "  After a.merge(b): a.size=" << a.size()
              << ", b.size=" << b.size() << " (remaining dup=" << *b.begin() << ")\n";
}

void runSelfTests() {
    // Phase 2 tests: Deduplication & Set Algebra
    assert(countUniqueIds({101, 102, 101, 104}) == 3);
    std::set<int> a = {101, 102, 103};
    std::set<int> b = {102, 103, 105};
    assert((setIntersection(a, b) == std::vector<int>{102, 103}));
    assert((setUnion(a, b) == std::vector<int>{101, 102, 103, 105}));
    assert((setDifference(a, b) == std::vector<int>{101}));
    assert((setSymmetricDifference(a, b) == std::vector<int>{101, 105}));

    // Phase 3 tests: Range erase, closestValue, firstMissingIdFrom
    std::set<int> rng = {10, 20, 30, 40, 50};
    assert(eraseRangeInclusive(rng, 20, 40) == 3);
    assert((rng == std::set<int>{10, 50}));

    assert((closestValue({10, 25, 40, 60}, 30) == std::pair<bool, int>{true, 25}));
    assert((closestValue({10, 25, 40, 60}, 5) == std::pair<bool, int>{true, 10}));
    assert((closestValue({10, 25, 40, 60}, 99) == std::pair<bool, int>{true, 60}));
    assert(firstMissingIdFrom({101, 102, 104, 105}, 101) == 103);

    // Phase 4 tests: Custom comparator & transparent lookup
    std::set<TaskKey, TaskKeyCmp> tasks;
    tasks.insert({5, 10});
    tasks.insert({5, 11}); // Distinct id -> NOT treated as duplicate!
    tasks.insert({9, 20});
    assert(tasks.size() == 3 && tasks.begin()->priority == 9);
    demonstrateTransparentLookup();

    // Phase 5 tests: Multiset single erase & DisjointIntervalSet
    std::multiset<int> ms = {10, 20, 20, 30};
    assert(eraseOneFromMultiset(ms, 20));
    assert(ms.count(20) == 1);
    assert(!eraseOneFromMultiset(ms, 99));

    DisjointIntervalSet cal;
    assert(cal.book(10, 20));
    assert(cal.book(20, 30)); // Touching [10,20) and [20,30) is allowed!
    assert(!cal.book(15, 25)); // Overlaps both
    assert(cal.count() == 2);

    std::cout << "\n[PASS] All B02 std::set & std::multiset assertions passed!\n";
}

int main() {
    demonstrateSetBasics();
    runTracedExamples();
    runSelfTests();
    return 0;
}
