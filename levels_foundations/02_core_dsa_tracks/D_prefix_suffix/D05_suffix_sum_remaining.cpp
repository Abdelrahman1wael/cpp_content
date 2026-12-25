// ============================================================================
// D05. Suffix Arrays — Suffix Sum/Max, Leaders, Rain Water & Two-Pass DP
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> D Prefix & Suffix
// Standard: C++17 (<algorithm>, <cassert>, <cmath>, <cstddef>, <iostream>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Right-to-Left Suffix Sums, Suffix Extremes & Leaders
//     Phase 1: Suffix Sum (Unpadded & 1-Padded) + Suffix Max / Suffix Min
//     Phase 2: Array Leaders (Right-to-Left Scan) & Split-Point Balance
//
//   LEVEL 2 — Prefix + Suffix Dual-Pass Algorithms
//     Phase 3: Trapping Rain Water (Prefix-Max + Suffix-Max & O(1) Two-Pointer)
//     Phase 4: Stock Profit (1 Trade via Suffix-Max & 2 Trades via Prefix+Suffix)
//     Phase 5: Minimum Average Difference & Two-Pass Peak-Valley Candy
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Suffix build / Leaders / Stock / Candy / Rain : O(N) time
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <limits>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: SUFFIX SUM, SUFFIX MAX & SUFFIX MIN
// ============================================================================
// A suffix array aggregates information from index `i` to the end `N - 1`:
//   - `suf[i] = a[i] + a[i + 1] + ... + a[N - 1]`
//   - Build right-to-left: `suf[N - 1] = a[N - 1]`, then
//     `for (i = N - 2 down to 0): suf[i] = a[i] + suf[i + 1]`.

// [SIMPLE-1] Build suffix sum array (`suf[i] = sum(i .. n - 1)`).
std::vector<long long> buildSuffixSum(const std::vector<int>& a) {
    if (a.empty()) return {};
    const size_t n = a.size();
    std::vector<long long> suf(n, 0);
    suf[n - 1] = a[n - 1];
    for (size_t i = n - 1; i > 0; --i) {
        suf[i - 1] = a[i - 1] + suf[i];
    }
    return suf;
}

// [SIMPLE-2] Build suffix maximum (`sufMax[i] = max(a[i .. n - 1])`).
std::vector<int> buildSuffixMax(const std::vector<int>& a) {
    if (a.empty()) return {};
    const size_t n = a.size();
    std::vector<int> sufMax(n);
    sufMax[n - 1] = a[n - 1];
    for (size_t i = n - 1; i > 0; --i) {
        sufMax[i - 1] = std::max(a[i - 1], sufMax[i]);
    }
    return sufMax;
}

// ============================================================================
// LEVEL 1 — PHASE 2: ARRAY LEADERS & SPLIT-POINT BALANCE (MEDIUM)
// ============================================================================

// [MEDIUM-1] Array Leaders:
// An element `a[i]` is a "leader" if it is strictly greater than EVERY element
// to its right (`a[i] > max(a[i+1 .. n-1])`; the last element is always a leader).
// Scanning right-to-left tracking `rightMax` finds all leaders in O(N) time!
std::vector<int> findLeaders(const std::vector<int>& a) {
    if (a.empty()) return {};
    std::vector<int> leaders;
    int rightMax = std::numeric_limits<int>::min();
    for (size_t i = a.size(); i > 0; --i) {
        if (a[i - 1] > rightMax) {
            leaders.push_back(a[i - 1]);
            rightMax = a[i - 1];
        }
    }
    std::reverse(leaders.begin(), leaders.end()); // Restore left-to-right order
    return leaders;
}

// [MEDIUM-2] Count split indices `i` in `[0 .. n - 2]` where
// `sum(0..i) >= sum(i+1..n-1)` (LeetCode 2270).
int countValidPrefixSplits(const std::vector<int>& a) {
    if (a.size() < 2) return 0;
    auto suf = buildSuffixSum(a);
    long long pref = 0;
    int valid = 0;
    for (size_t i = 0; i + 1 < a.size(); ++i) {
        pref += a[i];
        if (pref >= suf[i + 1]) {
            ++valid;
        }
    }
    return valid;
}

// ============================================================================
// LEVEL 2 — PHASE 3: TRAPPING RAIN WATER (PREFIX-MAX + SUFFIX-MAX)
// ============================================================================
// Water trapped above bar `i` equals:
//   `max(0, min(maxHeightLeft[i], maxHeightRight[i]) - height[i])`
//
// Approach A (Explicit Prefix + Suffix Max): O(N) time, O(N) space — crystal clear.
// Approach B (Two-Pointer): O(N) time, O(1) space.

long long trapRainWaterPrefixSuffix(const std::vector<int>& height) {
    const size_t n = height.size();
    if (n < 3) return 0;

    std::vector<int> leftMax(n);
    leftMax[0] = height[0];
    for (size_t i = 1; i < n; ++i) {
        leftMax[i] = std::max(leftMax[i - 1], height[i]);
    }

    auto rightMax = buildSuffixMax(height);
    long long water = 0;
    for (size_t i = 0; i < n; ++i) {
        water += std::min(leftMax[i], rightMax[i]) - height[i];
    }
    return water;
}

// ============================================================================
// LEVEL 2 — PHASE 4: STOCK PROFIT (1 TRADE & 2 TRADES VIA PREFIX+SUFFIX)
// ============================================================================

// [MEDIUM-3] Best Single Buy-Sell Profit via Suffix Max:
// If you buy on day `i`, the best future sell price is `sufMax[i]`.
int maxSingleTradeProfit(const std::vector<int>& prices) {
    if (prices.empty()) return 0;
    auto sufMax = buildSuffixMax(prices);
    int best = 0;
    for (size_t i = 0; i < prices.size(); ++i) {
        best = std::max(best, sufMax[i] - prices[i]);
    }
    return best;
}

// [HARD-1] Best Profit with AT MOST TWO Non-Overlapping Trades (LeetCode 123):
// Split the timeline at index `i`:
//   - `bestLeft[i]`  = max profit from 1 trade inside `[0 .. i]` (prefix pass)
//   - `bestRight[i]` = max profit from 1 trade inside `[i .. n - 1]` (suffix pass)
// Answer = `max_i(bestLeft[i] + bestRight[i])` in O(N) time!
int maxTwoTradesProfit(const std::vector<int>& prices) {
    const size_t n = prices.size();
    if (n < 2) return 0;

    std::vector<int> bestLeft(n, 0);
    int minBuy = prices[0];
    for (size_t i = 1; i < n; ++i) {
        minBuy = std::min(minBuy, prices[i]);
        bestLeft[i] = std::max(bestLeft[i - 1], prices[i] - minBuy);
    }

    std::vector<int> bestRight(n, 0);
    int maxSell = prices[n - 1];
    for (size_t i = n - 1; i > 0; --i) {
        size_t idx = i - 1;
        maxSell = std::max(maxSell, prices[idx]);
        bestRight[idx] = std::max(bestRight[idx + 1], maxSell - prices[idx]);
    }

    int bestTotal = 0;
    for (size_t i = 0; i < n; ++i) {
        bestTotal = std::max(bestTotal, bestLeft[i] + bestRight[i]);
    }
    return bestTotal;
}

// ============================================================================
// LEVEL 2 — PHASE 5: MIN AVERAGE DIFF & TWO-PASS CANDY DISTRIBUTION
// ============================================================================

// [MEDIUM-4] Index `i` minimizing `|avg(0..i) - avg(i+1..n-1)|` (integer floor):
size_t minAverageDifferenceIndex(const std::vector<int>& nums) {
    assert(!nums.empty());
    const size_t n = nums.size();
    auto suf = buildSuffixSum(nums);

    long long pref = 0;
    long long bestDiff = std::numeric_limits<long long>::max();
    size_t bestIdx = 0;

    for (size_t i = 0; i < n; ++i) {
        pref += nums[i];
        long long leftAvg = pref / static_cast<long long>(i + 1);
        long long rightAvg =
            (i + 1 < n) ? (suf[i + 1] / static_cast<long long>(n - i - 1)) : 0;
        long long diff = std::abs(leftAvg - rightAvg);
        if (diff < bestDiff) {
            bestDiff = diff;
            bestIdx = i;
        }
    }
    return bestIdx;
}

// [HARD-2] Two-Pass Candy Distribution (LeetCode 135):
// Every child gets >= 1 candy; if `rating[i] > neighbor`, child `i` gets
// strictly more candies than that neighbor.
//   Pass 1 (left-to-right): enforce `ratings[i] > ratings[i - 1]`.
//   Pass 2 (right-to-left): enforce `ratings[i] > ratings[i + 1]` via `max`.
long long minCandiesTwoPass(const std::vector<int>& ratings) {
    const size_t n = ratings.size();
    if (n == 0) return 0;
    std::vector<int> candies(n, 1);

    for (size_t i = 1; i < n; ++i) {
        if (ratings[i] > ratings[i - 1]) {
            candies[i] = candies[i - 1] + 1;
        }
    }
    for (size_t i = n - 1; i > 0; --i) {
        size_t idx = i - 1;
        if (ratings[idx] > ratings[idx + 1]) {
            candies[idx] = std::max(candies[idx], candies[idx + 1] + 1);
        }
    }

    long long total = 0;
    for (int c : candies) total += c;
    return total;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced Suffix Sum ({5, 8, 6, 9, 7}) ===\n";
    //   suf[4] = 7
    //   suf[3] = 9 + 7 = 16
    //   suf[2] = 6 + 16 = 22
    //   suf[1] = 8 + 22 = 30
    //   suf[0] = 5 + 30 = 35
    auto suf = buildSuffixSum({5, 8, 6, 9, 7});
    std::cout << "  Suffix sums: ";
    for (long long x : suf) std::cout << x << " ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced Leaders ({16, 17, 4, 3, 5, 2}) ===\n";
    // Scan right-to-left:
    //   2  > -inf -> leader (rightMax=2)
    //   5  > 2    -> leader (rightMax=5)
    //   3  <= 5   -> skip
    //   4  <= 5   -> skip
    //   17 > 5    -> leader (rightMax=17)
    //   16 <= 17  -> skip
    // Leaders (L->R): {17, 5, 2}
    auto leaders = findLeaders({16, 17, 4, 3, 5, 2});
    std::cout << "  Leaders: ";
    for (int x : leaders) std::cout << x << " ";
    std::cout << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    assert((buildSuffixSum({5, 8, 6, 9, 7}) ==
            std::vector<long long>{35, 30, 22, 16, 7}));
    assert((findLeaders({16, 17, 4, 3, 5, 2}) == std::vector<int>{17, 5, 2}));
    assert(countValidPrefixSplits({10, 4, -8, 7}) == 2);

    // Phase 3 tests: Rain Water
    assert(trapRainWaterPrefixSuffix({0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}) == 6);
    assert(trapRainWaterPrefixSuffix({4, 2, 0, 3, 2, 5}) == 9);

    // Phase 4 tests: Stock 1 & 2 trades
    assert(maxSingleTradeProfit({7, 1, 5, 3, 6, 4}) == 5);
    assert(maxTwoTradesProfit({3, 3, 5, 0, 0, 3, 1, 4}) == 6); // (0->3) + (1->4)

    // Phase 5 tests: Min Avg Diff & Two-Pass Candy
    assert(minAverageDifferenceIndex({2, 5, 3, 9, 5, 3}) == 3);
    assert(minCandiesTwoPass({1, 0, 2}) == 5);
    assert(minCandiesTwoPass({1, 2, 2}) == 4);

    std::cout << "\n[PASS] All D05 suffix-array assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
