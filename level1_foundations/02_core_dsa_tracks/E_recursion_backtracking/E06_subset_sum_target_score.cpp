// ============================================================================
// E06. Subset Sum — Backtracking, 0/1 DP, Partition, Target Sum & Bitset
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> E Recursion & Backtracking
// Standard: C++17 (<algorithm>, <bitset>, <cassert>, <cstddef>, <iostream>, <numeric>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Backtracking Enumeration vs 1D 0/1 Subset-Sum DP
//     Phase 1: Include/Exclude Backtracking & Unique Combination Sum II
//     Phase 2: 0/1 Subset-Sum DP (Why Backward Loop Prevents Reuse!)
//
//   LEVEL 2 — Partition, Count Ways, Target Sum (+/-) & Bitset Speedup
//     Phase 3: Equal-Sum Partition & Minimum Subset Sum Difference
//     Phase 4: Count Subsets Summing to Target & Target Sum (+/-) Reduction
//     Phase 5: Bitset `dp |= (dp << x)` (64x Speedup) & Unbounded Contrast
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - 0/1 Subset-Sum / Partition / Target Sum : O(N * T) time, O(T) space
//   - Bitset Subset-Sum                       : O(N * T / 64) time!
// ============================================================================

#include <algorithm>
#include <bitset>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: BACKTRACKING SUBSET ENUMERATION (SIMPLE -> MEDIUM)
// ============================================================================

// [SIMPLE-1] Find ONE subset of `nums` summing to `target` via backtracking.
bool findOneSubsetHelper(const std::vector<int>& nums, size_t idx, int rem,
                         std::vector<int>& chosen) {
    if (rem == 0) return true;
    if (rem < 0 || idx >= nums.size()) return false;

    // Choice 1: Include nums[idx]
    chosen.push_back(nums[idx]);
    if (findOneSubsetHelper(nums, idx + 1, rem - nums[idx], chosen)) {
        return true;
    }
    chosen.pop_back(); // Backtrack

    // Choice 2: Exclude nums[idx]
    return findOneSubsetHelper(nums, idx + 1, rem, chosen);
}

std::vector<int> findOneSubsetWithSum(const std::vector<int>& nums, int target) {
    std::vector<int> chosen;
    if (target >= 0 && findOneSubsetHelper(nums, 0, target, chosen)) {
        return chosen;
    }
    return {};
}

// [MEDIUM-1] Combination Sum II — All UNIQUE subsets summing to `target`:
// Sort `nums` first; inside the loop at depth `start`, skip duplicate values
// at the same recursion level (`if (i > start && nums[i] == nums[i - 1]) continue;`).
void combUniqueHelper(const std::vector<int>& nums, size_t start, int rem,
                      std::vector<int>& cur,
                      std::vector<std::vector<int>>& out) {
    if (rem == 0) {
        out.push_back(cur);
        return;
    }
    for (size_t i = start; i < nums.size(); ++i) {
        if (nums[i] > rem) break; // Sorted pruning!
        if (i > start && nums[i] == nums[i - 1]) continue; // Deduplicate!
        cur.push_back(nums[i]);
        combUniqueHelper(nums, i + 1, rem - nums[i], cur, out);
        cur.pop_back();
    }
}

std::vector<std::vector<int>> uniqueSubsetsWithSum(std::vector<int> nums,
                                                   int target) {
    std::sort(nums.begin(), nums.end());
    std::vector<std::vector<int>> out;
    std::vector<int> cur;
    combUniqueHelper(nums, 0, target, cur, out);
    return out;
}

// ============================================================================
// LEVEL 1 — PHASE 2: 0/1 SUBSET-SUM DP (WHY BACKWARD LOOP MATTERS!)
// ============================================================================
// `dp[s]` = true iff sum `s` is reachable using a subset of items seen so far.
// CRITICAL RULE:
//   For 0/1 Subset Sum (each item used AT MOST ONCE), iterate `s` BACKWARD
//   from `target` down to `x`!
//   Why? If you iterated forward (`s = x .. target`), `dp[s - x]` would already
//   include `x` from the SAME iteration, letting `x` be reused infinitely!

bool canReachTarget(const std::vector<int>& nums, int target) {
    if (target < 0) return false;
    std::vector<bool> dp(static_cast<size_t>(target) + 1, false);
    dp[0] = true;

    for (int x : nums) {
        if (x < 0 || x > target) continue;
        for (int s = target; s >= x; --s) {
            if (dp[static_cast<size_t>(s - x)]) {
                dp[static_cast<size_t>(s)] = true;
            }
        }
    }
    return dp[static_cast<size_t>(target)];
}

// ============================================================================
// LEVEL 2 — PHASE 3: EQUAL PARTITION & MINIMUM SUBSET DIFFERENCE
// ============================================================================

// [MEDIUM-2] Equal-Sum Partition (LeetCode 416):
bool canPartitionEqual(const std::vector<int>& nums) {
    int total = std::accumulate(nums.begin(), nums.end(), 0);
    if (total < 0 || total % 2 != 0) return false;
    return canReachTarget(nums, total / 2);
}

// [HARD-1] Minimum Difference Between Two Subset Sums (non-negative ints):
// Find the largest reachable sum `s1 <= total / 2`, then `s2 = total - s1`,
// and `minDiff = s2 - s1 = total - 2 * s1`.
int minSubsetSumDifference(const std::vector<int>& nums) {
    int total = std::accumulate(nums.begin(), nums.end(), 0);
    int half = total / 2;
    std::vector<bool> dp(static_cast<size_t>(half) + 1, false);
    dp[0] = true;

    for (int x : nums) {
        for (int s = half; s >= x; --s) {
            if (dp[static_cast<size_t>(s - x)]) {
                dp[static_cast<size_t>(s)] = true;
            }
        }
    }
    for (int s1 = half; s1 >= 0; --s1) {
        if (dp[static_cast<size_t>(s1)]) {
            return total - 2 * s1;
        }
    }
    return total;
}

// ============================================================================
// LEVEL 2 — PHASE 4: COUNT SUBSETS & TARGET SUM (+/- SIGNS)
// ============================================================================

// [MEDIUM-3] Count how many subsets of non-negative `nums` sum to `target`.
long long countSubsetsWithSum(const std::vector<int>& nums, int target) {
    if (target < 0) return 0;
    std::vector<long long> dp(static_cast<size_t>(target) + 1, 0);
    dp[0] = 1;
    for (int x : nums) {
        if (x < 0 || x > target) continue;
        for (int s = target; s >= x; --s) {
            dp[static_cast<size_t>(s)] += dp[static_cast<size_t>(s - x)];
        }
    }
    return dp[static_cast<size_t>(target)];
}

// [HARD-2] Target Sum (LeetCode 494 — assign `+` or `-` to every element):
// Let `P` = sum of `+` elements, `N` = sum of `-` elements.
//   `P + N = total`  AND  `P - N = target`
//   => `2 * P = total + target`  =>  `P = (total + target) / 2`!
// Reduces directly to `countSubsetsWithSum(nums, P)`!
long long countTargetSumWays(const std::vector<int>& nums, int target) {
    int total = std::accumulate(nums.begin(), nums.end(), 0);
    if (std::abs(target) > total || (total + target) % 2 != 0) return 0;
    return countSubsetsWithSum(nums, (total + target) / 2);
}

// ============================================================================
// LEVEL 2 — PHASE 5: BITSET 64X SPEEDUP & UNBOUNDED FORWARD-LOOP CONTRAST
// ============================================================================

// [HARD-3] Bitset Subset Sum: `dp |= (dp << x)` updates 64 sums per CPU word!
bool canReachTargetBitset(const std::vector<int>& nums, int target) {
    constexpr int MAX_T = 4096;
    assert(target >= 0 && target <= MAX_T);
    std::bitset<MAX_T + 1> dp;
    dp[0] = 1;
    for (int x : nums) {
        if (x >= 0 && x <= target) {
            dp |= (dp << static_cast<size_t>(x));
        }
    }
    return dp.test(static_cast<size_t>(target));
}

// Contrast: Unbounded Coin Change Combinations (each coin usable UNLIMITED times):
// Uses FORWARD loop `s = c .. target` so each coin can be reused!
long long countUnboundedCombinations(const std::vector<int>& coins, int target) {
    if (target < 0) return 0;
    std::vector<long long> dp(static_cast<size_t>(target) + 1, 0);
    dp[0] = 1;
    for (int c : coins) {
        if (c <= 0) continue;
        for (int s = c; s <= target; ++s) {
            dp[static_cast<size_t>(s)] += dp[static_cast<size_t>(s - c)];
        }
    }
    return dp[static_cast<size_t>(target)];
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced Bitset `dp |= (dp << x)` (target=11) ===\n";
    // nums = {3, 5, 6}, target = 11
    //   init:   reachable = {0}
    //   x = 3:  reachable |= {3}       -> {0, 3}
    //   x = 5:  reachable |= {5, 8}    -> {0, 3, 5, 8}
    //   x = 6:  reachable |= {6, 9, 11, 14} -> 11 is REACHABLE!
    std::cout << "  Bitset reach 11 from {3, 5, 6}: "
              << (canReachTargetBitset({3, 5, 6}, 11) ? "true" : "false") << "\n";

    std::cout << "\n=== Phase 6B: Traced Unique Subsets ({10,1,2,7,6,1,5}, t=8) ===\n";
    auto subs = uniqueSubsetsWithSum({10, 1, 2, 7, 6, 1, 5}, 8);
    std::cout << "  Found " << subs.size() << " unique subsets.\n";
}

void runSelfTests() {
    // Phase 1 tests
    auto one = findOneSubsetWithSum({5, 10, 12, 8}, 22);
    assert(std::accumulate(one.begin(), one.end(), 0) == 22);
    assert(uniqueSubsetsWithSum({10, 1, 2, 7, 6, 1, 5}, 8).size() == 4);

    // Phase 2 & 3 tests
    assert(canReachTarget({5, 10, 12, 8}, 22));
    assert(!canReachTarget({5, 10, 12, 8}, 11));
    assert(canPartitionEqual({5, 11, 5, 1}));
    assert(!canPartitionEqual({5, 10, 2}));
    assert(minSubsetSumDifference({1, 6, 11, 5}) == 1); // {1,5,6}=12 vs {11}=11

    // Phase 4 tests
    assert(countSubsetsWithSum({1, 2, 3, 3}, 6) == 3); // {1,2,3(a)}, {1,2,3(b)}, {3,3}
    assert(countTargetSumWays({1, 1, 1, 1, 1}, 3) == 5);

    // Phase 5 tests
    assert(canReachTargetBitset({3, 5, 6}, 11));
    assert(!canReachTargetBitset({3, 5, 6}, 7));
    assert(countUnboundedCombinations({1, 2, 5}, 5) == 4); // 5, 2+2+1, 2+1+1+1, 1*5

    std::cout << "\n[PASS] All E06 subset-sum & partition assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
