// ============================================================================
// D03. Prefix Sums — 1D/2D Range Queries, Pivot, Modulo K & Zero-Sum
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> D Prefix & Suffix
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <numeric>, <unordered_map>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — 1D Prefix Sums, STL partial_sum & Equilibrium/Product Patterns
//     Phase 1: 1-Padded Prefix Array, O(1) Range Sum & std::partial_sum
//     Phase 2: Equilibrium Pivot Index (O(1) Space) & Product Except Self
//
//   LEVEL 2 — Prefix + HashMap, Modulo Arithmetic & 2D Matrix Prefix Sums
//     Phase 3: Longest Zero-Sum Subarray & Longest Equal-0-and-1 Subarray
//     Phase 4: Count Subarrays Divisible by K (Negative-Modulo Safe!)
//     Phase 5: 2D Matrix Prefix Sum (Inclusion-Exclusion O(1) Subgrid Query)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - 1D / 2D Range Sum Query : O(1) after O(N) / O(R*C) build
//   - Zero-Sum / Divisible-K  : O(N) average time, O(N) / O(K) space
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <unordered_map>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: 1-PADDED PREFIX ARRAY & STD::PARTIAL_SUM
// ============================================================================
// Why 1-pad `pref` with `pref[0] = 0`?
//   Without padding, `rangeSum(0, r)` requires an `if (l == 0)` branch.
//   With `pref[i + 1] = pref[i] + a[i]`:
//     `sum(l .. r) = pref[r + 1] - pref[l]` works uniformly for ALL `0 <= l <= r`!

// [SIMPLE-1] Build 1-padded 64-bit prefix sum array.
std::vector<long long> buildPrefix(const std::vector<int>& a) {
    std::vector<long long> pref(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); ++i) {
        pref[i + 1] = pref[i] + a[i];
    }
    return pref;
}

// [SIMPLE-2] O(1) inclusive range sum `[l .. r]` (0-indexed).
long long rangeSum(const std::vector<long long>& pref, size_t l, size_t r) {
    assert(l <= r && r + 1 < pref.size());
    return pref[r + 1] - pref[l];
}

// [SIMPLE-3] Using STL `<numeric>` `std::partial_sum` (unpadded, in-place or out):
std::vector<long long> buildPrefixStl(const std::vector<int>& a) {
    std::vector<long long> pref(a.size() + 1, 0);
    std::partial_sum(a.begin(), a.end(), pref.begin() + 1,
                     [](long long acc, int x) { return acc + x; });
    return pref;
}

// ============================================================================
// LEVEL 1 — PHASE 2: EQUILIBRIUM PIVOT & PRODUCT EXCEPT SELF (MEDIUM)
// ============================================================================

// [MEDIUM-1] Find the leftmost index `i` where `sum(0..i-1) == sum(i+1..n-1)`
// in O(N) time and O(1) extra space (returns -1 if none).
int findPivotIndex(const std::vector<int>& nums) {
    long long total = std::accumulate(nums.begin(), nums.end(), 0LL);
    long long leftSum = 0;
    for (size_t i = 0; i < nums.size(); ++i) {
        long long rightSum = total - leftSum - nums[i];
        if (leftSum == rightSum) return static_cast<int>(i);
        leftSum += nums[i];
    }
    return -1;
}

// [MEDIUM-2] Product of Array Except Self without division (LeetCode 238):
//   Pass 1 (left-to-right): `out[i]` = product of `nums[0 .. i - 1]`.
//   Pass 2 (right-to-left): multiply `out[i]` by running suffix product of
//                           `nums[i + 1 .. n - 1]`.
// Complexity: O(N) time, O(1) extra space beyond output.
std::vector<long long> productExceptSelf(const std::vector<int>& nums) {
    const size_t n = nums.size();
    std::vector<long long> out(n, 1);

    long long prefix = 1;
    for (size_t i = 0; i < n; ++i) {
        out[i] = prefix;
        prefix *= nums[i];
    }

    long long suffix = 1;
    for (size_t i = n; i > 0; --i) {
        out[i - 1] *= suffix;
        suffix *= nums[i - 1];
    }
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 3: ZERO-SUM & EQUAL-0-AND-1 SUBARRAYS
// ============================================================================

// [HARD-1] Longest contiguous subarray with sum == 0:
// Key insight: If `pref[i] == pref[j]` (with `j < i`), then the subarray
// `(j + 1 .. i)` has sum `pref[i] - pref[j] == 0`!
// Storing ONLY the FIRST index where each prefix sum appears maximizes `i - j`.
// CRITICAL: Seed `firstSeen[0] = -1` so prefixes starting at index 0 are handled!
int longestZeroSumSubarray(const std::vector<int>& deltas) {
    std::unordered_map<long long, int> firstSeen;
    firstSeen.reserve(deltas.size() + 1);
    firstSeen[0] = -1;

    long long pref = 0;
    int bestLen = 0;
    for (int i = 0; i < static_cast<int>(deltas.size()); ++i) {
        pref += deltas[static_cast<size_t>(i)];
        if (auto it = firstSeen.find(pref); it != firstSeen.end()) {
            bestLen = std::max(bestLen, i - it->second);
        } else {
            firstSeen[pref] = i;
        }
    }
    return bestLen;
}

// [HARD-2] Longest contiguous subarray with EQUAL number of 0s and 1s:
// Treat `0` as `-1` and `1` as `+1` -> reduces directly to `longestZeroSum`!
int longestEqualZerosAndOnes(const std::vector<int>& bits) {
    std::unordered_map<int, int> firstSeen;
    firstSeen.reserve(bits.size() + 1);
    firstSeen[0] = -1;

    int balance = 0;
    int bestLen = 0;
    for (int i = 0; i < static_cast<int>(bits.size()); ++i) {
        balance += (bits[static_cast<size_t>(i)] == 1 ? 1 : -1);
        if (auto it = firstSeen.find(balance); it != firstSeen.end()) {
            bestLen = std::max(bestLen, i - it->second);
        } else {
            firstSeen[balance] = i;
        }
    }
    return bestLen;
}

// ============================================================================
// LEVEL 2 — PHASE 4: SUBARRAYS DIVISIBLE BY K (MODULO PREFIX)
// ============================================================================
// `(pref[i] - pref[j]) % k == 0`  <=>  `pref[i] mod k == pref[j] mod k`.
// C++ PITFALL: `%` in C++ keeps the sign of the dividend (`-1 % 5 == -1`, NOT 4!).
// Always normalize negative remainders via `((rem % k) + k) % k`!
// Complexity: O(N) time, O(K) space (uses a flat `std::vector<int>(k)`!).

int countSubarraysDivisibleByK(const std::vector<int>& nums, int k) {
    assert(k > 0);
    std::vector<int> modFreq(static_cast<size_t>(k), 0);
    modFreq[0] = 1; // Empty prefix has remainder 0

    long long pref = 0;
    int count = 0;
    for (int x : nums) {
        pref += x;
        int rem = static_cast<int>(((pref % k) + k) % k);
        count += modFreq[static_cast<size_t>(rem)];
        ++modFreq[static_cast<size_t>(rem)];
    }
    return count;
}

// ============================================================================
// LEVEL 2 — PHASE 5: 2D MATRIX PREFIX SUM (O(1) SUBGRID QUERIES)
// ============================================================================
// 1-padded 2D prefix table `P` of size `(R + 1) x (C + 1)`:
//   Build: P[r+1][c+1] = grid[r][c] + P[r][c+1] + P[r+1][c] - P[r][c]
//   Query inclusive submatrix `(r1, c1) .. (r2, c2)` in O(1):
//          P[r2+1][c2+1] - P[r1][c2+1] - P[r2+1][c1] + P[r1][c1]

class PrefixMatrix2D {
public:
    explicit PrefixMatrix2D(const std::vector<std::vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return;
        rows_ = grid.size();
        cols_ = grid[0].size();
        pref_.assign(rows_ + 1, std::vector<long long>(cols_ + 1, 0));

        for (size_t r = 0; r < rows_; ++r) {
            for (size_t c = 0; c < cols_; ++c) {
                pref_[r + 1][c + 1] =
                    grid[r][c] + pref_[r][c + 1] + pref_[r + 1][c] - pref_[r][c];
            }
        }
    }

    long long query(size_t r1, size_t c1, size_t r2, size_t c2) const {
        assert(r1 <= r2 && r2 < rows_ && c1 <= c2 && c2 < cols_);
        return pref_[r2 + 1][c2 + 1] - pref_[r1][c2 + 1] -
               pref_[r2 + 1][c1] + pref_[r1][c1];
    }

private:
    size_t rows_ = 0;
    size_t cols_ = 0;
    std::vector<std::vector<long long>> pref_;
};

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `longestZeroSumSubarray` ===\n";
    // Input: {3, -2, -1, 4, -4, 2}
    // Init: firstSeen = {0: -1}, pref = 0
    //   i=0 (+3): pref=3  -> firstSeen[3] = 0
    //   i=1 (-2): pref=1  -> firstSeen[1] = 1
    //   i=2 (-1): pref=0  -> HIT! 0 at -1 -> len = 2 - (-1) = 3  ([3,-2,-1])
    //   i=3 (+4): pref=4  -> firstSeen[4] = 3
    //   i=4 (-4): pref=0  -> HIT! 0 at -1 -> len = 4 - (-1) = 5  ([3,-2,-1,4,-4])
    //   i=5 (+2): pref=2  -> firstSeen[2] = 5
    // Max length = 5!
    std::cout << "  Longest zero-sum length = "
              << longestZeroSumSubarray({3, -2, -1, 4, -4, 2}) << "\n";

    std::cout << "\n=== Phase 6B: Traced 2D Prefix Matrix ===\n";
    // Grid:
    //   [1, 2, 3]
    //   [4, 5, 6]
    //   [7, 8, 9]
    // Subgrid (1,1)..(2,2) = 5 + 6 + 8 + 9 = 28
    PrefixMatrix2D pm({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}});
    std::cout << "  Subgrid (1,1)..(2,2) sum = " << pm.query(1, 1, 2, 2) << "\n";
}

void runSelfTests() {
    // Phase 1 tests
    auto p = buildPrefix({10, 20, 30, 40});
    assert(p == buildPrefixStl({10, 20, 30, 40}));
    assert(rangeSum(p, 1, 3) == 90);
    assert(rangeSum(p, 0, 0) == 10);

    // Phase 2 tests
    assert(findPivotIndex({1, 7, 3, 6, 5, 6}) == 3);
    assert(findPivotIndex({1, 2, 3}) == -1);
    assert((productExceptSelf({1, 2, 3, 4}) == std::vector<long long>{24, 12, 8, 6}));

    // Phase 3 tests
    assert(longestZeroSumSubarray({3, -2, -1, 4, -4, 2}) == 5);
    assert(longestEqualZerosAndOnes({0, 1, 0, 0, 1, 1, 0}) == 6);

    // Phase 4 tests
    assert(countSubarraysDivisibleByK({4, 5, 0, -2, -3, 1}, 5) == 7);

    // Phase 5 tests
    PrefixMatrix2D pm({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}});
    assert(pm.query(1, 1, 2, 2) == 28);
    assert(pm.query(0, 0, 2, 2) == 45);
    assert(pm.query(0, 1, 1, 2) == 16); // 2+3+5+6

    std::cout << "\n[PASS] All D03 prefix-sum assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
