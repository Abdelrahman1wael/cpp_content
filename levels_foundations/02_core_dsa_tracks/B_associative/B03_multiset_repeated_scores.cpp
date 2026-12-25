// ============================================================================
// B03. std::multiset — Sorted Bag, Single-Copy Erase & Sliding Window Median
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> B Associative
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <iterator>, <set>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Multiset Mechanics, Single vs All Erasure & equal_range
//     Phase 1: Duplicate Keys, insert() Return Type & count() Complexity
//     Phase 2: erase(val) vs erase(find(val)) & equal_range(val) Slicing
//
//   LEVEL 2 — Classic Multiset Algorithms (Deletable-Heap Alternative)
//     Phase 3: Dual-Multiset Running Median (O(log N) Insert, Delete & Query)
//     Phase 4: Sliding Window Median over Stream in O(N log K)
//     Phase 5: Greedy Best-Fit Matching & Active-Height Event Tracker
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - insert / find / erase(it) / lower_bound : O(log N)
//   - count(x)                                : O(log N + K) where K = freq(x)
//   - Sliding Window Median                   : O(N log K)
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <set>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: DUPLICATE KEYS, INSERT() & COUNT() COMPLEXITY
// ============================================================================
// `std::multiset<T>` is a Red-Black Tree that ALLOWS duplicate keys:
//   - `ms.insert(x)` ALWAYS succeeds and returns `iterator` (NOT `pair<it, bool>`).
//   - `ms.count(x)` takes O(log N + K), where K is the number of copies of `x`,
//     because it finds the first `x` and walks until `*it != x`.
//   - If you only need to check EXISTENCE ("is at least one x present?"),
//     prefer `ms.find(x) != ms.end()` (strictly O(log N)) over `ms.count(x) > 0`
//     when `x` could appear thousands of times!

void demonstrateMultisetBasics() {
    std::cout << "=== Phase 1: std::multiset Basics ===\n";
    std::multiset<int> scores = {7, 9, 7, 8, 7};

    auto itInserted = scores.insert(8);
    std::cout << "  Inserted " << *itInserted
              << ", count(7)=" << scores.count(7)
              << ", count(8)=" << scores.count(8) << "\n";
}

// ============================================================================
// LEVEL 1 — PHASE 2: ERASE(VAL) VS ERASE(IT) & EQUAL_RANGE
// ============================================================================
// CRITICAL PITFALL:
//   - `ms.erase(7)` removes EVERY `7` from the multiset!
//   - `auto it = ms.find(7); if (it != ms.end()) ms.erase(it);`
//     removes ONLY ONE copy of `7` in O(log N) amortized time!
//
// `ms.equal_range(x)`:
//   Returns `std::pair<iterator, iterator>{lower_bound(x), upper_bound(x)}`,
//   spanning all occurrences of `x` in a single O(log N) tree search.

// [SIMPLE-1] Erase at most ONE occurrence of `val`; returns true if erased.
bool eraseOne(std::multiset<int>& ms, int val) {
    auto it = ms.find(val);
    if (it == ms.end()) return false;
    ms.erase(it);
    return true;
}

// [SIMPLE-2] Erase up to `limit` occurrences of `val`; returns how many erased.
size_t eraseUpToK(std::multiset<int>& ms, int val, size_t limit) {
    auto [first, last] = ms.equal_range(val);
    size_t erased = 0;
    while (first != last && erased < limit) {
        first = ms.erase(first); // C++11+: erase(it) returns next valid iterator
        ++erased;
    }
    return erased;
}

// [MEDIUM-1] Frequency table extracted from a multiset in O(N) total.
std::vector<std::pair<int, size_t>> frequencyDistribution(const std::multiset<int>& ms) {
    std::vector<std::pair<int, size_t>> dist;
    for (auto it = ms.begin(); it != ms.end();) {
        auto upper = ms.upper_bound(*it);
        size_t freq = static_cast<size_t>(std::distance(it, upper));
        dist.emplace_back(*it, freq);
        it = upper;
    }
    return dist;
}

// ============================================================================
// LEVEL 2 — PHASE 3: DUAL-MULTISET RUNNING MEDIAN (WITH DELETION!)
// ============================================================================
// Why use TWO multisets instead of two `std::priority_queue`s?
//   `std::priority_queue` CANNOT delete an arbitrary element that slides out of a
//   window! `std::multiset` supports O(log N) min (`*begin()`), O(log N) max
//   (`*rbegin()`), AND O(log N) arbitrary-value deletion!
//
// Invariants of `RunningMedianTracker`:
//   - `low_`  holds the smaller half of elements (max is `*low_.rbegin()`).
//   - `high_` holds the larger half of elements  (min is `*high_.begin()`).
//   - Size invariant: `low_.size() == high_.size()` OR `low_.size() == high_.size() + 1`.
//   - Order invariant: every element in `low_` <= every element in `high_`.

class RunningMedianTracker {
public:
    void insert(int x) {
        if (low_.empty() || x <= *low_.rbegin()) {
            low_.insert(x);
        } else {
            high_.insert(x);
        }
        rebalance();
    }

    bool remove(int x) {
        auto itLow = low_.find(x);
        if (itLow != low_.end()) {
            low_.erase(itLow);
            rebalance();
            return true;
        }
        auto itHigh = high_.find(x);
        if (itHigh != high_.end()) {
            high_.erase(itHigh);
            rebalance();
            return true;
        }
        return false;
    }

    double median() const {
        assert(!empty());
        if (low_.size() > high_.size()) {
            return static_cast<double>(*low_.rbegin());
        }
        // Use double addition to prevent int overflow on large values
        return (static_cast<double>(*low_.rbegin()) +
                static_cast<double>(*high_.begin())) / 2.0;
    }

    bool empty() const { return low_.empty() && high_.empty(); }
    size_t size() const { return low_.size() + high_.size(); }

private:
    std::multiset<int> low_;
    std::multiset<int> high_;

    void rebalance() {
        while (low_.size() > high_.size() + 1) {
            auto maxLow = std::prev(low_.end());
            high_.insert(*maxLow);
            low_.erase(maxLow);
        }
        while (high_.size() > low_.size()) {
            auto minHigh = high_.begin();
            low_.insert(*minHigh);
            high_.erase(minHigh);
        }
    }
};

// ============================================================================
// LEVEL 2 — PHASE 4: SLIDING WINDOW MEDIAN IN O(N LOG K)
// ============================================================================

// [HARD-1] Given `nums` and window size `k`, return the median of every
// contiguous window of length `k` in O(N log K) time and O(K) space.
std::vector<double> slidingWindowMedians(const std::vector<int>& nums, size_t k) {
    std::vector<double> medians;
    if (k == 0 || nums.size() < k) return medians;
    medians.reserve(nums.size() - k + 1);

    RunningMedianTracker tracker;
    for (size_t i = 0; i < nums.size(); ++i) {
        tracker.insert(nums[i]);
        if (i >= k) {
            tracker.remove(nums[i - k]);
        }
        if (i + 1 >= k) {
            medians.push_back(tracker.median());
        }
    }
    return medians;
}

// ============================================================================
// LEVEL 2 — PHASE 5: GREEDY BEST-FIT MATCHING & ACTIVE-HEIGHT TRACKER
// ============================================================================

// [HARD-2] Greedy Best-Fit Matching:
// Given available `tickets` (may contain duplicates) and `requests`, for each
// request `r` find and consume the LARGEST ticket `<= r` (or -1 if none).
// Technique:
//   - `auto it = pool.upper_bound(r);` gives the first ticket strictly `> r`.
//   - If `it == pool.begin()`, no ticket is `<= r`.
//   - Otherwise `--it` is the largest ticket `<= r`; record `*it` and erase `it`!
// Complexity: O((N + M) log N).
std::vector<int> matchBestFitUnderBudget(const std::vector<int>& tickets,
                                         const std::vector<int>& requests) {
    std::multiset<int> pool(tickets.begin(), tickets.end());
    std::vector<int> assigned;
    assigned.reserve(requests.size());

    for (int r : requests) {
        auto it = pool.upper_bound(r);
        if (it == pool.begin()) {
            assigned.push_back(-1);
        } else {
            --it;
            assigned.push_back(*it);
            pool.erase(it);
        }
    }
    return assigned;
}

// [HARD-3] Skyline / Active-Height Sweep using `std::multiset<int>`:
// Given intervals `[left, right, height]`, compute the maximum active height
// at each x-coordinate where the max height changes.
// Events: `(left, -height)` for start (negative sorts starts BEFORE ends at
// same x, and taller starts first), `(right, +height)` for end.
struct Building {
    int left;
    int right;
    int height;
};

std::vector<std::pair<int, int>> computeSkyline(const std::vector<Building>& blds) {
    std::vector<std::pair<int, int>> events;
    events.reserve(blds.size() * 2);
    for (const auto& b : blds) {
        events.emplace_back(b.left, -b.height);
        events.emplace_back(b.right, b.height);
    }
    std::sort(events.begin(), events.end());

    std::multiset<int> activeHeights = {0}; // Ground level 0 always present
    std::vector<std::pair<int, int>> skyline;
    int prevMax = 0;

    for (const auto& [x, h] : events) {
        if (h < 0) {
            activeHeights.insert(-h);
        } else {
            eraseOne(activeHeights, h);
        }
        int currMax = *activeHeights.rbegin();
        if (currMax != prevMax) {
            skyline.emplace_back(x, currMax);
            prevMax = currMax;
        }
    }
    return skyline;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== Phase 6A: Traced Sliding Window Median (k=3) ===\n";
    // Input: {1, 3, -1, -3, 5, 3}
    //   i=0 ( 1): low={1},       high={}     -> (not k yet)
    //   i=1 ( 3): low={1},       high={3}    -> (not k yet)
    //   i=2 (-1): low={-1, 1},   high={3}    -> med = 1.0
    //   i=3 (-3): insert -3, remove 1 -> low={-3, -1}, high={3} -> med = -1.0
    //   i=4 ( 5): insert 5,  remove 3 -> low={-3, -1}, high={5} -> med = -1.0
    //   i=5 ( 3): insert 3,  remove -1-> low={-3, 3},  high={5} -> med = 3.0
    auto meds = slidingWindowMedians({1, 3, -1, -3, 5, 3}, 3);
    std::cout << "  Window medians: ";
    for (double m : meds) std::cout << m << " ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced Best-Fit Matching ===\n";
    // Tickets: {5, 3, 7, 8, 5}, Requests: {4, 8, 3, 1}
    //   req=4 -> upper_bound(4)=5 -> prev=3 -> consume 3
    //   req=8 -> upper_bound(8)=end -> prev=8 -> consume 8
    //   req=3 -> upper_bound(3)=5 -> prev=begin() -> -1 (3 was already consumed!)
    //   req=1 -> -1
    auto matched = matchBestFitUnderBudget({5, 3, 7, 8, 5}, {4, 8, 3, 1});
    std::cout << "  Matched tickets: ";
    for (int t : matched) std::cout << t << " ";
    std::cout << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    std::multiset<int> scores = {7, 9, 7, 8, 7};
    assert(scores.count(7) == 3);
    assert(eraseOne(scores, 7) && scores.count(7) == 2);
    assert(!eraseOne(scores, 99));
    assert(eraseUpToK(scores, 7, 1) == 1 && scores.count(7) == 1);

    auto dist = frequencyDistribution(std::multiset<int>{5, 5, 8, 9, 9, 9});
    assert((dist == std::vector<std::pair<int, size_t>>{{5, 2}, {8, 1}, {9, 3}}));

    // Phase 3 & 4 tests: RunningMedianTracker & slidingWindowMedians
    RunningMedianTracker rm;
    rm.insert(10);
    assert(rm.median() == 10.0);
    rm.insert(20);
    assert(rm.median() == 15.0);
    rm.insert(30);
    assert(rm.median() == 20.0);
    assert(rm.remove(20) && rm.median() == 20.0); // {10, 30} -> 20.0

    auto meds = slidingWindowMedians({1, 3, -1, -3, 5, 3}, 3);
    assert((meds == std::vector<double>{1.0, -1.0, -1.0, 3.0}));

    // Phase 5 tests: Best-Fit Matching & Skyline
    assert((matchBestFitUnderBudget({5, 3, 7, 8, 5}, {4, 8, 3, 1}) ==
            std::vector<int>{3, 8, -1, -1}));

    auto sky = computeSkyline({{2, 9, 10}, {3, 7, 15}, {5, 12, 12}});
    assert((sky == std::vector<std::pair<int, int>>{
        {2, 10}, {3, 15}, {7, 12}, {12, 0}
    }));

    std::cout << "\n[PASS] All B03 std::multiset assertions passed!\n";
}

int main() {
    demonstrateMultisetBasics();
    runTracedExamples();
    runSelfTests();
    return 0;
}
