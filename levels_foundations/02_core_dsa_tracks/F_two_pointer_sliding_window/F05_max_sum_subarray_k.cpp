// ============================================================================
// F05. Fixed Sliding Window — Sum, Thresholds, Distinct K & Circular Windows
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> F Two Pointer & Sliding Window
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <numeric>, <string>, <unordered_map>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Fixed-Length O(1) Slide Mechanics & Threshold Counting
//     Phase 1: Max Sum, Start Index & Min Average of Length-K Windows
//     Phase 2: Windows >= Threshold (Integer Safe) & Max Vowels in Window
//
//   LEVEL 2 — Distinct Fixed Windows, Circular Grouping & Complement Windows
//     Phase 3: Max Sum of Distinct Subarrays of Length K (Hash + Window)
//     Phase 4: Min Swaps to Group All 1s (Circular Fixed Window of Size K)
//     Phase 5: Boosted Window Gain & Ends-Picking (Complement Window Trick)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - All fixed sliding window algorithms : O(N) time, O(1) or O(K) space
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: FIXED WINDOW SLIDE & THRESHOLD COUNTING
// ============================================================================
// Fixed-Window Template (length `k`):
//   1. Sum the first `k` elements `[0 .. k - 1]`.
//   2. For `i = k .. N - 1`:
//        `win += a[i] - a[i - k];`  (enter right, leave left in O(1)!)

// [SIMPLE-1] Max sum of any contiguous subarray of length `k`.
long long maxSumWindowK(const std::vector<int>& a, size_t k) {
    if (k == 0 || a.size() < k) return 0;
    long long win = 0;
    for (size_t i = 0; i < k; ++i) win += a[i];
    long long best = win;
    for (size_t i = k; i < a.size(); ++i) {
        win += a[i] - a[i - k];
        best = std::max(best, win);
    }
    return best;
}

// [SIMPLE-2] Minimum average of any contiguous subarray of length `k`.
double minAvgWindowK(const std::vector<int>& a, size_t k) {
    if (k == 0 || a.size() < k) return 0.0;
    long long win = 0;
    for (size_t i = 0; i < k; ++i) win += a[i];
    long long bestMin = win;
    for (size_t i = k; i < a.size(); ++i) {
        win += a[i] - a[i - k];
        bestMin = std::min(bestMin, win);
    }
    return static_cast<double>(bestMin) / static_cast<double>(k);
}

// [MEDIUM-1] Count subarrays of size `k` whose average >= `threshold`
// (uses exact integer check `win >= threshold * k` to avoid float rounding!).
int countWindowsAvgAtLeast(const std::vector<int>& a, size_t k, int threshold) {
    if (k == 0 || a.size() < k) return 0;
    const long long targetSum = static_cast<long long>(threshold) *
                                static_cast<long long>(k);
    long long win = 0;
    for (size_t i = 0; i < k; ++i) win += a[i];
    int count = (win >= targetSum) ? 1 : 0;
    for (size_t i = k; i < a.size(); ++i) {
        win += a[i] - a[i - k];
        if (win >= targetSum) ++count;
    }
    return count;
}

// [MEDIUM-2] Maximum number of vowels in any substring of length `k`.
int maxVowelsInWindow(const std::string& s, size_t k) {
    if (k == 0 || s.size() < k) return 0;
    auto isVowel = [](char c) {
        return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
    };
    int cur = 0;
    for (size_t i = 0; i < k; ++i) {
        if (isVowel(s[i])) ++cur;
    }
    int best = cur;
    for (size_t i = k; i < s.size(); ++i) {
        if (isVowel(s[i])) ++cur;
        if (isVowel(s[i - k])) --cur;
        best = std::max(best, cur);
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 3: MAX SUM OF DISTINCT SUBARRAYS OF LENGTH K
// ============================================================================
// Classic Pattern (LeetCode 2461):
//   Slide a fixed window of size `k` while maintaining `freq[val]` and `winSum`.
//   The window has ALL `k` distinct elements iff `freq.size() == k`!

long long maxDistinctSubarraySumK(const std::vector<int>& nums, size_t k) {
    if (k == 0 || nums.size() < k) return 0;
    std::unordered_map<int, int> freq;
    freq.reserve(k + 1);
    long long winSum = 0;
    long long best = 0;

    for (size_t i = 0; i < nums.size(); ++i) {
        winSum += nums[i];
        ++freq[nums[i]];

        if (i >= k) {
            int out = nums[i - k];
            winSum -= out;
            if (--freq[out] == 0) freq.erase(out);
        }
        if (i + 1 >= k && freq.size() == k) {
            best = std::max(best, winSum);
        }
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 4: CIRCULAR FIXED WINDOW (MIN SWAPS TO GROUP ALL 1S)
// ============================================================================
// Classic Pattern (LeetCode 2134):
//   In a circular binary array, what is the minimum number of swaps to group
//   all `1`s together?
//   Let `totalOnes = count(1)`. Any final grouped state is a contiguous circular
//   window of length `totalOnes`! Finding the window of length `totalOnes` that
//   ALREADY has the most `1`s (`maxOnes`) gives `minSwaps = totalOnes - maxOnes`!

int minSwapsToGroupAllOnes(const std::vector<int>& bits) {
    size_t totalOnes = static_cast<size_t>(
        std::count(bits.begin(), bits.end(), 1));
    if (totalOnes <= 1 || totalOnes == bits.size()) return 0;

    const size_t n = bits.size();
    size_t onesInWin = 0;
    for (size_t i = 0; i < totalOnes; ++i) {
        onesInWin += static_cast<size_t>(bits[i]);
    }
    size_t maxOnes = onesInWin;

    // Slide around circular wraparound for `n - 1` more positions
    for (size_t i = 1; i < n; ++i) {
        onesInWin -= static_cast<size_t>(bits[i - 1]);
        onesInWin += static_cast<size_t>(bits[(i + totalOnes - 1) % n]);
        maxOnes = std::max(maxOnes, onesInWin);
    }
    return static_cast<int>(totalOnes - maxOnes);
}

// ============================================================================
// LEVEL 2 — PHASE 5: BOOSTED WINDOW & COMPLEMENT WINDOW TRICK
// ============================================================================

// [HARD-1] Boosted Window Gain (Grumpy Bookstore Owner — LeetCode 1052):
//   - Base score = sum of `values[i]` where `active[i] == 1`.
//   - You can activate ONE contiguous window of length `k`, recovering any
//     `values[i]` in that window where `active[i] == 0`.
//   Return maximum total score in O(N) time, O(1) space.
long long maxScoreWithBoostWindow(const std::vector<int>& values,
                                  const std::vector<int>& active, size_t k) {
    assert(values.size() == active.size());
    long long base = 0;
    for (size_t i = 0; i < values.size(); ++i) {
        if (active[i] == 1) base += values[i];
    }

    long long extra = 0;
    long long bestExtra = 0;
    for (size_t i = 0; i < values.size(); ++i) {
        if (active[i] == 0) extra += values[i];
        if (i >= k && active[i - k] == 0) extra -= values[i - k];
        if (i + 1 >= k || i + 1 == values.size()) {
            bestExtra = std::max(bestExtra, extra);
        }
    }
    return base + bestExtra;
}

// [HARD-2] Max Points From Cards (LeetCode 1423 — Complement Window!):
// Pick `k` cards from either the left or right end of `cards`.
// Instead of trying all `k + 1` end splits, notice the remaining `n - k`
// unpicked cards form a CONTIGUOUS middle subarray!
// Minimizing the `(n - k)`-length middle window maximizes our `k` picked cards!
long long maxScorePickingKFromEnds(const std::vector<int>& cards, size_t k) {
    const size_t n = cards.size();
    long long total = std::accumulate(cards.begin(), cards.end(), 0LL);
    if (k >= n) return total;

    const size_t midLen = n - k;
    long long win = 0;
    for (size_t i = 0; i < midLen; ++i) win += cards[i];
    long long minMid = win;
    for (size_t i = midLen; i < n; ++i) {
        win += cards[i] - cards[i - midLen];
        minMid = std::min(minMid, win);
    }
    return total - minMid;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `maxSumWindowK({400,520,480,610,590,430}, k=3)` ===\n";
    //   [400, 520, 480] -> 1400
    //   +610 - 400      -> 1610
    //   +590 - 520      -> 1680  <-- MAX!
    //   +430 - 480      -> 1630
    std::cout << "  Max 3-day sum = "
              << maxSumWindowK({400, 520, 480, 610, 590, 430}, 3) << "\n";

    std::cout << "\n=== Phase 6B: Traced `minSwapsToGroupAllOnes({0,1,0,1,1,0,0})` ===\n";
    // totalOnes = 3 -> slide circular window of length 3:
    //   best window [3, 4, 5] or [2, 3, 4] has 2 ones -> swaps = 3 - 2 = 1!
    std::cout << "  Min swaps = "
              << minSwapsToGroupAllOnes({0, 1, 0, 1, 1, 0, 0}) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    std::vector<int> steps = {400, 520, 480, 610, 590, 430};
    assert(maxSumWindowK(steps, 3) == 1680);
    assert(minAvgWindowK(steps, 2) == 460.0);
    assert(countWindowsAvgAtLeast({2, 2, 2, 2, 5, 5, 5, 8}, 3, 4) == 3);
    assert(maxVowelsInWindow("abciiidef", 3) == 3);

    // Phase 3 tests: Distinct subarray sum K
    assert(maxDistinctSubarraySumK({1, 5, 4, 2, 9, 9, 9}, 3) == 15); // {4,2,9}
    assert(maxDistinctSubarraySumK({4, 4, 4}, 3) == 0);

    // Phase 4 tests: Circular min swaps
    assert(minSwapsToGroupAllOnes({0, 1, 0, 1, 1, 0, 0}) == 1);
    assert(minSwapsToGroupAllOnes({0, 1, 1, 1, 0, 0, 1, 1, 0}) == 2);

    // Phase 5 tests: Boosted window & Ends picking
    assert(maxScoreWithBoostWindow({1, 0, 1, 2, 1, 1, 7, 5},
                                   {1, 0, 1, 0, 1, 1, 0, 1}, 3) == 16);
    assert(maxScorePickingKFromEnds({1, 2, 3, 4, 5, 6, 1}, 3) == 12); // 1+6+5

    std::cout << "\n[PASS] All F05 fixed sliding-window assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
