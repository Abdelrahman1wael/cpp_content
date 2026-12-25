// ============================================================================
// G02. Bitwise OR (`|`) — Bit-Smearing, Min Flips, Subarray ORs & Max-OR
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> G Bitwise Masking
// Standard: C++17 (<algorithm>, <array>, <bitset>, <cassert>, <cstddef>, <cstdint>, <iostream>, <unordered_set>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Bitwise OR Mechanics, Range Masks & Bit-Smearing
//     Phase 1: Idempotency, Monotonicity & Building Contiguous Bit Ranges [L..R]
//     Phase 2: O(1) Bit-Smearing (`nextPowerOfTwo` via `|= >> 1, 2, 4, 8, 16`)
//
//   LEVEL 2 — Classic Bitwise-OR Algorithms
//     Phase 3: Minimum Bit Flips to Make `a | b == c` (O(31) = O(1))
//     Phase 4: Distinct Bitwise ORs of All Subarrays (O(30 * N) Property!)
//     Phase 5: Count Max-OR Subsets & Shortest Subarray With OR >= K
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Bit-smearing / Min Flips : O(1)
//   - Subarray ORs / OR >= K   : O(30 * N) = O(N) time
// ============================================================================

#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <unordered_set>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: RANGE MASKS & O(1) BIT-SMEARING
// ============================================================================
// Key Algebraic Properties of Bitwise OR (`|`):
//   1. Identity   : `x | 0 == x`
//   2. Idempotent : `x | x == x`
//   3. Monotonic  : `a | b` can ONLY turn 0-bits into 1-bits (never turns 1 -> 0!).
//                   Thus `popcount(a | b) >= max(popcount(a), popcount(b))`.

// [SIMPLE-1] Build a bitmask with bits `[lo .. hi]` (0 <= lo <= hi < 32) set to 1.
constexpr uint32_t bitRangeMask(int lo, int hi) {
    assert(lo >= 0 && lo <= hi && hi < 32);
    uint32_t widthMask = (hi - lo + 1 == 32)
                             ? 0xFFFFFFFFU
                             : ((uint32_t{1} << (hi - lo + 1)) - 1U);
    return widthMask << lo;
}

// [MEDIUM-1] Next Power of Two >= `n` in O(1) using Bit-Smearing:
//   Subtract 1 (so exact powers of 2 don't jump to 2*n), then smear the highest
//   1-bit across all lower positions via `|= (n >> 1), (n >> 2), ..., (n >> 16)`,
//   finally add 1!
constexpr uint32_t nextPowerOfTwo(uint32_t n) {
    if (n <= 1) return 1;
    --n;
    n |= (n >> 1);
    n |= (n >> 2);
    n |= (n >> 4);
    n |= (n >> 8);
    n |= (n >> 16);
    return n + 1U;
}

// ============================================================================
// LEVEL 2 — PHASE 3: MINIMUM FLIPS TO MAKE `a | b == c` (LEETCODE 1318)
// ============================================================================
// Inspect each bit `i in [0 .. 30]`:
//   - If `c_i == 1`: we need `(a_i | b_i) == 1`. Only fails when BOTH `a_i == 0`
//     and `b_i == 0` -> cost = 1 flip.
//   - If `c_i == 0`: we need BOTH `a_i == 0` and `b_i == 0` -> cost = `a_i + b_i`.

int minFlipsOrEquals(uint32_t a, uint32_t b, uint32_t c) {
    int flips = 0;
    for (int bit = 0; bit < 31; ++bit) {
        uint32_t ai = (a >> bit) & 1U;
        uint32_t bi = (b >> bit) & 1U;
        uint32_t ci = (c >> bit) & 1U;
        if (ci == 1U) {
            if ((ai | bi) == 0U) ++flips;
        } else {
            flips += static_cast<int>(ai + bi);
        }
    }
    return flips;
}

// ============================================================================
// LEVEL 2 — PHASE 4: DISTINCT BITWISE ORS OF ALL SUBARRAYS (LEETCODE 898)
// ============================================================================
// Why is the number of distinct ORs ending at index `r` AT MOST 31?
//   As you extend a subarray leftward from `r` down to `0`, the running OR can
//   only GAIN new 1-bits (monotonic!). Since a 32-bit non-negative int has at
//   most 31 bits, the running OR can change at most 31 times!
//   Therefore maintaining `cur = { x | nums[r] for x in prev } U { nums[r] }`
//   runs in O(31 * N) = O(N) time instead of O(N^2)!

size_t countDistinctSubarrayOrs(const std::vector<int>& nums) {
    std::unordered_set<int> allOrs;
    std::unordered_set<int> prev;

    for (int x : nums) {
        std::unordered_set<int> cur;
        cur.insert(x);
        for (int p : prev) {
            cur.insert(p | x);
        }
        for (int v : cur) {
            allOrs.insert(v);
        }
        prev = std::move(cur);
    }
    return allOrs.size();
}

// ============================================================================
// LEVEL 2 — PHASE 5: COUNT MAX-OR SUBSETS & SHORTEST SUBARRAY OR >= K
// ============================================================================

// [MEDIUM-2] Count subsets of `nums` whose bitwise OR equals the maximum
// possible bitwise OR (LeetCode 2044):
// Note: The maximum possible OR of ANY subset is simply the OR of ALL elements!
int countMaxOrHelper(const std::vector<int>& nums, size_t idx, int curOr,
                     int targetOr) {
    if (curOr == targetOr) {
        // Pruning! Any remaining `nums.size() - idx` elements can be chosen or
        // skipped freely without lowering `curOr` -> `2^(N - idx)` subsets!
        return 1 << static_cast<int>(nums.size() - idx);
    }
    if (idx == nums.size()) return 0;
    return countMaxOrHelper(nums, idx + 1, curOr | nums[idx], targetOr) +
           countMaxOrHelper(nums, idx + 1, curOr, targetOr);
}

int countMaxOrSubsets(const std::vector<int>& nums) {
    int maxOr = 0;
    for (int x : nums) maxOr |= x;
    return countMaxOrHelper(nums, 0, 0, maxOr);
}

// [HARD-1] Shortest Subarray With Bitwise OR >= K (LeetCode 3097):
// Unlike `+`, you CANNOT "subtract" `nums[l]` from a running OR directly!
// Fix: maintain `bitCounts[31]` counting how many elements in `[l .. r]` have
// bit `b` set; rebuild `curOr` in O(31) when adding/removing!
int shortestSubarrayOrAtLeastK(const std::vector<int>& nums, int k) {
    std::array<int, 31> bitCnt{};
    auto currentOr = [&bitCnt]() {
        int val = 0;
        for (int b = 0; b < 31; ++b) {
            if (bitCnt[static_cast<size_t>(b)] > 0) val |= (1 << b);
        }
        return val;
    };

    size_t l = 0;
    size_t best = nums.size() + 1;
    for (size_t r = 0; r < nums.size(); ++r) {
        for (int b = 0; b < 31; ++b) {
            if ((nums[r] >> b) & 1) ++bitCnt[static_cast<size_t>(b)];
        }
        while (l <= r && currentOr() >= k) {
            best = std::min(best, r - l + 1);
            for (int b = 0; b < 31; ++b) {
                if ((nums[l] >> b) & 1) --bitCnt[static_cast<size_t>(b)];
            }
            ++l;
        }
    }
    return (best <= nums.size()) ? static_cast<int>(best) : -1;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced Bit-Smearing `nextPowerOfTwo(19)` ===\n";
    //   n = 19 (0b10011) -> --n = 18 (0b10010)
    //   n |= n >> 1 -> 0b11011
    //   n |= n >> 2 -> 0b11111
    //   n |= n >> 4/8/16 -> 0b11111 (31)
    //   return 31 + 1 = 32!
    std::cout << "  nextPowerOfTwo(19) = " << nextPowerOfTwo(19) << "\n";

    std::cout << "\n=== Phase 6B: Traced `minFlipsOrEquals(2, 6, 5)` ===\n";
    //   a=2 (010), b=6 (110), c=5 (101):
    //     bit 0: a=0, b=0, c=1 -> +1 flip
    //     bit 1: a=1, b=1, c=0 -> +2 flips (clear both!)
    //     bit 2: a=0, b=1, c=1 -> 0 flips
    //   Total = 3 flips!
    std::cout << "  minFlipsOrEquals(2, 6, 5) = " << minFlipsOrEquals(2, 6, 5) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    assert(bitRangeMask(2, 4) == 0b00011100U);
    assert(nextPowerOfTwo(1) == 1 && nextPowerOfTwo(16) == 16 &&
           nextPowerOfTwo(19) == 32);

    // Phase 3 tests: Min Flips
    assert(minFlipsOrEquals(2, 6, 5) == 3);
    assert(minFlipsOrEquals(4, 2, 7) == 1);
    assert(minFlipsOrEquals(1, 2, 3) == 0);

    // Phase 4 tests: Distinct Subarray ORs
    assert(countDistinctSubarrayOrs({0}) == 1);
    assert(countDistinctSubarrayOrs({1, 1, 2}) == 3); // 1, 2, 3
    assert(countDistinctSubarrayOrs({1, 2, 4}) == 6); // 1, 2, 4, 3, 6, 7

    // Phase 5 tests: Max-OR subsets & Shortest OR >= K
    assert(countMaxOrSubsets({3, 1}) == 2);
    assert(countMaxOrSubsets({3, 2, 1, 5}) == 6);
    assert(shortestSubarrayOrAtLeastK({2, 1, 8}, 10) == 3);
    assert(shortestSubarrayOrAtLeastK({1, 2, 3}, 2) == 1);

    std::cout << "\n[PASS] All G02 bitwise-OR assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
