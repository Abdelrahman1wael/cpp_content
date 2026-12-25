// ============================================================================
// E04. Binary Search — Recursive, Iterative, Bounds, Rotated & On Answer
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> E Recursion & Backtracking
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <numeric>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Exact Search, Overflow-Safe Midpoint & Lower/Upper Bounds
//     Phase 1: Iterative vs Recursive Search & `lo + (hi - lo) / 2` Safety
//     Phase 2: First/Last Occurrence, lower_bound & upper_bound
//
//   LEVEL 2 — Rotated Arrays, Peak Element, 2D Matrix & Search on Answer
//     Phase 3: Search & Minimum in a Rotated Sorted Array (O(log N))
//     Phase 4: Find Peak Element & Flattened 2D Sorted Matrix Search
//     Phase 5: Binary Search on Answer (Ship Capacity & Integer Sqrt)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - All 1D / 2D / Rotated / Peak searches : O(log N) or O(log(R*C)) time
//   - Binary Search on Answer               : O(N log(MaxRange)) time
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: ITERATIVE VS RECURSIVE & OVERFLOW-SAFE MIDPOINT
// ============================================================================
// Classic Bug: `int mid = (lo + hi) / 2;`
//   If `lo = 1.5e9` and `hi = 2.0e9`, `lo + hi = 3.5e9` overflows 32-bit signed
//   `int` (max ~2.14e9), turning `mid` negative!
// Fix: `int mid = lo + (hi - lo) / 2;` (never overflows when `0 <= lo <= hi`).

// [SIMPLE-1] Iterative Binary Search: O(log N) time, O(1) space.
int binarySearchIter(const std::vector<int>& arr, int target) {
    int lo = 0;
    int hi = static_cast<int>(arr.size()) - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int val = arr[static_cast<size_t>(mid)];
        if (val == target) return mid;
        if (val < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

// [SIMPLE-2] Recursive Binary Search: O(log N) time, O(log N) stack space.
int binarySearchRecHelper(const std::vector<int>& arr, int target,
                          int lo, int hi) {
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    int val = arr[static_cast<size_t>(mid)];
    if (val == target) return mid;
    if (val < target) return binarySearchRecHelper(arr, target, mid + 1, hi);
    return binarySearchRecHelper(arr, target, lo, mid - 1);
}

int binarySearchRec(const std::vector<int>& arr, int target) {
    if (arr.empty()) return -1;
    return binarySearchRecHelper(arr, target, 0,
                                 static_cast<int>(arr.size()) - 1);
}

// ============================================================================
// LEVEL 1 — PHASE 2: LOWER_BOUND, UPPER_BOUND & FIRST/LAST OCCURRENCE
// ============================================================================
// Half-open `[0, N)` invariant for `lowerBoundIdx` (first index with `a[i] >= x`):
//   - `lo = 0, hi = n` (answer can be `n` if all elements `< x`).
//   - While `lo < hi`: if `a[mid] < x`, `lo = mid + 1`; else `hi = mid`.
//   - Return `lo`.

size_t lowerBoundIdx(const std::vector<int>& arr, int target) {
    size_t lo = 0;
    size_t hi = arr.size();
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (arr[mid] < target) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

size_t upperBoundIdx(const std::vector<int>& arr, int target) {
    size_t lo = 0;
    size_t hi = arr.size();
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (arr[mid] <= target) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

// [MEDIUM-1] First & Last index of `target` (or `{-1, -1}`), plus count.
std::pair<int, int> firstAndLastOccurrence(const std::vector<int>& arr,
                                           int target) {
    size_t lb = lowerBoundIdx(arr, target);
    if (lb == arr.size() || arr[lb] != target) return {-1, -1};
    size_t ub = upperBoundIdx(arr, target);
    return {static_cast<int>(lb), static_cast<int>(ub - 1)};
}

// ============================================================================
// LEVEL 2 — PHASE 3: ROTATED SORTED ARRAYS (O(LOG N))
// ============================================================================

// [HARD-1] Search in Rotated Sorted Array (distinct elements, LeetCode 33):
// At every `mid`, AT LEAST ONE of `[lo..mid]` or `[mid..hi]` is strictly sorted!
//   - If `arr[lo] <= arr[mid]`: left half is sorted -> check if `target` lies
//     in `[arr[lo], arr[mid])`; if so go left, else go right.
//   - Else: right half `[mid..hi]` is sorted -> check if `target` lies in
//     `(arr[mid], arr[hi]]`; if so go right, else go left.
int searchRotatedSorted(const std::vector<int>& arr, int target) {
    int lo = 0;
    int hi = static_cast<int>(arr.size()) - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int mVal = arr[static_cast<size_t>(mid)];
        if (mVal == target) return mid;

        int lVal = arr[static_cast<size_t>(lo)];
        int rVal = arr[static_cast<size_t>(hi)];
        if (lVal <= mVal) { // Left half is sorted
            if (lVal <= target && target < mVal) hi = mid - 1;
            else lo = mid + 1;
        } else {            // Right half is sorted
            if (mVal < target && target <= rVal) lo = mid + 1;
            else hi = mid - 1;
        }
    }
    return -1;
}

// [MEDIUM-2] Find Minimum in Rotated Sorted Array (LeetCode 153):
int findMinRotated(const std::vector<int>& arr) {
    assert(!arr.empty());
    size_t lo = 0;
    size_t hi = arr.size() - 1;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (arr[mid] > arr[hi]) {
            lo = mid + 1; // Pivot (minimum) is strictly to the right
        } else {
            hi = mid;     // `mid` could be the minimum
        }
    }
    return arr[lo];
}

// ============================================================================
// LEVEL 2 — PHASE 4: PEAK ELEMENT & 2D SORTED MATRIX SEARCH
// ============================================================================

// [MEDIUM-3] Find ANY local peak (`arr[i] > arr[i-1]` and `arr[i] > arr[i+1]`):
// Always step toward the UPHILL neighbor (`arr[mid] < arr[mid + 1] -> lo = mid + 1`),
// which is guaranteed to contain a peak in O(log N)!
size_t findPeakIndex(const std::vector<int>& arr) {
    assert(!arr.empty());
    size_t lo = 0;
    size_t hi = arr.size() - 1;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (arr[mid] < arr[mid + 1]) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

// [MEDIUM-4] Search a row-major sorted 2D matrix in O(log(R * C)):
bool searchSortedMatrix2D(const std::vector<std::vector<int>>& mat, int target) {
    if (mat.empty() || mat[0].empty()) return false;
    const size_t R = mat.size();
    const size_t C = mat[0].size();
    size_t lo = 0;
    size_t hi = R * C;

    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        int val = mat[mid / C][mid % C];
        if (val == target) return true;
        if (val < target) lo = mid + 1;
        else hi = mid;
    }
    return false;
}

// ============================================================================
// LEVEL 2 — PHASE 5: BINARY SEARCH ON THE ANSWER (MONOTONIC PREDICATE)
// ============================================================================

// [SIMPLE-3] Integer Square Root `floor(sqrt(x))` without `std::sqrt`:
long long intSqrtFloor(long long x) {
    assert(x >= 0);
    if (x < 2) return x;
    long long lo = 1;
    long long hi = x / 2;
    long long ans = 1;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (mid <= x / mid) { // Overflow-safe `mid * mid <= x`!
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return ans;
}

// [HARD-2] Capacity To Ship Packages Within D Days (LeetCode 1011):
// Monotonicity: if capacity `C` can ship all packages in `<= days`, then any
// capacity `> C` can also do it! Binary search `C in [maxWeight .. totalWeight]`.
int minShipCapacity(const std::vector<int>& weights, int days) {
    assert(!weights.empty() && days >= 1);
    int lo = *std::max_element(weights.begin(), weights.end());
    int hi = std::accumulate(weights.begin(), weights.end(), 0);

    auto canShip = [&](int cap) {
        int usedDays = 1;
        int curLoad = 0;
        for (int w : weights) {
            if (curLoad + w > cap) {
                ++usedDays;
                curLoad = 0;
            }
            curLoad += w;
        }
        return usedDays <= days;
    };

    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (canShip(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `binarySearchIter({10,22,35,47,59}, 35)` ===\n";
    //   lo=0, hi=4 -> mid=2 -> arr[2]=35 == 35 -> found at index 2!
    std::vector<int> ids = {10, 22, 35, 47, 59};
    std::cout << "  Index of 35 = " << binarySearchIter(ids, 35) << "\n";

    std::cout << "\n=== Phase 6B: Traced `searchRotatedSorted({4,5,6,7,0,1,2}, 0)` ===\n";
    //   lo=0, hi=6 -> mid=3 (val=7): left [4..7] sorted, 0 not in [4,7) -> lo=4
    //   lo=4, hi=6 -> mid=5 (val=1): left [0..1] sorted, 0 in [0,1) -> hi=4
    //   lo=4, hi=4 -> mid=4 (val=0) -> found at index 4!
    std::cout << "  Rotated index of 0 = "
              << searchRotatedSorted({4, 5, 6, 7, 0, 1, 2}, 0) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    std::vector<int> ids = {10, 22, 35, 47, 59};
    assert(binarySearchIter(ids, 35) == 2 && binarySearchRec(ids, 35) == 2);
    assert(binarySearchIter(ids, 40) == -1 && binarySearchRec(ids, 40) == -1);

    std::vector<int> dups = {1, 2, 2, 2, 5, 8};
    assert((firstAndLastOccurrence(dups, 2) == std::pair<int, int>{1, 3}));
    assert((firstAndLastOccurrence(dups, 4) == std::pair<int, int>{-1, -1}));

    // Phase 3 tests: Rotated array
    assert(searchRotatedSorted({4, 5, 6, 7, 0, 1, 2}, 0) == 4);
    assert(searchRotatedSorted({4, 5, 6, 7, 0, 1, 2}, 3) == -1);
    assert(findMinRotated({4, 5, 6, 7, 0, 1, 2}) == 0);

    // Phase 4 tests: Peak & 2D Matrix
    size_t pk = findPeakIndex({1, 2, 1, 3, 5, 6, 4});
    assert(pk == 1 || pk == 5);
    assert(searchSortedMatrix2D({{1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60}}, 16));
    assert(!searchSortedMatrix2D({{1, 3, 5, 7}, {10, 11, 16, 20}}, 13));

    // Phase 5 tests: intSqrtFloor & minShipCapacity
    assert(intSqrtFloor(0) == 0 && intSqrtFloor(8) == 2 && intSqrtFloor(16) == 4);
    assert(minShipCapacity({1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 5) == 15);

    std::cout << "\n[PASS] All E04 binary-search assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
