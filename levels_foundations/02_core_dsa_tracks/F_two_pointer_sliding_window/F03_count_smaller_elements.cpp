// ============================================================================
// F03. Monotonic Pointer Sweep — Cross-Array Counts, Subarrays & Smaller After
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> F Two Pointer & Sliding Window
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <unordered_map>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Monotonic Two-Array Sweeps in O(N + M)
//     Phase 1: Strictly Smaller (< x) & At Most (<= x) Counts vs Binary Search
//     Phase 2: Equal Cross-Array Pairs (Block-Length Product `cntA * cntB`)
//
//   LEVEL 2 — Same-Direction Windows & Count Smaller After Self (O(N log N))
//     Phase 3: Count Pairs with Difference <= K in Sorted Array (O(N))
//     Phase 4: Subarrays with Product < K & At Most K Distinct (O(N))
//     Phase 5: Count of Smaller Numbers After Self (Indexed Merge Sort)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Two-array monotonic sweep / same-direction window : O(N + M) or O(N)
//   - Count Smaller After Self (Indexed Merge Sort)     : O(N log N)
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: TWO-ARRAY MONOTONIC SWEEP (SIMPLE -> MEDIUM)
// ============================================================================
// Why is a monotonic sweep O(N + M) instead of O(N * M)?
//   Because `A` and `B` are BOTH sorted, `j` NEVER resets to 0! As `x` grows,
//   `j` only moves forward from `0` to `M` across the entire loop.

// [SIMPLE-1] For each `x` in sorted `A`, count elements in sorted `B` `< x`.
std::vector<size_t> countStrictlySmallerInB(const std::vector<int>& a,
                                            const std::vector<int>& b) {
    std::vector<size_t> counts;
    counts.reserve(a.size());
    size_t j = 0;
    for (int x : a) {
        while (j < b.size() && b[j] < x) ++j;
        counts.push_back(j);
    }
    return counts;
}

// [SIMPLE-2] For each `x` in sorted `A`, count elements in sorted `B` `<= x`.
std::vector<size_t> countAtMostInB(const std::vector<int>& a,
                                   const std::vector<int>& b) {
    std::vector<size_t> counts;
    counts.reserve(a.size());
    size_t j = 0;
    for (int x : a) {
        while (j < b.size() && b[j] <= x) ++j;
        counts.push_back(j);
    }
    return counts;
}

// [MEDIUM-1] Count all pairs `(i, j)` with `a[i] == b[j]` in sorted `A` and `B`
// in O(N + M) time and O(1) space by multiplying equal-value block lengths!
long long countEqualCrossPairs(const std::vector<int>& a,
                               const std::vector<int>& b) {
    size_t i = 0;
    size_t j = 0;
    long long pairs = 0;

    while (i < a.size() && j < b.size()) {
        if (a[i] < b[j]) {
            ++i;
        } else if (b[j] < a[i]) {
            ++j;
        } else {
            int val = a[i];
            long long cntA = 0;
            while (i < a.size() && a[i] == val) { ++cntA; ++i; }
            long long cntB = 0;
            while (j < b.size() && b[j] == val) { ++cntB; ++j; }
            pairs += cntA * cntB;
        }
    }
    return pairs;
}

// ============================================================================
// LEVEL 2 — PHASE 3: SAME-DIRECTION PAIR DIFFERENCE <= K (O(N))
// ============================================================================

// [MEDIUM-2] Count pairs `(l, r)` (`l < r`) in a sorted array with `a[r] - a[l] <= k`:
long long countPairsDiffAtMost(const std::vector<int>& sorted, int k) {
    if (k < 0 || sorted.size() < 2) return 0;
    long long count = 0;
    size_t r = 0;
    for (size_t l = 0; l < sorted.size(); ++l) {
        while (r < sorted.size() &&
               static_cast<long long>(sorted[r]) - sorted[l] <= k) {
            ++r;
        }
        // Valid partners for `l` are `[l + 1 .. r - 1]` -> `(r - 1 - l)`
        if (r > l + 1) {
            count += static_cast<long long>(r - 1 - l);
        }
    }
    return count;
}

// ============================================================================
// LEVEL 2 — PHASE 4: SUBARRAYS WITH PRODUCT < K & AT MOST K DISTINCT
// ============================================================================

// [MEDIUM-3] Count contiguous subarrays of positive ints with `product < k`
// (LeetCode 713) in O(N) time and O(1) space:
// When `[l .. r]` has `prod < k`, EVERY suffix `[l..r], [l+1..r], ..., [r..r]`
// also has `prod < k` -> adds `(r - l + 1)` subarrays!
long long countSubarraysProductLessThanK(const std::vector<int>& nums, int k) {
    if (k <= 1) return 0;
    long long prod = 1;
    long long total = 0;
    size_t l = 0;

    for (size_t r = 0; r < nums.size(); ++r) {
        prod *= nums[r];
        while (prod >= k && l <= r) {
            prod /= nums[l++];
        }
        total += static_cast<long long>(r - l + 1);
    }
    return total;
}

// [HARD-1] Count subarrays with AT MOST `k` distinct integers in O(N) time.
// (Note: `exactlyKDistinct(a, k) = atMostKDistinct(a, k) - atMostKDistinct(a, k - 1)`!)
long long countSubarraysAtMostKDistinct(const std::vector<int>& nums, int k) {
    if (k <= 0) return 0;
    std::unordered_map<int, int> freq;
    size_t l = 0;
    long long total = 0;

    for (size_t r = 0; r < nums.size(); ++r) {
        ++freq[nums[r]];
        while (static_cast<int>(freq.size()) > k) {
            int leftVal = nums[l++];
            if (--freq[leftVal] == 0) {
                freq.erase(leftVal);
            }
        }
        total += static_cast<long long>(r - l + 1);
    }
    return total;
}

long long countSubarraysExactlyKDistinct(const std::vector<int>& nums, int k) {
    return countSubarraysAtMostKDistinct(nums, k) -
           countSubarraysAtMostKDistinct(nums, k - 1);
}

// ============================================================================
// LEVEL 2 — PHASE 5: COUNT SMALLER NUMBERS AFTER SELF (INDEXED MERGE SORT)
// ============================================================================
// Classic Hard Problem (LeetCode 315):
//   Given an UNSORTED array `nums`, return `counts[i]` = how many `j > i` have
//   `nums[j] < nums[i]`.
//   During Merge Sort of `(value, originalIdx)` in ASCENDING order:
//     Keep `rightSmallerCount`: whenever we pick an element from the RIGHT half
//     (`right[j] < left[i]`), increment `++rightSmallerCount`.
//     Whenever we pick `left[i]` from the LEFT half, ALL `rightSmallerCount`
//     elements already placed from the right half are strictly smaller than
//     `left[i]` AND originally appeared to its right -> `counts[left[i].idx] += rightSmallerCount`!
// Complexity: O(N log N) time, O(N) space.

void mergeSmallerHelper(std::vector<std::pair<int, size_t>>& arr,
                        std::vector<std::pair<int, size_t>>& tmp,
                        size_t l, size_t r, std::vector<int>& counts) {
    if (l >= r) return;
    size_t mid = l + (r - l) / 2;
    mergeSmallerHelper(arr, tmp, l, mid, counts);
    mergeSmallerHelper(arr, tmp, mid + 1, r, counts);

    size_t i = l;
    size_t j = mid + 1;
    size_t k = l;
    int rightSmaller = 0;

    while (i <= mid && j <= r) {
        if (arr[j].first < arr[i].first) {
            ++rightSmaller;
            tmp[k++] = arr[j++];
        } else {
            counts[arr[i].second] += rightSmaller;
            tmp[k++] = arr[i++];
        }
    }
    while (i <= mid) {
        counts[arr[i].second] += rightSmaller;
        tmp[k++] = arr[i++];
    }
    while (j <= r) tmp[k++] = arr[j++];
    for (size_t idx = l; idx <= r; ++idx) arr[idx] = tmp[idx];
}

std::vector<int> countSmallerAfterSelf(const std::vector<int>& nums) {
    const size_t n = nums.size();
    std::vector<int> counts(n, 0);
    if (n < 2) return counts;

    std::vector<std::pair<int, size_t>> arr(n);
    for (size_t i = 0; i < n; ++i) arr[i] = {nums[i], i};
    std::vector<std::pair<int, size_t>> tmp(n);
    mergeSmallerHelper(arr, tmp, 0, n - 1, counts);
    return counts;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `countStrictlySmallerInB` ===\n";
    // A = {4, 7, 10}, B = {2, 4, 6, 8}
    //   x=4:  j advances past 2 -> j=1
    //   x=7:  j advances past 4, 6 -> j=3
    //   x=10: j advances past 8 -> j=4
    // Result: {1, 3, 4}
    auto res = countStrictlySmallerInB({4, 7, 10}, {2, 4, 6, 8});
    std::cout << "  Smaller counts: ";
    for (size_t c : res) std::cout << c << " ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced `countSmallerAfterSelf({5, 2, 6, 1})` ===\n";
    //   5 has {2, 1} smaller to its right -> 2
    //   2 has {1} smaller to its right    -> 1
    //   6 has {1} smaller to its right    -> 1
    //   1 has {} smaller to its right     -> 0
    auto cs = countSmallerAfterSelf({5, 2, 6, 1});
    std::cout << "  Smaller after self: ";
    for (int c : cs) std::cout << c << " ";
    std::cout << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    assert((countStrictlySmallerInB({4, 7, 10}, {2, 4, 6, 8}) ==
            std::vector<size_t>{1, 3, 4}));
    assert((countAtMostInB({4, 7, 10}, {2, 4, 6, 8}) ==
            std::vector<size_t>{2, 3, 4}));
    assert(countEqualCrossPairs({1, 2, 2, 5}, {2, 2, 2, 3, 5}) == 7); // 2*3 + 1*1

    // Phase 3 tests: Diff <= K
    assert(countPairsDiffAtMost({1, 3, 6, 10}, 3) == 2); // (1,3), (3,6)

    // Phase 4 tests: Product < K & Exactly K Distinct
    assert(countSubarraysProductLessThanK({10, 5, 2, 6}, 100) == 8);
    assert(countSubarraysExactlyKDistinct({1, 2, 1, 2, 3}, 2) == 7);

    // Phase 5 tests: Smaller After Self
    assert((countSmallerAfterSelf({5, 2, 6, 1}) == std::vector<int>{2, 1, 1, 0}));
    assert((countSmallerAfterSelf({-1, -1}) == std::vector<int>{0, 0}));

    std::cout << "\n[PASS] All F03 monotonic-sweep assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
