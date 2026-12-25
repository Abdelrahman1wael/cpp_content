// ============================================================================
// F06. Sliding Window — Threshold Streaks, K-Flips & Character Replacement
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> F Two Pointer & Sliding Window
// Standard: C++17 (<algorithm>, <array>, <cassert>, <cstddef>, <iostream>, <numeric>, <string>, <unordered_map>, <unordered_set>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Fixed-Window Thresholds & K-Miss Tolerance Streaks
//     Phase 1: Integer-Safe Average Streaks & Strict Consecutive Runs
//     Phase 2: Longest Streak >= Threshold Allowing Up to K Misses (O(N))
//
//   LEVEL 2 — Frequency-Dominant Windows, Baskets & Complement Sums
//     Phase 3: Longest Repeating Character Replacement (Non-Shrinking Window!)
//     Phase 4: At Most 2 Distinct Types (Fruit Baskets) & Max Unique Sum
//     Phase 5: Min Operations to Reduce X to Zero (Complement Target Sum)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - All sliding-window streak algorithms : O(N) time
// ============================================================================

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: THRESHOLD WINDOWS & K-MISS STREAKS (SIMPLE -> MED)
// ============================================================================

// [SIMPLE-1] Count `k`-length windows with `average >= targetAvg` using exact
// 64-bit integer multiplication `win >= targetAvg * k`.
int countQualifyingWindows(const std::vector<int>& scores, size_t k,
                           int targetAvg) {
    if (k == 0 || scores.size() < k) return 0;
    const long long targetSum = static_cast<long long>(targetAvg) *
                                static_cast<long long>(k);
    long long win = 0;
    for (size_t i = 0; i < k; ++i) win += scores[i];
    int count = (win >= targetSum) ? 1 : 0;
    for (size_t i = k; i < scores.size(); ++i) {
        win += scores[i] - scores[i - k];
        if (win >= targetSum) ++count;
    }
    return count;
}

// [SIMPLE-2] Longest strict consecutive run where every element >= `minVal`.
size_t longestStrictStreak(const std::vector<int>& scores, int minVal) {
    size_t cur = 0;
    size_t best = 0;
    for (int s : scores) {
        if (s >= minVal) {
            ++cur;
            best = std::max(best, cur);
        } else {
            cur = 0;
        }
    }
    return best;
}

// [MEDIUM-1] Longest streak where `score >= minVal`, allowing at most `k`
// "misses" (`score < minVal`) inside the window (Max Consecutive Ones III).
size_t longestStreakWithKMisses(const std::vector<int>& scores, int minVal,
                                size_t k) {
    size_t l = 0;
    size_t misses = 0;
    size_t best = 0;

    for (size_t r = 0; r < scores.size(); ++r) {
        if (scores[r] < minVal) ++misses;
        while (misses > k) {
            if (scores[l++] < minVal) --misses;
        }
        best = std::max(best, r - l + 1);
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 3: LONGEST REPEATING CHARACTER REPLACEMENT (HARD)
// ============================================================================
// Classic Pattern (LeetCode 424):
//   Given uppercase string `s` and budget `k`, you can replace at most `k`
//   characters to make a substring of all identical characters.
//   Window `[l .. r]` is valid iff: `(r - l + 1) - maxFreqInWindow <= k`.
//   Non-shrinking trick: `maxFreq` only needs to track the HIGHEST frequency
//   ever seen in any valid window, because a shorter window can never beat `best`!

size_t characterReplacement(const std::string& s, size_t k) {
    std::array<size_t, 26> freq{};
    size_t l = 0;
    size_t maxFreq = 0;
    size_t best = 0;

    for (size_t r = 0; r < s.size(); ++r) {
        size_t idx = static_cast<size_t>(s[r] - 'A');
        maxFreq = std::max(maxFreq, ++freq[idx]);
        if ((r - l + 1) - maxFreq > k) {
            --freq[static_cast<size_t>(s[l++] - 'A')];
        }
        best = std::max(best, r - l + 1);
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 4: TWO-TYPE STREAK & MAX UNIQUE ERASURE VALUE
// ============================================================================

// [MEDIUM-2] Longest subarray containing at most 2 distinct values (LeetCode 904).
size_t longestAtMostTwoTypes(const std::vector<int>& types) {
    std::unordered_map<int, int> freq;
    size_t l = 0;
    size_t best = 0;

    for (size_t r = 0; r < types.size(); ++r) {
        ++freq[types[r]];
        while (freq.size() > 2) {
            int out = types[l++];
            if (--freq[out] == 0) freq.erase(out);
        }
        best = std::max(best, r - l + 1);
    }
    return best;
}

// [MEDIUM-3] Maximum sum of a contiguous subarray with ALL unique elements
// (LeetCode 1695):
long long maxUniqueSubarraySum(const std::vector<int>& nums) {
    std::unordered_set<int> window;
    size_t l = 0;
    long long curSum = 0;
    long long bestSum = 0;

    for (size_t r = 0; r < nums.size(); ++r) {
        while (window.count(nums[r])) {
            window.erase(nums[l]);
            curSum -= nums[l++];
        }
        window.insert(nums[r]);
        curSum += nums[r];
        bestSum = std::max(bestSum, curSum);
    }
    return bestSum;
}

// ============================================================================
// LEVEL 2 — PHASE 5: MIN OPERATIONS TO REDUCE X TO ZERO (COMPLEMENT WINDOW)
// ============================================================================
// Remove elements from left/right ends of positive `nums` to sum to `x` using
// the FEWEST removals (LeetCode 1658):
//   Removing ends summing to `x` <=> keeping a CONTIGUOUS middle subarray
//   summing to `target = total - x` of MAXIMUM length!
//   Answer = `N - maxMidLen` (or `-1` if impossible).

int minOpsReduceToZero(const std::vector<int>& nums, long long x) {
    long long total = std::accumulate(nums.begin(), nums.end(), 0LL);
    long long target = total - x;
    if (target < 0) return -1;
    if (target == 0) return static_cast<int>(nums.size());

    size_t l = 0;
    long long cur = 0;
    int bestMid = -1;
    for (size_t r = 0; r < nums.size(); ++r) {
        cur += nums[r];
        while (cur > target && l <= r) {
            cur -= nums[l++];
        }
        if (cur == target) {
            bestMid = std::max(bestMid, static_cast<int>(r - l + 1));
        }
    }
    return (bestMid == -1) ? -1 : (static_cast<int>(nums.size()) - bestMid);
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `countQualifyingWindows({6,8,9,5,8,9}, k=3, avg=7)` ===\n";
    //   targetSum = 7 * 3 = 21
    //   [6, 8, 9] = 23 >= 21 (count=1)
    //   [8, 9, 5] = 22 >= 21 (count=2)
    //   [9, 5, 8] = 22 >= 21 (count=3)
    //   [5, 8, 9] = 22 >= 21 (count=4)
    std::cout << "  Qualifying windows = "
              << countQualifyingWindows({6, 8, 9, 5, 8, 9}, 3, 7) << "\n";

    std::cout << "\n=== Phase 6B: Traced `characterReplacement(\"AABABBA\", k=1)` ===\n";
    //   r=0..2 "AAB": len=3, maxFreq=2 ('A'), 3-2=1 <= 1 -> best=3
    //   r=3 "AABA":   len=4, maxFreq=3 ('A'), 4-3=1 <= 1 -> best=4!
    //   r=4 "AABAB":  len=5, maxFreq=3, 5-3=2 > 1 -> shift l=1 ("ABAB")
    std::cout << "  Max length = " << characterReplacement("AABABBA", 1) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    assert(countQualifyingWindows({6, 8, 9, 5, 8, 9}, 3, 7) == 4);
    assert(longestStrictStreak({6, 8, 9, 5, 8, 9}, 7) == 2);
    assert(longestStreakWithKMisses({6, 8, 9, 5, 8, 9}, 7, 1) == 5); // [8,9,5,8,9]

    // Phase 3 tests: Character replacement
    assert(characterReplacement("ABAB", 2) == 4);
    assert(characterReplacement("AABABBA", 1) == 4);

    // Phase 4 tests: Two types & unique sum
    assert(longestAtMostTwoTypes({1, 2, 3, 2, 2}) == 4); // [2, 3, 2, 2]
    assert(maxUniqueSubarraySum({4, 2, 4, 5, 6}) == 17); // [2, 4, 5, 6]

    // Phase 5 tests: Reduce X to zero
    assert(minOpsReduceToZero({1, 1, 4, 2, 3}, 5) == 2); // 2 + 3
    assert(minOpsReduceToZero({5, 6, 7, 8, 9}, 4) == -1);
    assert(minOpsReduceToZero({3, 2, 20, 1, 1, 3}, 10) == 5);

    std::cout << "\n[PASS] All F06 threshold & streak window assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
