/*
 * ============================================================================
 * G10. Bitmask Subset Enumeration (General C++17 Deep Dive)
 * ============================================================================
 *
 * Overview:
 *   An N-element set has 2^N subsets, each uniquely represented by an N-bit
 *   integer `mask` in [0, (1 << N) - 1], where bit `i` is 1 iff element `i` is
 *   included. Bitmask subset enumeration is a foundational technique for
 *   exhaustive search, subset-sum DP, submask partitioning, Meet-in-the-Middle,
 *   and Sum Over Subsets (SOS) DP.
 *
 * Structure (2 Levels / 6 Phases):
 *   Level 1 — Core Power-Set & O(2^N) DP Enumeration
 *     Phase 1: Naive O(N * 2^N) power-set enumeration & capacity filtering
 *     Phase 2: O(2^N) subset-sum DP via least-significant set bit (mask & -mask)
 *   Level 2 — Advanced Submask, Meet-in-the-Middle & SOS DP Patterns
 *     Phase 3: Submask enumeration: `sub = (sub - 1) & mask` in O(3^N) total
 *     Phase 4: Meet-in-the-Middle (MITM) for N <= 40 in O(2^(N/2) * N)
 *     Phase 5: Sum Over Subsets (SOS) DP in O(N * 2^N)
 *     Phase 6: Step-by-step traced examples & <cassert> self-test suite
 *
 * Complexity Summary:
 *   - Naive power-set check : Time O(N * 2^N), Space O(1) auxiliary
 *   - LSB DP subset sums    : Time O(2^N),     Space O(2^N)
 *   - All submasks of all   : Time O(3^N),     Space O(1) auxiliary
 *   - Meet-in-the-Middle    : Time O(N * 2^(N/2)), Space O(2^(N/2))
 *   - SOS DP                : Time O(N * 2^N), Space O(2^N)
 * ============================================================================
 */

#include <algorithm>
#include <bitset>
#include <cassert>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {

// Helper: count trailing zeros for a positive 32-bit unsigned integer (0..31).
// Avoids compiler-specific intrinsics so the code stays 100% portable C++17.
int countTrailingZeros32(std::uint32_t x) {
    assert(x != 0U);
    int tz = 0;
    while ((x & 1U) == 0U) {
        x >>= 1U;
        ++tz;
    }
    return tz;
}

// Helper: format an N-bit mask as a binary string of width N (MSB -> LSB).
std::string formatMask(int mask, int n) {
    std::string bits;
    bits.reserve(static_cast<std::size_t>(n));
    for (int i = n - 1; i >= 0; --i) {
        bits.push_back(((mask >> i) & 1) ? '1' : '0');
    }
    return bits;
}

// ============================================================================
// LEVEL 1, PHASE 1: Naive Power-Set Enumeration — O(N * 2^N)
// ============================================================================
// Counts non-empty subsets of `weights` whose sum is <= `limit`.
// For each mask in [1, (1 << n) - 1], we scan all n bits to accumulate sum.
int countValidNonEmptySubsetsNaive(const std::vector<int>& weights, int limit) {
    const int n = static_cast<int>(weights.size());
    assert(n >= 0 && n <= 25);

    const int totalMasks = 1 << n;
    int validCount = 0;

    for (int mask = 1; mask < totalMasks; ++mask) {
        long long sum = 0;
        for (int i = 0; i < n; ++i) {
            if ((mask & (1 << i)) != 0) {
                sum += weights[static_cast<std::size_t>(i)];
            }
        }
        if (sum <= limit) {
            ++validCount;
        }
    }
    return validCount;
}

// ============================================================================
// LEVEL 1, PHASE 2: O(2^N) Subset-Sum DP via Least-Significant Bit
// ============================================================================
// Eliminates the inner O(N) loop by reusing the sum of (mask ^ lsb):
//   lsb = mask & -mask   (isolates the lowest set bit)
//   idx = ctz(lsb)       (index of that bit)
//   dp[mask] = dp[mask ^ lsb] + weights[idx]
// Time: O(2^N), Space: O(2^N).
std::vector<long long> computeAllSubsetSumsDP(const std::vector<int>& weights) {
    const int n = static_cast<int>(weights.size());
    assert(n >= 0 && n <= 22);

    const int totalMasks = 1 << n;
    std::vector<long long> dp(static_cast<std::size_t>(totalMasks), 0LL);

    for (int mask = 1; mask < totalMasks; ++mask) {
        const int lsb = mask & -mask;
        const int idx = countTrailingZeros32(static_cast<std::uint32_t>(lsb));
        dp[static_cast<std::size_t>(mask)] =
            dp[static_cast<std::size_t>(mask ^ lsb)] + weights[static_cast<std::size_t>(idx)];
    }
    return dp;
}

int countValidNonEmptySubsetsDP(const std::vector<int>& weights, int limit) {
    const std::vector<long long> sums = computeAllSubsetSumsDP(weights);
    int validCount = 0;
    for (std::size_t mask = 1; mask < sums.size(); ++mask) {
        if (sums[mask] <= limit) {
            ++validCount;
        }
    }
    return validCount;
}

// ============================================================================
// LEVEL 2, PHASE 3: Submask Enumeration — `sub = (sub - 1) & mask`
// ============================================================================
// Enumerates all non-empty submasks of `mask` in strictly decreasing order.
// Why does `(sub - 1) & mask` work?
//   Subtracting 1 from `sub` flips its lowest set bit to 0 and turns all
//   lower bits to 1. Bitwise-ANDing with `mask` clears any 1-bits that are
//   not present in `mask`, jumping directly to the next smaller valid submask.
// Iterating this over all 2^N masks takes Sum_{k=0..N} C(N, k) * 2^k = 3^N steps.
std::vector<int> enumerateNonEmptySubmasks(int mask) {
    std::vector<int> submasks;
    for (int sub = mask; sub > 0; sub = (sub - 1) & mask) {
        submasks.push_back(sub);
    }
    return submasks;
}

// Example application: Minimum number of groups (bins) of capacity `cap`
// needed to partition all items in `weights` (bin-packing via submask DP).
// State: dp[mask] = minimum bins to cover `mask` (or INF if unreachable).
int minBinsToPack(const std::vector<int>& weights, int cap) {
    const int n = static_cast<int>(weights.size());
    assert(n >= 0 && n <= 16);

    const std::vector<long long> subSum = computeAllSubsetSumsDP(weights);
    const int fullMask = (1 << n) - 1;
    const int INF = n + 1;

    std::vector<int> dp(static_cast<std::size_t>(fullMask + 1), INF);
    dp[0] = 0;

    for (int mask = 1; mask <= fullMask; ++mask) {
        for (int sub = mask; sub > 0; sub = (sub - 1) & mask) {
            if (subSum[static_cast<std::size_t>(sub)] <= cap) {
                const int prev = dp[static_cast<std::size_t>(mask ^ sub)];
                if (prev + 1 < dp[static_cast<std::size_t>(mask)]) {
                    dp[static_cast<std::size_t>(mask)] = prev + 1;
                }
            }
        }
    }
    return dp[static_cast<std::size_t>(fullMask)];
}

// ============================================================================
// LEVEL 2, PHASE 4: Meet-in-the-Middle (MITM) for Larger N (e.g., N <= 40)
// ============================================================================
// Splits `weights` into left half [0, mid) and right half [mid, n).
// Enumerates all subset sums of both halves (2^(N/2) each), sorts the right
// half's sums, and for each left sum `sL` counts how many right sums `sR`
// satisfy `sL + sR <= limit` using `std::upper_bound`.
// Subtracts 1 at the end to exclude the empty subset (0 + 0 <= limit when limit >= 0).
long long countValidNonEmptySubsetsMITM(const std::vector<int>& weights, long long limit) {
    const int n = static_cast<int>(weights.size());
    assert(n >= 0 && n <= 40);

    const int mid = n / 2;

    std::vector<int> leftWeights(weights.begin(), weights.begin() + mid);
    std::vector<int> rightWeights(weights.begin() + mid, weights.end());

    std::vector<long long> leftSums = computeAllSubsetSumsDP(leftWeights);
    std::vector<long long> rightSums = computeAllSubsetSumsDP(rightWeights);

    std::sort(rightSums.begin(), rightSums.end());

    long long totalValidIncludingEmpty = 0;
    for (long long sL : leftSums) {
        if (sL > limit) {
            continue;
        }
        const long long remain = limit - sL;
        auto it = std::upper_bound(rightSums.begin(), rightSums.end(), remain);
        totalValidIncludingEmpty += static_cast<long long>(it - rightSums.begin());
    }

    // Empty subset has sum 0; exclude it if 0 <= limit.
    if (limit >= 0) {
        --totalValidIncludingEmpty;
    }
    return totalValidIncludingEmpty;
}

// ============================================================================
// LEVEL 2, PHASE 5: Sum Over Subsets (SOS) DP — O(N * 2^N)
// ============================================================================
// Given array `A` of size 2^N, computes for every `mask`:
//   F[mask] = Sum_{sub : (sub & mask) == sub} A[sub]
// Instead of iterating submasks in O(3^N), we iterate over each bit i = 0..N-1
// and propagate contributions from `mask ^ (1 << i)` into `mask` when bit i is 1.
std::vector<long long> sumOverSubsetsDP(int n, const std::vector<long long>& a) {
    assert(n >= 0 && n <= 20);
    const std::size_t size = static_cast<std::size_t>(1) << n;
    assert(a.size() == size);

    std::vector<long long> f = a;
    for (int i = 0; i < n; ++i) {
        const int bit = 1 << i;
        for (std::size_t mask = 0; mask < size; ++mask) {
            if ((mask & static_cast<std::size_t>(bit)) != 0U) {
                f[mask] += f[mask ^ static_cast<std::size_t>(bit)];
            }
        }
    }
    return f;
}

// ============================================================================
// LEVEL 2, PHASE 6: Traced Examples & <cassert> Self-Test Suite
// ============================================================================
void runTracedExamples() {
    std::cout << "=== TRACE 1: Power-Set & Subset-Sum DP (weights = {5, 10, 15}, limit = 15) ===\n";
    const std::vector<int> weights = {5, 10, 15};
    const int n = static_cast<int>(weights.size());
    const int limit = 15;
    const std::vector<long long> dpSums = computeAllSubsetSumsDP(weights);

    for (int mask = 0; mask < (1 << n); ++mask) {
        const long long s = dpSums[static_cast<std::size_t>(mask)];
        std::cout << "  mask=" << mask << " (" << formatMask(mask, n) << ")"
                  << "  sum=" << std::setw(2) << s
                  << "  " << (mask == 0 ? "[empty]" : (s <= limit ? "[VALID <= 15]" : "[exceeds]"))
                  << "\n";
    }
    std::cout << "  -> Valid non-empty subsets: " << countValidNonEmptySubsetsDP(weights, limit) << "\n\n";

    std::cout << "=== TRACE 2: Submask Enumeration for mask = 0b1011 (11) ===\n";
    const int sampleMask = 0b1011;
    const std::vector<int> subs = enumerateNonEmptySubmasks(sampleMask);
    for (int sub : subs) {
        std::cout << "  sub=" << std::setw(2) << sub << " (" << formatMask(sub, 4) << ")\n";
    }
    std::cout << "  -> Total non-empty submasks of 0b1011: " << subs.size() << " (2^3 - 1 = 7)\n\n";

    std::cout << "=== TRACE 3: Meet-in-the-Middle (weights = {4, 7, 2, 9, 5}, limit = 11) ===\n";
    const std::vector<int> mitmWeights = {4, 7, 2, 9, 5};
    std::cout << "  Split into Left={4, 7} and Right={2, 9, 5}\n";
    std::cout << "  Valid non-empty subsets <= 11: "
              << countValidNonEmptySubsetsMITM(mitmWeights, 11) << "\n\n";

    std::cout << "=== TRACE 4: SOS DP for N = 2, A = {1, 2, 3, 4} ===\n";
    const std::vector<long long> a = {1, 2, 3, 4};
    const std::vector<long long> sos = sumOverSubsetsDP(2, a);
    for (int mask = 0; mask < 4; ++mask) {
        std::cout << "  F[" << formatMask(mask, 2) << "] = " << sos[static_cast<std::size_t>(mask)] << "\n";
    }
    std::cout << "\n";
}

void runSelfTests() {
    // Test 1: Naive vs DP on {5, 10, 15} with limit = 15
    // Non-empty valid subsets: {5}, {10}, {5,10}, {15} => 4
    const std::vector<int> w1 = {5, 10, 15};
    assert(countValidNonEmptySubsetsNaive(w1, 15) == 4);
    assert(countValidNonEmptySubsetsDP(w1, 15) == 4);
    assert(countValidNonEmptySubsetsMITM(w1, 15) == 4);

    // Test 2: Edge cases (empty vector, limit = 0, negative limit)
    const std::vector<int> emptyVec;
    assert(countValidNonEmptySubsetsNaive(emptyVec, 10) == 0);
    assert(countValidNonEmptySubsetsDP(emptyVec, 10) == 0);
    assert(countValidNonEmptySubsetsMITM(emptyVec, 10) == 0);
    assert(countValidNonEmptySubsetsMITM(w1, 0) == 0);
    assert(countValidNonEmptySubsetsMITM(w1, -5) == 0);

    // Test 3: Naive vs DP vs MITM agreement on a larger mixed dataset
    const std::vector<int> w2 = {3, 8, 1, 6, 12, 4, 7, 2};
    for (int lim : {0, 5, 10, 18, 50}) {
        const int expected = countValidNonEmptySubsetsNaive(w2, lim);
        assert(countValidNonEmptySubsetsDP(w2, lim) == expected);
        assert(countValidNonEmptySubsetsMITM(w2, lim) == expected);
    }

    // Test 4: Submask enumeration
    // mask = 0b1011 has 3 set bits => 2^3 - 1 = 7 non-empty submasks
    const std::vector<int> subs = enumerateNonEmptySubmasks(0b1011);
    const std::vector<int> expectedSubs = {0b1011, 0b1010, 0b1001, 0b1000, 0b0011, 0b0010, 0b0001};
    assert(subs == expectedSubs);
    assert(enumerateNonEmptySubmasks(0).empty());

    // Test 5: Bin-packing via submask DP
    // weights = {4, 8, 1, 4, 2, 1}, cap = 10 -> {8,2} (10) + {4,4,1,1} (10) => 2 bins
    assert(minBinsToPack({4, 8, 1, 4, 2, 1}, 10) == 2);
    assert(minBinsToPack({5, 5, 5}, 5) == 3);

    // Test 6: SOS DP vs brute-force submask summation
    const int sosN = 4;
    const std::vector<long long> arr = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7, 9, 3};
    const std::vector<long long> sosResult = sumOverSubsetsDP(sosN, arr);
    for (int mask = 0; mask < (1 << sosN); ++mask) {
        long long brute = arr[0];  // sub = 0 is always a subset
        for (int sub : enumerateNonEmptySubmasks(mask)) {
            brute += arr[static_cast<std::size_t>(sub)];
        }
        assert(sosResult[static_cast<std::size_t>(mask)] == brute);
    }
}

}  // namespace

int main() {
    runSelfTests();
    runTracedExamples();
    std::cout << "All G10 bitmask subset enumeration self-tests passed.\n";
    return 0;
}
