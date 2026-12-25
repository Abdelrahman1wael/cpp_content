// ============================================================================
// F10. Monotonic Deque Windows — Window Max/Min, Deque-DP & Block-Split Max
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> F Two Pointer & Sliding Window
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <deque>, <iostream>, <limits>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Monotonic Deque Mechanics & First Negative in Window K
//     Phase 1: Sliding Window Maximum & Minimum (Index-Based Deque, O(N))
//     Phase 2: First Negative Integer in Every Window of Size K (O(N))
//
//   LEVEL 2 — Deque-Accelerated DP, Max Equation & Block-Split Alternative
//     Phase 3: Jump Game VI & Constrained Subsequence Sum (O(N) Deque-DP)
//     Phase 4: Max Value of `y_i + y_j + |x_i - x_j|` (`x_j - x_i <= k`)
//     Phase 5: Block Prefix-Suffix Window Max (Zero-Deque O(N) Alternative!)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - All sliding-window & deque-DP algorithms : O(N) time, O(K) or O(N) space
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <deque>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: MONOTONIC DEQUE MAX/MIN & FIRST NEGATIVE
// ============================================================================

// [SIMPLE-1] Maximum of every contiguous window of size `k` in O(N) time.
std::vector<int> slidingWindowMax(const std::vector<int>& nums, size_t k) {
    std::vector<int> out;
    if (k == 0 || nums.size() < k) return out;
    out.reserve(nums.size() - k + 1);

    std::deque<size_t> dq; // Indices in strictly decreasing value order
    for (size_t i = 0; i < nums.size(); ++i) {
        if (!dq.empty() && dq.front() + k <= i) dq.pop_front();
        while (!dq.empty() && nums[dq.back()] <= nums[i]) dq.pop_back();
        dq.push_back(i);
        if (i + 1 >= k) out.push_back(nums[dq.front()]);
    }
    return out;
}

// [SIMPLE-2] Minimum of every contiguous window of size `k` in O(N) time.
std::vector<int> slidingWindowMin(const std::vector<int>& nums, size_t k) {
    std::vector<int> out;
    if (k == 0 || nums.size() < k) return out;
    out.reserve(nums.size() - k + 1);

    std::deque<size_t> dq; // Indices in strictly increasing value order
    for (size_t i = 0; i < nums.size(); ++i) {
        if (!dq.empty() && dq.front() + k <= i) dq.pop_front();
        while (!dq.empty() && nums[dq.back()] >= nums[i]) dq.pop_back();
        dq.push_back(i);
        if (i + 1 >= k) out.push_back(nums[dq.front()]);
    }
    return out;
}

// [MEDIUM-1] First negative integer in every window of size `k` (0 if none):
std::vector<int> firstNegativeInWindowK(const std::vector<int>& nums, size_t k) {
    std::vector<int> out;
    if (k == 0 || nums.size() < k) return out;
    out.reserve(nums.size() - k + 1);

    std::deque<size_t> negIdx;
    for (size_t i = 0; i < nums.size(); ++i) {
        if (!negIdx.empty() && negIdx.front() + k <= i) negIdx.pop_front();
        if (nums[i] < 0) negIdx.push_back(i);
        if (i + 1 >= k) {
            out.push_back(negIdx.empty() ? 0 : nums[negIdx.front()]);
        }
    }
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 3: DEQUE-ACCELERATED DYNAMIC PROGRAMMING (O(N))
// ============================================================================

// [HARD-1] Jump Game VI (LeetCode 1696):
// Start at index 0, reach index `N - 1`. From `i`, jump to any `j in [i+1 .. i+k]`.
// Maximize sum of visited `nums[i]`.
// Naive DP: `dp[i] = nums[i] + max_{i-k <= j < i} dp[j]` -> O(N * K).
// Deque-DP: maintain monotonic decreasing deque of `dp` indices -> O(N)!
long long maxJumpScoreWithinK(const std::vector<int>& nums, size_t k) {
    assert(!nums.empty() && k >= 1);
    const size_t n = nums.size();
    std::vector<long long> dp(n, 0);
    dp[0] = nums[0];
    std::deque<size_t> dq;
    dq.push_back(0);

    for (size_t i = 1; i < n; ++i) {
        if (!dq.empty() && dq.front() + k < i) dq.pop_front();
        dp[i] = nums[i] + dp[dq.front()];
        while (!dq.empty() && dp[dq.back()] <= dp[i]) dq.pop_back();
        dq.push_back(i);
    }
    return dp[n - 1];
}

// [HARD-2] Constrained Subsequence Sum (LeetCode 1425):
// Non-empty subsequence where adjacent chosen indices differ by `<= k`.
// Same Deque-DP, except we take `max(0LL, dp[dq.front()])` so we can start fresh!
long long constrainedSubsequenceSum(const std::vector<int>& nums, size_t k) {
    assert(!nums.empty() && k >= 1);
    const size_t n = nums.size();
    std::vector<long long> dp(n, 0);
    std::deque<size_t> dq;
    long long best = std::numeric_limits<long long>::min();

    for (size_t i = 0; i < n; ++i) {
        if (!dq.empty() && dq.front() + k < i) dq.pop_front();
        long long prevBest = dq.empty() ? 0 : std::max(0LL, dp[dq.front()]);
        dp[i] = nums[i] + prevBest;
        best = std::max(best, dp[i]);
        while (!dq.empty() && dp[dq.back()] <= dp[i]) dq.pop_back();
        dq.push_back(i);
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 4: MAX VALUE OF EQUATION (LEETCODE 1499)
// ============================================================================
// Given points `(x_i, y_i)` sorted by `x_i`, maximize `y_i + y_j + (x_j - x_i)`
// over all `i < j` with `x_j - x_i <= k`.
// Rewrite as: `(y_j + x_j) + (y_i - x_i)`.
// Maintain a monotonic decreasing deque of `(y_i - x_i, x_i)`!

long long findMaxValueOfEquation(const std::vector<std::pair<int, int>>& pts,
                                 int k) {
    std::deque<std::pair<long long, int>> dq; // (y_i - x_i, x_i)
    long long best = std::numeric_limits<long long>::min();

    for (const auto& [xj, yj] : pts) {
        while (!dq.empty() && xj - dq.front().second > k) {
            dq.pop_front();
        }
        if (!dq.empty()) {
            best = std::max(best, static_cast<long long>(xj) + yj + dq.front().first);
        }
        long long key = static_cast<long long>(yj) - xj;
        while (!dq.empty() && dq.back().first <= key) {
            dq.pop_back();
        }
        dq.emplace_back(key, xj);
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 5: BLOCK PREFIX-SUFFIX WINDOW MAX (ZERO-DEQUE O(N))
// ============================================================================
// Partition array into blocks of size `k`:
//   - `leftMax[i]`  = max from start of `i`'s block to `i` (prefix max per block)
//   - `rightMax[i]` = max from `i` to end of `i`'s block   (suffix max per block)
// Any window `[i .. i + k - 1]` either aligns with 1 block or straddles a
// single block boundary, so its max is ALWAYS `max(rightMax[i], leftMax[i + k - 1])`!

std::vector<int> slidingWindowMaxBlockSplit(const std::vector<int>& nums,
                                            size_t k) {
    const size_t n = nums.size();
    std::vector<int> out;
    if (k == 0 || n < k) return out;

    std::vector<int> leftMax(n);
    std::vector<int> rightMax(n);
    for (size_t i = 0; i < n; ++i) {
        leftMax[i] = (i % k == 0) ? nums[i] : std::max(leftMax[i - 1], nums[i]);
    }
    for (size_t i = n; i > 0; --i) {
        size_t idx = i - 1;
        rightMax[idx] = (idx == n - 1 || (idx + 1) % k == 0)
                            ? nums[idx]
                            : std::max(rightMax[idx + 1], nums[idx]);
    }

    out.reserve(n - k + 1);
    for (size_t i = 0; i + k <= n; ++i) {
        out.push_back(std::max(rightMax[i], leftMax[i + k - 1]));
    }
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `slidingWindowMax({5,9,6,8,7,10}, k=3)` ===\n";
    //   i=0 ( 5): dq=[0]
    //   i=1 ( 9): pop 0 (5<=9) -> dq=[1]
    //   i=2 ( 6): dq=[1,2]     -> win [0..2] max = 9
    //   i=3 ( 8): pop 2 (6<=8) -> dq=[1,3] -> win [1..3] max = 9
    //   i=4 ( 7): pop 1 (1 <= 4-3), dq=[3,4] -> win [2..4] max = 8
    //   i=5 (10): pop 4,3 -> dq=[5] -> win [3..5] max = 10
    // Output: {9, 9, 8, 10}
    auto maxes = slidingWindowMax({5, 9, 6, 8, 7, 10}, 3);
    std::cout << "  Window maxes: ";
    for (int m : maxes) std::cout << m << " ";
    std::cout << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    std::vector<int> scores = {5, 9, 6, 8, 7, 10};
    assert((slidingWindowMax(scores, 3) == std::vector<int>{9, 9, 8, 10}));
    assert((slidingWindowMin(scores, 3) == std::vector<int>{5, 6, 6, 7}));
    assert((firstNegativeInWindowK({12, -1, -7, 8, -15, 30, 16, 28}, 3) ==
            std::vector<int>{-1, -1, -7, -15, -15, 0}));

    // Phase 3 tests: Deque-DP
    assert(maxJumpScoreWithinK({1, -1, -2, 4, -7, 3}, 2) == 7);
    assert(constrainedSubsequenceSum({10, 2, -10, 5, 20}, 2) == 37);
    assert(constrainedSubsequenceSum({-1, -2, -3}, 1) == -1);

    // Phase 4 tests: Max Value of Equation
    assert(findMaxValueOfEquation({{1, 3}, {2, 0}, {5, 10}, {6, -10}}, 1) == 4);

    // Phase 5 tests: Block-Split equivalence with Monotonic Deque
    assert(slidingWindowMaxBlockSplit(scores, 3) == slidingWindowMax(scores, 3));
    assert(slidingWindowMaxBlockSplit({1, 3, -1, -3, 5, 3, 6, 7}, 3) ==
           slidingWindowMax({1, 3, -1, -3, 5, 3, 6, 7}, 3));

    std::cout << "\n[PASS] All F10 monotonic-deque & DP assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
