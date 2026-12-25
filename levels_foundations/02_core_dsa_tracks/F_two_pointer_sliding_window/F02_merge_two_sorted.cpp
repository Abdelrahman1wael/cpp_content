// ============================================================================
// F02. Parallel Two Pointers — Merge, Intervals, Inversions & Median of Two
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> F Two Pointer & Sliding Window
// Standard: C++17 (<algorithm>, <cassert>, <cmath>, <cstddef>, <iostream>, <limits>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Parallel Two-Pointer Merge & Sorted Array Algebra
//     Phase 1: Sorted Merge, Deduplicated Union & STL std::merge
//     Phase 2: Sorted Intersection & Symmetric Difference in O(N + M)
//
//   LEVEL 2 — Interval Intersections, Inversions & O(log min(N,M)) Median
//     Phase 3: Interval List Intersections (Advance Earlier-Ending Pointer)
//     Phase 4: Closest Cross-Array Pair & Inversion Count via Merge Sort
//     Phase 5: Median of Two Sorted Arrays in O(log min(N, M)) (LeetCode 4)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Merge / Union / Intersection / Intervals : O(N + M) time
//   - Inversion Count (Merge Sort)             : O(N log N) time
//   - Median of Two Sorted Arrays              : O(log min(N, M)) time
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: PARALLEL MERGE, DEDUP UNION & INTERSECTION
// ============================================================================

// [SIMPLE-1] Standard stable two-pointer merge of two sorted vectors.
std::vector<int> mergeTwoSorted(const std::vector<int>& a,
                                const std::vector<int>& b) {
    std::vector<int> merged;
    merged.reserve(a.size() + b.size());
    size_t i = 0;
    size_t j = 0;

    while (i < a.size() && j < b.size()) {
        if (a[i] <= b[j]) merged.push_back(a[i++]);
        else merged.push_back(b[j++]);
    }
    while (i < a.size()) merged.push_back(a[i++]);
    while (j < b.size()) merged.push_back(b[j++]);
    return merged;
}

// [MEDIUM-1] Merge two sorted vectors into a deduplicated sorted union.
std::vector<int> mergeUniqueUnion(const std::vector<int>& a,
                                  const std::vector<int>& b) {
    std::vector<int> out;
    auto pushUnique = [&out](int val) {
        if (out.empty() || out.back() != val) out.push_back(val);
    };

    size_t i = 0;
    size_t j = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i] <= b[j]) pushUnique(a[i++]);
        else pushUnique(b[j++]);
    }
    while (i < a.size()) pushUnique(a[i++]);
    while (j < b.size()) pushUnique(b[j++]);
    return out;
}

// [MEDIUM-2] Sorted Intersection (unique shared elements) in O(N + M).
std::vector<int> sortedIntersection(const std::vector<int>& a,
                                    const std::vector<int>& b) {
    std::vector<int> out;
    size_t i = 0;
    size_t j = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i] < b[j]) {
            ++i;
        } else if (b[j] < a[i]) {
            ++j;
        } else {
            if (out.empty() || out.back() != a[i]) out.push_back(a[i]);
            ++i;
            ++j;
        }
    }
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 3: INTERVAL LIST INTERSECTIONS (O(N + M))
// ============================================================================
// Given two sorted lists of closed disjoint intervals `A` and `B`:
//   - Overlap between `A[i]` and `B[j]` exists iff `lo = max(A[i].first, B[j].first)
//     <= hi = min(A[i].second, B[j].second)`.
//   - Advance whichever interval ends EARLIER (`if (A[i].second < B[j].second) ++i; else ++j;`),
//     because it can never intersect any later interval in the other list!

std::vector<std::pair<int, int>> intervalListIntersections(
    const std::vector<std::pair<int, int>>& a,
    const std::vector<std::pair<int, int>>& b) {
    std::vector<std::pair<int, int>> out;
    size_t i = 0;
    size_t j = 0;
    while (i < a.size() && j < b.size()) {
        int lo = std::max(a[i].first, b[j].first);
        int hi = std::min(a[i].second, b[j].second);
        if (lo <= hi) {
            out.emplace_back(lo, hi);
        }
        if (a[i].second < b[j].second) ++i;
        else ++j;
    }
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 4: CLOSEST CROSS-PAIR & INVERSION COUNT (MERGE SORT)
// ============================================================================

// [MEDIUM-3] Closest pair `(a[i], b[j])` minimizing `|a[i] - b[j]|` in O(N + M).
std::pair<int, int> closestCrossPair(const std::vector<int>& a,
                                     const std::vector<int>& b) {
    assert(!a.empty() && !b.empty());
    size_t i = 0;
    size_t j = 0;
    long long bestDiff = std::numeric_limits<long long>::max();
    std::pair<int, int> best = {a[0], b[0]};

    while (i < a.size() && j < b.size()) {
        long long diff = std::abs(static_cast<long long>(a[i]) - b[j]);
        if (diff < bestDiff) {
            bestDiff = diff;
            best = {a[i], b[j]};
        }
        if (a[i] < b[j]) ++i;
        else ++j;
    }
    return best;
}

// [HARD-1] Count Inversions (`i < j` with `arr[i] > arr[j]`) via Merge Sort:
// During the merge of sorted halves `[l..mid]` and `[mid+1..r]`:
//   Whenever `arr[j] < arr[i]`, `arr[j]` is strictly smaller than `arr[i]` AND
//   every remaining element `[i .. mid]` in the left half -> adds `(mid - i + 1)`
//   inversions in O(1)!
long long mergeCountHelper(std::vector<int>& a, std::vector<int>& tmp,
                           size_t l, size_t r) {
    if (l >= r) return 0;
    size_t mid = l + (r - l) / 2;
    long long inv = mergeCountHelper(a, tmp, l, mid) +
                    mergeCountHelper(a, tmp, mid + 1, r);

    size_t i = l;
    size_t j = mid + 1;
    size_t k = l;
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];
        } else {
            inv += static_cast<long long>(mid - i + 1);
            tmp[k++] = a[j++];
        }
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];
    for (size_t idx = l; idx <= r; ++idx) a[idx] = tmp[idx];
    return inv;
}

long long countInversions(std::vector<int> a) {
    if (a.size() < 2) return 0;
    std::vector<int> tmp(a.size());
    return mergeCountHelper(a, tmp, 0, a.size() - 1);
}

// ============================================================================
// LEVEL 2 — PHASE 5: MEDIAN OF TWO SORTED ARRAYS IN O(LOG MIN(N, M))
// ============================================================================
// Partition `A` at `i` (`0..N`) and `B` at `j = (N + M + 1) / 2 - i` so the
// combined left half has `(N + M + 1) / 2` elements and:
//   `max(A_left, B_left) <= min(A_right, B_right)`!

double medianOfTwoSortedArrays(const std::vector<int>& a,
                               const std::vector<int>& b) {
    if (a.size() > b.size()) return medianOfTwoSortedArrays(b, a);
    const size_t n = a.size();
    const size_t m = b.size();
    assert(n + m > 0);

    size_t lo = 0;
    size_t hi = n;
    const size_t half = (n + m + 1) / 2;
    const int NEG_INF = std::numeric_limits<int>::min();
    const int POS_INF = std::numeric_limits<int>::max();

    while (lo <= hi) {
        size_t i = lo + (hi - lo) / 2;
        size_t j = half - i;

        int aLeft = (i == 0) ? NEG_INF : a[i - 1];
        int aRight = (i == n) ? POS_INF : a[i];
        int bLeft = (j == 0) ? NEG_INF : b[j - 1];
        int bRight = (j == m) ? POS_INF : b[j];

        if (aLeft <= bRight && bLeft <= aRight) {
            int maxLeft = std::max(aLeft, bLeft);
            if ((n + m) % 2 == 1) return static_cast<double>(maxLeft);
            int minRight = std::min(aRight, bRight);
            return (static_cast<double>(maxLeft) +
                    static_cast<double>(minRight)) / 2.0;
        }
        if (aLeft > bRight) {
            hi = i - 1;
        } else {
            lo = i + 1;
        }
    }
    return 0.0;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `mergeTwoSorted` ===\n";
    auto merged = mergeTwoSorted({2, 5, 8}, {3, 6, 9, 10});
    std::cout << "  Merged: ";
    for (int x : merged) std::cout << x << " ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced `countInversions({2, 4, 1, 3, 5})` ===\n";
    // Inversions: (2,1), (4,1), (4,3) -> 3 inversions!
    std::cout << "  Inversions = " << countInversions({2, 4, 1, 3, 5}) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    assert((mergeTwoSorted({2, 5, 8}, {3, 6, 9, 10}) ==
            std::vector<int>{2, 3, 5, 6, 8, 9, 10}));
    assert((mergeUniqueUnion({1, 2, 2, 5}, {2, 3, 5, 7}) ==
            std::vector<int>{1, 2, 3, 5, 7}));
    assert((sortedIntersection({1, 2, 2, 5}, {2, 2, 3, 5}) ==
            std::vector<int>{2, 5}));

    // Phase 3 tests: Interval intersections
    auto iv = intervalListIntersections(
        {{0, 2}, {5, 10}, {13, 23}, {24, 25}},
        {{1, 5}, {8, 12}, {15, 24}, {25, 26}});
    assert((iv == std::vector<std::pair<int, int>>{
        {1, 2}, {5, 5}, {8, 10}, {15, 23}, {24, 24}, {25, 25}}));

    // Phase 4 tests: Closest cross-pair & Inversions
    assert((closestCrossPair({1, 2, 3, 11, 15}, {8, 19, 23, 127}) ==
            std::pair<int, int>{11, 8}));
    assert(countInversions({2, 4, 1, 3, 5}) == 3);
    assert(countInversions({5, 4, 3, 2, 1}) == 10);

    // Phase 5 tests: Median of Two Sorted Arrays
    assert(medianOfTwoSortedArrays({1, 3}, {2}) == 2.0);
    assert(medianOfTwoSortedArrays({1, 2}, {3, 4}) == 2.5);
    assert(medianOfTwoSortedArrays({}, {5, 10}) == 7.5);

    std::cout << "\n[PASS] All F02 parallel two-pointer assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
