// ============================================================================
// F07. Variable Sliding Window — Sum == K, Sum >= K, AtMost-K & Negatives
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> F Two Pointer & Sliding Window
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <unordered_map>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Variable Expand/Shrink Windows on Non-Negative Arrays (O(1) Space)
//     Phase 1: Longest Subarray Sum <= K & Sum == K (Monotonicity Requirement)
//     Phase 2: Shortest Subarray Sum >= Target (Shrink While Valid, O(N))
//
//   LEVEL 2 — AtMost(K)-AtMost(K-1) Trick & Negative-Value HashMap Fallback
//     Phase 3: Count Subarrays With Sum == Goal in O(1) Space (Non-Negative)
//     Phase 4: Count Nice Subarrays (Exactly K Odd Numbers, O(1) Space)
//     Phase 5: Why Negatives Break Sliding Window -> Prefix + HashMap Fallback
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Non-negative variable windows : O(N) time, O(1) space
//   - Negative-safe Prefix + Map    : O(N) avg time, O(N) space
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: NON-NEGATIVE VARIABLE WINDOWS (SIMPLE -> MEDIUM)
// ============================================================================
// MONOTONICITY REQUIREMENT:
//   Shrinking the left pointer `l` when `sum > k` ONLY works if every element
//   is `>= 0` (so shrinking `l` strictly decreases or preserves `sum`, and
//   expanding `r` strictly increases or preserves `sum`).

// [SIMPLE-1] Longest contiguous subarray of non-negative ints with `sum == k`.
size_t longestSubarraySumKNonNeg(const std::vector<int>& nums, long long k) {
    if (k < 0) return 0;
    size_t l = 0;
    long long sum = 0;
    size_t bestLen = 0;

    for (size_t r = 0; r < nums.size(); ++r) {
        assert(nums[r] >= 0);
        sum += nums[r];
        while (sum > k && l <= r) {
            sum -= nums[l++];
        }
        if (sum == k) {
            bestLen = std::max(bestLen, r - l + 1);
        }
    }
    return bestLen;
}

// [SIMPLE-2] Longest contiguous subarray of non-negative ints with `sum <= k`.
size_t longestSubarraySumAtMostK(const std::vector<int>& nums, long long k) {
    if (k < 0) return 0;
    size_t l = 0;
    long long sum = 0;
    size_t bestLen = 0;

    for (size_t r = 0; r < nums.size(); ++r) {
        assert(nums[r] >= 0);
        sum += nums[r];
        while (sum > k && l <= r) {
            sum -= nums[l++];
        }
        bestLen = std::max(bestLen, r - l + 1);
    }
    return bestLen;
}

// [MEDIUM-1] Shortest contiguous subarray of positive ints with `sum >= target`
// (LeetCode 209) in O(N) time and O(1) space (returns 0 if none exists).
// Notice the reversed shrink condition: shrink WHILE VALID (`sum >= target`)!
size_t shortestSubarraySumAtLeast(const std::vector<int>& nums,
                                  long long target) {
    size_t l = 0;
    long long sum = 0;
    size_t best = nums.size() + 1;

    for (size_t r = 0; r < nums.size(); ++r) {
        assert(nums[r] >= 0);
        sum += nums[r];
        while (sum >= target && l <= r) {
            best = std::min(best, r - l + 1);
            sum -= nums[l++];
        }
    }
    return (best <= nums.size()) ? best : 0;
}

// ============================================================================
// LEVEL 2 — PHASE 3: COUNT SUBARRAYS WITH SUM == GOAL IN O(1) SPACE
// ============================================================================
// On non-negative arrays (e.g. Binary Subarrays With Sum — LeetCode 930):
//   `countExactly(goal) = countAtMost(goal) - countAtMost(goal - 1)`!
//   Why? Every subarray with `sum <= goal` has `sum` in `{0, ..., goal - 1}`
//   OR `sum == goal`. Subtracting `sum <= goal - 1` leaves `sum == goal` in
//   O(N) time and O(1) space (no HashMap needed!).

long long countSubarraysSumAtMost(const std::vector<int>& nums, long long k) {
    if (k < 0) return 0;
    size_t l = 0;
    long long sum = 0;
    long long count = 0;

    for (size_t r = 0; r < nums.size(); ++r) {
        sum += nums[r];
        while (sum > k && l <= r) {
            sum -= nums[l++];
        }
        count += static_cast<long long>(r - l + 1);
    }
    return count;
}

long long countSubarraysSumExactNonNeg(const std::vector<int>& nums,
                                       long long goal) {
    return countSubarraysSumAtMost(nums, goal) -
           countSubarraysSumAtMost(nums, goal - 1);
}

// ============================================================================
// LEVEL 2 — PHASE 4: COUNT NICE SUBARRAYS (EXACTLY K ODD NUMBERS)
// ============================================================================
// Classic Pattern (LeetCode 1248):
//   Replace each `x` mentally with `x & 1` (1 if odd, 0 if even) -> reduces
//   directly to `atMostOdds(k) - atMostOdds(k - 1)` in O(N) time, O(1) space!

long long countAtMostKOdds(const std::vector<int>& nums, int k) {
    if (k < 0) return 0;
    size_t l = 0;
    int odds = 0;
    long long count = 0;

    for (size_t r = 0; r < nums.size(); ++r) {
        odds += (nums[r] & 1);
        while (odds > k && l <= r) {
            odds -= (nums[l++] & 1);
        }
        count += static_cast<long long>(r - l + 1);
    }
    return count;
}

long long countNiceSubarrays(const std::vector<int>& nums, int k) {
    return countAtMostKOdds(nums, k) - countAtMostKOdds(nums, k - 1);
}

// ============================================================================
// LEVEL 2 — PHASE 5: WHEN NEGATIVES EXIST -> PREFIX SUM + HASHMAP (HARD)
// ============================================================================
// Why does sliding window FAIL on `{3, -2, 5}` with `k = 6`?
//   At `r=1`, `sum = 1 <= 6`, so window stays `[0..1]`.
//   If `k = 1`, at `r=0` (`sum = 3 > 1`) sliding window shrinks `l` to 1,
//   discarding index 0 — MISSING `[3, -2]` which later drops back down to 1!
// Solution for ANY integers (positive, zero, negative):
//   Store the EARLIEST index where each `prefixSum` appeared!

size_t longestSubarraySumKWithNegatives(const std::vector<int>& nums,
                                        long long k) {
    std::unordered_map<long long, int> firstIdx;
    firstIdx.reserve(nums.size() + 1);
    firstIdx[0] = -1;

    long long pref = 0;
    size_t bestLen = 0;
    for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
        pref += nums[static_cast<size_t>(i)];
        if (auto it = firstIdx.find(pref - k); it != firstIdx.end()) {
            bestLen = std::max(bestLen, static_cast<size_t>(i - it->second));
        }
        firstIdx.try_emplace(pref, i); // Keep earliest index only
    }
    return bestLen;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `longestSubarraySumKNonNeg({2,3,1,2,4,3}, k=7)` ===\n";
    //   r=0 (2): sum=2
    //   r=1 (3): sum=5
    //   r=2 (1): sum=6
    //   r=3 (2): sum=8 > 7 -> shrink l=1 (sum=6)
    //   r=4 (4): sum=10> 7 -> shrink l=2 (sum=7 == 7!) -> len = 4-2+1 = 3 ([1,2,4])
    //   r=5 (3): sum=10> 7 -> shrink l=3 (9), l=4 (7 == 7) -> len = 2 ([4,3])
    // Best length = 3!
    std::cout << "  Longest sum=7 len = "
              << longestSubarraySumKNonNeg({2, 3, 1, 2, 4, 3}, 7) << "\n";

    std::cout << "\n=== Phase 6B: Traced Negative-Safe Prefix+Map ({1,-1,5,-2,3}, k=3) ===\n";
    //   [1, -1, 5, -2] sums to 3 -> length = 4!
    std::cout << "  Longest sum=3 (with negatives) = "
              << longestSubarraySumKWithNegatives({1, -1, 5, -2, 3}, 3) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    assert(longestSubarraySumKNonNeg({2, 3, 1, 2, 4, 3}, 7) == 3);
    assert(longestSubarraySumAtMostK({2, 3, 1, 2, 4, 3}, 7) == 3);
    assert(shortestSubarraySumAtLeast({2, 3, 1, 2, 4, 3}, 7) == 2); // [4, 3]
    assert(shortestSubarraySumAtLeast({1, 1, 1}, 10) == 0);

    // Phase 3 tests: Count exact sum in O(1) space
    assert(countSubarraysSumExactNonNeg({1, 0, 1, 0, 1}, 2) == 4);
    assert(countSubarraysSumExactNonNeg({0, 0, 0, 0, 0}, 0) == 15);

    // Phase 4 tests: Nice subarrays
    assert(countNiceSubarrays({1, 1, 2, 1, 1}, 3) == 2);
    assert(countNiceSubarrays({2, 2, 2, 1, 2, 2, 1, 2, 2, 2}, 2) == 16);

    // Phase 5 tests: Negatives
    assert(longestSubarraySumKWithNegatives({1, -1, 5, -2, 3}, 3) == 4);
    assert(longestSubarraySumKWithNegatives({-2, -1, 2, 1}, 1) == 2);

    std::cout << "\n[PASS] All F07 variable sliding-window assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
