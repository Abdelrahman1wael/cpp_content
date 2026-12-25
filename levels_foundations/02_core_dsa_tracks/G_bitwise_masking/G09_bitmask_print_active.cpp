// ============================================================================
// G09. Bitmask Iteration — Decoding, Sparse CTZ, Gosper's Hack & TSP DP
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> G Bitwise Masking
// Standard: C++17 (<algorithm>, <bitset>, <cassert>, <cstddef>, <cstdint>, <iostream>, <limits>, <string>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Dense vs Sparse Bitmask Decoding
//     Phase 1: Dense O(B) Label Decoding & Name-to-Mask Encoding
//     Phase 2: Sparse O(popcount) Iteration via `lowestSetBit` + `ctz`
//
//   LEVEL 2 — Combinatorial Bitmasks, Gosper's Hack & TSP Bitmask DP
//     Phase 3: Iterative Power Set (`0 .. (1 << N) - 1`, Zero Recursion)
//     Phase 4: Gosper's Hack — Enumerate All K-Bit Masks in O(C(N, K))
//     Phase 5: Traveling Salesperson (Hamiltonian) Bitmask DP (`dp[mask][u]`)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Sparse set-bit scan  : O(popcount(mask))
//   - Gosper's K-subset    : O(C(N, K))
//   - TSP Bitmask DP       : O(N^2 * 2^N)
// ============================================================================

#include <algorithm>
#include <bitset>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: DENSE DECODING VS SPARSE CTZ ITERATION
// ============================================================================

// [SIMPLE-1] Dense O(B) decoding of active bit positions into human-readable names.
std::vector<std::string> decodeActiveLabels(uint32_t mask,
                                            const std::vector<std::string>& names) {
    std::vector<std::string> active;
    for (size_t i = 0; i < names.size() && i < 32; ++i) {
        if ((mask & (uint32_t{1} << i)) != 0U) {
            active.push_back(names[i]);
        }
    }
    return active;
}

// Portable Count Trailing Zeros (index of lowest set bit, 0..31) for x > 0.
int countTrailingZeros32(uint32_t x) {
    assert(x != 0U);
#if defined(__GNUC__) || defined(__clang__)
    return __builtin_ctz(x);
#else
    int pos = 0;
    while ((x & 1U) == 0U) {
        x >>= 1;
        ++pos;
    }
    return pos;
#endif
}

// [MEDIUM-1] Sparse Set-Bit Extraction in O(popcount(mask)):
// Skips all 0-bits completely! On a 32-bit mask with 2 set bits, runs 2 steps.
std::vector<int> extractSetBitIndices(uint32_t mask) {
    std::vector<int> indices;
    while (mask != 0U) {
        uint32_t lsb = mask & (~mask + 1U);
        indices.push_back(countTrailingZeros32(lsb));
        mask &= (mask - 1U); // Clear lowest set bit
    }
    return indices;
}

// ============================================================================
// LEVEL 2 — PHASE 3: ITERATIVE POWER SET (ZERO RECURSION)
// ============================================================================

// [SIMPLE-2] Generate all 2^N subsets of `nums` (`N <= 20`) iteratively.
std::vector<std::vector<int>> powerSetIterative(const std::vector<int>& nums) {
    assert(nums.size() <= 20);
    const size_t n = nums.size();
    const uint32_t total = uint32_t{1} << n;
    std::vector<std::vector<int>> result;
    result.reserve(total);

    for (uint32_t mask = 0; mask < total; ++mask) {
        std::vector<int> subset;
        for (uint32_t m = mask; m != 0U; m &= (m - 1U)) {
            int idx = countTrailingZeros32(m & (~m + 1U));
            subset.push_back(nums[static_cast<size_t>(idx)]);
        }
        result.push_back(std::move(subset));
    }
    return result;
}

// ============================================================================
// LEVEL 2 — PHASE 4: GOSPER'S HACK (ALL K-BIT SUBSETS IN O(C(N, K)))
// ============================================================================
// Given an integer `x` with `k` set bits (`k >= 1`), Gosper's Hack computes
// the NEXT larger integer with the EXACT SAME number of `k` set bits in O(1)!
//   1. `c = x & -x`             (rightmost set bit)
//   2. `r = x + c`              (carries across the rightmost contiguous 1-run)
//   3. `next = (((r ^ x) >> 2) / c) | r`  (packs remaining 1s at the LSB!)

uint32_t gosperNextKBitMask(uint32_t x) {
    uint32_t c = x & (~x + 1U);
    uint32_t r = x + c;
    return (((r ^ x) >> 2) / c) | r;
}

std::vector<uint32_t> allKBitMasks(int n, int k) {
    assert(n >= 0 && n <= 30 && k >= 0 && k <= n);
    if (k == 0) return {0U};
    std::vector<uint32_t> masks;
    uint32_t limit = uint32_t{1} << n;
    for (uint32_t cur = (uint32_t{1} << k) - 1U; cur < limit;
         cur = gosperNextKBitMask(cur)) {
        masks.push_back(cur);
    }
    return masks;
}

// ============================================================================
// LEVEL 2 — PHASE 5: TRAVELING SALESPERSON BITMASK DP (O(N^2 * 2^N))
// ============================================================================
// Given `N <= 15` cities with `dist[u][v]`, find the minimum-cost tour starting
// at city `0`, visiting EVERY city exactly once, and returning to `0`.
//   `dp[mask][u]` = min cost to visit set `mask` ending at `u`.

int minTspTourCost(const std::vector<std::vector<int>>& dist) {
    const int n = static_cast<int>(dist.size());
    assert(n >= 1 && n <= 15);
    const uint32_t fullMask = (uint32_t{1} << n) - 1U;
    const int INF = std::numeric_limits<int>::max() / 4;

    std::vector<std::vector<int>> dp(
        static_cast<size_t>(fullMask) + 1,
        std::vector<int>(static_cast<size_t>(n), INF));
    dp[1][0] = 0; // Start at city 0 with mask = 0b...001

    for (uint32_t mask = 1; mask <= fullMask; ++mask) {
        for (int u = 0; u < n; ++u) {
            if ((mask & (uint32_t{1} << u)) == 0U ||
                dp[mask][static_cast<size_t>(u)] == INF) {
                continue;
            }
            uint32_t unvisited = fullMask ^ mask;
            for (uint32_t rem = unvisited; rem != 0U; rem &= (rem - 1U)) {
                int v = countTrailingZeros32(rem & (~rem + 1U));
                uint32_t nxt = mask | (uint32_t{1} << v);
                dp[nxt][static_cast<size_t>(v)] = std::min(
                    dp[nxt][static_cast<size_t>(v)],
                    dp[mask][static_cast<size_t>(u)] +
                        dist[static_cast<size_t>(u)][static_cast<size_t>(v)]);
            }
        }
    }

    int best = INF;
    for (int u = 0; u < n; ++u) {
        best = std::min(best, dp[fullMask][static_cast<size_t>(u)] +
                                  dist[static_cast<size_t>(u)][0]);
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced Sparse Set-Bit Extraction ===\n";
    const std::vector<std::string> names = {
        "LargeButtons", "AudioGuide", "ReducedAnim", "AltInput", "AutoDiff"
    };
    uint32_t mask = (1U << 0) | (1U << 2) | (1U << 4);
    auto labels = decodeActiveLabels(mask, names);
    std::cout << "  Active labels: ";
    for (const auto& s : labels) std::cout << s << " ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced Gosper's Hack C(4, 2) ===\n";
    //   0011 (3) -> 0101 (5) -> 0110 (6) -> 1001 (9) -> 1010 (10) -> 1100 (12)
    auto kMasks = allKBitMasks(4, 2);
    std::cout << "  C(4, 2) masks: ";
    for (uint32_t m : kMasks) std::cout << std::bitset<4>(m) << " ";
    std::cout << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    const std::vector<std::string> names = {"A", "B", "C", "D", "E"};
    assert((decodeActiveLabels(0b10101U, names) ==
            std::vector<std::string>{"A", "C", "E"}));
    assert((extractSetBitIndices(0b10101U) == std::vector<int>{0, 2, 4}));
    assert(extractSetBitIndices(0U).empty());

    // Phase 3 tests: Iterative power set
    assert(powerSetIterative({10, 20, 30}).size() == 8);

    // Phase 4 tests: Gosper's Hack
    assert((allKBitMasks(4, 2) ==
            std::vector<uint32_t>{0b0011, 0b0101, 0b0110, 0b1001, 0b1010, 0b1100}));
    assert(allKBitMasks(5, 3).size() == 10);

    // Phase 5 tests: TSP Bitmask DP (4-city symmetric tour)
    std::vector<std::vector<int>> dist = {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    };
    assert(minTspTourCost(dist) == 80); // 0 -> 1 -> 3 -> 2 -> 0 = 10+25+30+15 = 80

    std::cout << "\n[PASS] All G09 bitmask-iteration & DP assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
