// ============================================================================
// D06. Equilibrium & Split Patterns — Balance, Fair Parity & 3-Way Partition
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> D Prefix & Suffix
// Standard: C++17 (<algorithm>, <cassert>, <cmath>, <cstddef>, <iostream>, <limits>, <numeric>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Exclusive/Inclusive Equilibrium & Minimum-Imbalance Split
//     Phase 1: All Exclusive Pivots (`left == right`) & Inclusive Split (`2*L == T`)
//     Phase 2: Minimum-Imbalance Split (`min |sum(0..i) - sum(i+1..n-1)|`)
//
//   LEVEL 2 — 3-Way Equal Partition, Fair Parity Removal & Disjoint Split
//     Phase 3: Can Partition Into 3 Equal-Sum Contiguous Parts (O(N), O(1) Space)
//     Phase 4: Ways to Make a Fair Array (Parity Flip on Removal, O(N), O(1))
//     Phase 5: Partition Disjoint (`maxLeft <= minRight`) & 2D Equal Grid Split
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - All 1D equilibrium / fair / 3-way / disjoint algorithms : O(N) time, O(1) or O(N) space
//   - 2D Equal Grid Split                                   : O(R * C) time, O(1) extra space
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <limits>
#include <numeric>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: EXCLUSIVE / INCLUSIVE EQUILIBRIUM (SIMPLE -> MED)
// ============================================================================

// [SIMPLE-1] Return ALL indices `i` where `sum(0..i-1) == sum(i+1..n-1)`.
// Uses `long long` to prevent overflow; handles negative numbers & zeros cleanly.
std::vector<size_t> findAllExclusivePivots(const std::vector<int>& a) {
    long long total = std::accumulate(a.begin(), a.end(), 0LL);
    long long leftSum = 0;
    std::vector<size_t> pivots;

    for (size_t i = 0; i < a.size(); ++i) {
        long long rightSum = total - leftSum - a[i];
        if (leftSum == rightSum) {
            pivots.push_back(i);
        }
        leftSum += a[i];
    }
    return pivots;
}

// [SIMPLE-2] Check if array can be split into two non-empty parts `[0..i]` and
// `[i+1..n-1]` with equal sums (`2 * leftSum == total`). Returns first `i` or -1.
int findInclusiveEqualSplit(const std::vector<int>& a) {
    if (a.size() < 2) return -1;
    long long total = std::accumulate(a.begin(), a.end(), 0LL);
    if (total % 2 != 0) return -1;

    long long leftSum = 0;
    for (size_t i = 0; i + 1 < a.size(); ++i) {
        leftSum += a[i];
        if (leftSum * 2 == total) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// [MEDIUM-1] Find split index `i` in `[0..n-2]` minimizing `|sum(0..i) - sum(i+1..n-1)|`.
size_t minImbalanceSplit(const std::vector<int>& a) {
    assert(a.size() >= 2);
    long long total = std::accumulate(a.begin(), a.end(), 0LL);
    long long leftSum = 0;
    long long bestDiff = std::numeric_limits<long long>::max();
    size_t bestIdx = 0;

    for (size_t i = 0; i + 1 < a.size(); ++i) {
        leftSum += a[i];
        long long rightSum = total - leftSum;
        long long diff = std::abs(leftSum - rightSum);
        if (diff < bestDiff) {
            bestDiff = diff;
            bestIdx = i;
        }
    }
    return bestIdx;
}

// ============================================================================
// LEVEL 2 — PHASE 3: 3-WAY EQUAL-SUM CONTIGUOUS PARTITION
// ============================================================================
// Classic Pattern (LeetCode 1013):
//   Can `a` be split into 3 non-empty contiguous parts with equal sums?
//   1. If `total % 3 != 0`, impossible -> return false.
//   2. Let `target = total / 3`. Walk left-to-right accumulating `cur`:
//      Whenever `cur == target`, increment `parts` and reset `cur = 0`.
//   3. Note: Even if `target == 0` (array with zeros), we just need `parts >= 3`!

bool canPartitionThreeEqualParts(const std::vector<int>& a) {
    if (a.size() < 3) return false;
    long long total = std::accumulate(a.begin(), a.end(), 0LL);
    if (total % 3 != 0) return false;

    const long long target = total / 3;
    long long cur = 0;
    int parts = 0;
    for (int x : a) {
        cur += x;
        if (cur == target) {
            ++parts;
            cur = 0;
        }
    }
    return parts >= 3;
}

// ============================================================================
// LEVEL 2 — PHASE 4: WAYS TO MAKE A FAIR ARRAY (PARITY FLIP ON REMOVAL)
// ============================================================================
// Classic Hard Pattern (LeetCode 1664):
//   An array is "fair" if `sum(even indices) == sum(odd indices)`.
//   Count how many indices `i` can be removed so the remaining array is fair!
//
// Key Insight:
//   Removing `a[i]` leaves indices `< i` with their ORIGINAL parity, while
//   every element at index `> i` shifts left by 1 and FLIPS its parity!
//     - `newEvenSum = leftEven + rightOdd`
//     - `newOddSum  = leftOdd  + rightEven`
// Complexity: O(N) time, O(1) extra space!

int waysToMakeFair(const std::vector<int>& a) {
    long long rightEven = 0;
    long long rightOdd = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        if (i % 2 == 0) rightEven += a[i];
        else rightOdd += a[i];
    }

    long long leftEven = 0;
    long long leftOdd = 0;
    int ways = 0;

    for (size_t i = 0; i < a.size(); ++i) {
        if (i % 2 == 0) rightEven -= a[i];
        else rightOdd -= a[i];

        if (leftEven + rightOdd == leftOdd + rightEven) {
            ++ways;
        }

        if (i % 2 == 0) leftEven += a[i];
        else leftOdd += a[i];
    }
    return ways;
}

// ============================================================================
// LEVEL 2 — PHASE 5: PARTITION DISJOINT & 2D EQUAL-SUM GRID SPLIT
// ============================================================================

// [HARD-1] Smallest left prefix `[0 .. k]` such that `max(left) <= min(right)`
// (LeetCode 915) in O(N) time and O(N) space (or O(1) space!):
// Here we show the explicit `sufMin` form for crystal clarity:
//   `maxLeft <= sufMin[i + 1]` -> return `i + 1` (length of left part).
size_t partitionDisjointLength(const std::vector<int>& a) {
    assert(a.size() >= 2);
    const size_t n = a.size();
    std::vector<int> sufMin(n);
    sufMin[n - 1] = a[n - 1];
    for (size_t i = n - 1; i > 0; --i) {
        sufMin[i - 1] = std::min(a[i - 1], sufMin[i]);
    }

    int leftMax = a[0];
    for (size_t i = 0; i + 1 < n; ++i) {
        leftMax = std::max(leftMax, a[i]);
        if (leftMax <= sufMin[i + 1]) {
            return i + 1;
        }
    }
    return n - 1;
}

// [HARD-2] Check if a 2D matrix can be cut by ONE horizontal OR ONE vertical
// line into two non-empty subgrids with equal total sums in O(R * C) time.
bool canSplitGridEqually(const std::vector<std::vector<int>>& grid) {
    if (grid.empty() || grid[0].empty()) return false;
    const size_t R = grid.size();
    const size_t C = grid[0].size();

    long long total = 0;
    for (const auto& row : grid) {
        for (int v : row) total += v;
    }
    if (total % 2 != 0) return false;
    const long long half = total / 2;

    // Try horizontal cuts (between row `r` and `r + 1`)
    long long rowPrefix = 0;
    for (size_t r = 0; r + 1 < R; ++r) {
        for (size_t c = 0; c < C; ++c) rowPrefix += grid[r][c];
        if (rowPrefix == half) return true;
    }

    // Try vertical cuts (between col `c` and `c + 1`)
    long long colPrefix = 0;
    for (size_t c = 0; c + 1 < C; ++c) {
        for (size_t r = 0; r < R; ++r) colPrefix += grid[r][c];
        if (colPrefix == half) return true;
    }
    return false;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `findAllExclusivePivots({4, 6, 10, 3, 7})` ===\n";
    // total = 30
    //   i=0 ( 4): left=0,  right=26 -> no, left=4
    //   i=1 ( 6): left=4,  right=20 -> no, left=10
    //   i=2 (10): left=10, right=10 -> EQUILIBRIUM at index 2!
    //   i=3 ( 3): left=20, right=7  -> no, left=23
    //   i=4 ( 7): left=23, right=0  -> no
    auto pivots = findAllExclusivePivots({4, 6, 10, 3, 7});
    std::cout << "  Equilibrium indices: ";
    for (size_t idx : pivots) std::cout << idx << " ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced `waysToMakeFair({2, 1, 6, 4})` ===\n";
    // Init: rightEven = 2 + 6 = 8, rightOdd = 1 + 4 = 5
    //   i=0 (2): rightEven=6, rightOdd=5 -> 0+5 != 0+6
    //   i=1 (1): rightEven=6, rightOdd=4 -> 2+4 == 0+6 -> FAIR! (arr={2,6,4})
    //   i=2 (6): rightEven=0, rightOdd=4 -> 2+4 != 1+0
    //   i=3 (4): rightEven=0, rightOdd=0 -> 8+0 != 1+0
    // Total ways = 1!
    std::cout << "  Fair removals in {2, 1, 6, 4} = "
              << waysToMakeFair({2, 1, 6, 4}) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    assert((findAllExclusivePivots({4, 6, 10, 3, 7}) == std::vector<size_t>{2}));
    assert((findAllExclusivePivots({0, 0, 0}) == std::vector<size_t>{0, 1, 2}));
    assert(findInclusiveEqualSplit({3, 2, 1, 4, 2}) == 2); // [3,2,1]=6 | [4,2]=6
    assert(findInclusiveEqualSplit({1, 2, 4}) == -1);
    assert(minImbalanceSplit({10, 3, 6}) == 0); // |10 - 9| = 1

    // Phase 3 tests: 3-way partition
    assert(canPartitionThreeEqualParts({0, 2, 1, -6, 6, -7, 9, 1, 2, 0, 1}));
    assert(!canPartitionThreeEqualParts({0, 2, 1, -6, 6, 7, 9, -1, 2, 0, 1}));
    assert(canPartitionThreeEqualParts({0, 0, 0, 0}));

    // Phase 4 tests: Fair array
    assert(waysToMakeFair({2, 1, 6, 4}) == 1);
    assert(waysToMakeFair({1, 1, 1}) == 3);
    assert(waysToMakeFair({1, 2, 3}) == 0);

    // Phase 5 tests: Disjoint partition & 2D grid split
    assert(partitionDisjointLength({5, 0, 3, 8, 6}) == 3); // [5, 0, 3] | [8, 6]
    assert(canSplitGridEqually({{1, 4}, {2, 3}}));        // Vertical cut: 1+2=3? Wait: col0=3, col1=7; row0=5, row1=5 -> horizontal!
    assert(!canSplitGridEqually({{1, 2}, {4, 5}}));

    std::cout << "\n[PASS] All D06 equilibrium & split assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
