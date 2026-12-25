// ============================================================================
// G03. Bitwise AND (`&`) — Alignment, Subnetting, Range AND & Nice Subarray
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> G Bitwise Masking
// Standard: C++17 (<algorithm>, <bitset>, <cassert>, <cstddef>, <cstdint>, <iostream>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Bitwise AND Mechanics, Alignment & IPv4 Subnetting
//     Phase 1: Flag Checks, Parity, Power-of-2 Alignment & Bitfield Extract
//     Phase 2: IPv4 Network Prefix & Same-Subnet Check (`(ip & mask)`)
//
//   LEVEL 2 — Classic Bitwise-AND Algorithms
//     Phase 3: Bitwise AND of Range [L..R] (Common Binary Prefix, O(1))
//     Phase 4: Largest Combination With Bitwise AND > 0 (O(24 * N))
//     Phase 5: Longest Nice Subarray (Pairwise Disjoint Bits, O(N))
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Alignment / Subnet / Range AND [L..R] : O(1)
//   - Largest AND > 0 / Longest Nice        : O(N) time, O(1) space
// ============================================================================

#include <algorithm>
#include <bitset>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: MASKING, ALIGNMENT & IPV4 SUBNETTING
// ============================================================================

// [SIMPLE-1] Check if bit/flag is enabled & parity check.
constexpr bool isEnabled(uint32_t mask, uint32_t flag) {
    return (mask & flag) != 0;
}

constexpr bool isEven(int x) { return (x & 1) == 0; }

// [MEDIUM-1] Power-of-2 Memory Alignment (`align` MUST be a power of 2):
//   - `alignDown(x, 16)` clears the lowest 4 bits: `x & ~(16 - 1)`.
//   - `alignUp(x, 16)`   rounds `x` up to the next multiple of 16.
constexpr size_t alignDown(size_t x, size_t pow2Align) {
    assert(pow2Align != 0 && (pow2Align & (pow2Align - 1)) == 0);
    return x & ~(pow2Align - 1);
}

constexpr size_t alignUp(size_t x, size_t pow2Align) {
    assert(pow2Align != 0 && (pow2Align & (pow2Align - 1)) == 0);
    return (x + pow2Align - 1) & ~(pow2Align - 1);
}

// [SIMPLE-2] Extract `width` bits starting at `offset` (0-indexed from LSB).
constexpr uint32_t extractField(uint32_t word, int offset, int width) {
    uint32_t mask = (width == 32) ? 0xFFFFFFFFU : ((uint32_t{1} << width) - 1U);
    return (word >> offset) & mask;
}

// [MEDIUM-2] Systems Networking: IPv4 Subnet Masking
// Two IPv4 addresses belong to the same subnet iff `(ip1 & mask) == (ip2 & mask)`.
constexpr uint32_t makeIpv4(uint8_t a, uint8_t b, uint8_t c, uint8_t d) {
    return (static_cast<uint32_t>(a) << 24) | (static_cast<uint32_t>(b) << 16) |
           (static_cast<uint32_t>(c) << 8) | static_cast<uint32_t>(d);
}

constexpr bool sameIpv4Subnet(uint32_t ip1, uint32_t ip2, uint32_t subnetMask) {
    return (ip1 & subnetMask) == (ip2 & subnetMask);
}

// ============================================================================
// LEVEL 2 — PHASE 3: BITWISE AND OF NUMBERS RANGE [LEFT .. RIGHT]
// ============================================================================
// Classic Problem (LeetCode 201):
//   Compute `left & (left + 1) & ... & right` for `0 <= left <= right <= 2^31-1`.
// Key Insight:
//   Any bit position where `left` and `right` differ MUST flip at least once
//   between `left` and `right`, so that bit (and every bit to its right!)
//   becomes `0` in the AND!
//   Thus the answer is simply the COMMON BINARY PREFIX of `left` and `right`!
//   Using Kernighan's trick on `right`: while `right > left`, clear `right`'s
//   lowest set bit (`right &= right - 1`).

uint32_t rangeBitwiseAnd(uint32_t left, uint32_t right) {
    while (right > left) {
        right &= (right - 1U);
    }
    return right;
}

// ============================================================================
// LEVEL 2 — PHASE 4: LARGEST COMBINATION WITH BITWISE AND > 0
// ============================================================================
// Classic Pattern (LeetCode 2275):
//   A subset of `nums` has `AND > 0` iff at least ONE bit position `b` is `1`
//   in EVERY chosen element. Therefore, the largest subset size is simply the
//   maximum count of numbers sharing any single bit `b`!

int largestCombinationAndPositive(const std::vector<int>& nums) {
    int best = 0;
    for (int b = 0; b < 30; ++b) {
        int cnt = 0;
        for (int x : nums) {
            if ((x >> b) & 1) ++cnt;
        }
        best = std::max(best, cnt);
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 5: LONGEST NICE SUBARRAY (PAIRWISE DISJOINT BITS, O(N))
// ============================================================================
// Classic Sliding Window + Bitmask (LeetCode 2401):
//   Find the longest contiguous subarray where EVERY pair `(i, j)` satisfies
//   `nums[i] & nums[j] == 0` (no two elements share a 1-bit!).
//   Maintain `usedMask` = bitwise OR of all elements currently in `[l .. r]`:
//     - While `(usedMask & nums[r]) != 0`: remove `nums[l++]` using XOR
//       (`usedMask ^= nums[l++]`, valid because all elements in `[l..r-1]` are
//       pairwise bit-disjoint!).
//     - Add `nums[r]` via `usedMask |= nums[r]`.
// Complexity: O(N) time, O(1) space!

size_t longestNiceSubarray(const std::vector<int>& nums) {
    uint32_t usedMask = 0;
    size_t l = 0;
    size_t best = 0;

    for (size_t r = 0; r < nums.size(); ++r) {
        uint32_t val = static_cast<uint32_t>(nums[r]);
        while ((usedMask & val) != 0U) {
            usedMask ^= static_cast<uint32_t>(nums[l++]);
        }
        usedMask |= val;
        best = std::max(best, r - l + 1);
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `rangeBitwiseAnd(5, 7)` ===\n";
    //   left=5 (0b101), right=7 (0b111)
    //   Iter 1: right(7) > left(5) -> right &= 6 -> right = 6 (0b110)
    //   Iter 2: right(6) > left(5) -> right &= 5 -> right = 4 (0b100)
    //   Loop stops (right=4 <= left=5) -> returns 4 (0b100)!
    std::cout << "  AND[5..7] = " << rangeBitwiseAnd(5, 7) << "\n";

    std::cout << "\n=== Phase 6B: Traced `longestNiceSubarray({1, 3, 8, 48, 10})` ===\n";
    //   r=0 (1 =0b000001): used=0b000001, len=1
    //   r=1 (3 =0b000011): 1&3 != 0 -> pop 1 -> used=0b000011, len=1
    //   r=2 (8 =0b001000): 3&8 == 0 -> used=0b001011, len=2 ([3, 8])
    //   r=3 (48=0b110000): 11&48==0 -> used=0b111011, len=3 ([3, 8, 48])
    //   r=4 (10=0b001010): conflicts with 3 & 8 -> pop 3, pop 8 -> [48, 10] len=2
    // Best = 3!
    std::cout << "  Longest nice subarray = "
              << longestNiceSubarray({1, 3, 8, 48, 10}) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    uint8_t mask = (1U << 0) | (1U << 1);
    assert(isEnabled(mask, 1U << 1) && !isEnabled(mask, 1U << 3));
    assert(isEven(42) && !isEven(43));
    assert(alignDown(37, 16) == 32 && alignUp(37, 16) == 48 && alignUp(32, 16) == 32);
    assert(extractField(0xABCDU, 4, 8) == 0xBCU);

    uint32_t netMask = makeIpv4(255, 255, 255, 0);
    assert(sameIpv4Subnet(makeIpv4(192, 168, 1, 10),
                          makeIpv4(192, 168, 1, 200), netMask));
    assert(!sameIpv4Subnet(makeIpv4(192, 168, 1, 10),
                           makeIpv4(192, 168, 2, 10), netMask));

    // Phase 3 tests: Range AND
    assert(rangeBitwiseAnd(5, 7) == 4);
    assert(rangeBitwiseAnd(0, 0) == 0);
    assert(rangeBitwiseAnd(1, 2147483647U) == 0);

    // Phase 4 tests: Largest AND > 0
    assert(largestCombinationAndPositive({16, 17, 71, 62, 12, 24, 14}) == 4);
    assert(largestCombinationAndPositive({8, 8}) == 2);

    // Phase 5 tests: Longest Nice Subarray
    assert(longestNiceSubarray({1, 3, 8, 48, 10}) == 3);
    assert(longestNiceSubarray({3, 1, 5, 11, 13}) == 1);

    std::cout << "\n[PASS] All G03 bitwise-AND assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
