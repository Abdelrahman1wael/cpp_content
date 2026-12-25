// ============================================================================
// G07. Popcount & Bit Counting — Kernighan, LUT, SWAR, Hamming & Gray Code
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> G Bitwise Masking
// Standard: C++17 (<algorithm>, <array>, <bitset>, <cassert>, <cstddef>, <cstdint>, <iostream>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Four Popcount Implementations (O(popcount) -> O(1) Parallel)
//     Phase 1: Brian Kernighan `n &= (n - 1)` & std::bitset<32>::count()
//     Phase 2: 256-Byte Lookup Table & Parallel SWAR Hamming Weight (O(1))
//
//   LEVEL 2 — Hamming Distance, Popcount Sorting & Gray-Code Inverse
//     Phase 3: Hamming Distance & Total Hamming Distance Across Pairs (O(32*N))
//     Phase 4: Sort by 1-Bit Count & Prime-Popcount Range Count [L..R]
//     Phase 5: Minimum Bit Operations to Zero (Gray Code Inverse, O(log N))
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Kernighan popcount         : O(number of set bits)
//   - LUT / SWAR popcount        : O(1)
//   - Total Hamming Distance     : O(32 * N) = O(N) time, O(1) space
// ============================================================================

#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: KERNIGHAN, LOOKUP TABLE & SWAR POPCOUNT
// ============================================================================

// [SIMPLE-1] Brian Kernighan's algorithm: clears lowest set bit each iteration.
int popcountKernighan(uint32_t n) {
    int count = 0;
    while (n != 0U) {
        n &= (n - 1U);
        ++count;
    }
    return count;
}

// [MEDIUM-1] 256-Entry Byte Lookup Table (O(1) with 4 table lookups):
std::array<uint8_t, 256> buildBytePopcountLut() {
    std::array<uint8_t, 256> lut{};
    for (size_t i = 1; i < 256; ++i) {
        lut[i] = static_cast<uint8_t>(lut[i >> 1] + (i & 1U));
    }
    return lut;
}

int popcountLut32(uint32_t n, const std::array<uint8_t, 256>& lut) {
    return lut[n & 0xFFU] +
           lut[(n >> 8) & 0xFFU] +
           lut[(n >> 16) & 0xFFU] +
           lut[(n >> 24) & 0xFFU];
}

// [HARD-1] Parallel SWAR (SIMD Within A Register) Hamming Weight in O(1):
// Tree-sums adjacent 1-bit -> 2-bit -> 4-bit -> 8-bit counts in 5 instructions!
constexpr int popcountSwar32(uint32_t x) {
    x = x - ((x >> 1) & 0x55555555U);
    x = (x & 0x33333333U) + ((x >> 2) & 0x33333333U);
    x = (x + (x >> 4)) & 0x0F0F0F0FU;
    return static_cast<int>((x * 0x01010101U) >> 24);
}

// ============================================================================
// LEVEL 2 — PHASE 3: HAMMING DISTANCE & TOTAL HAMMING DISTANCE
// ============================================================================

// [SIMPLE-2] Hamming distance between `x` and `y` = number of differing bits.
int hammingDistance(uint32_t x, uint32_t y) {
    return popcountKernighan(x ^ y);
}

// [HARD-2] Total Hamming Distance Across All Pairs (LeetCode 477) in O(32 * N):
// Instead of O(N^2) pairs, consider each bit position `b in [0 .. 31]`:
// If `ones` numbers have bit `b == 1` and `zeros = N - ones` have bit `b == 0`,
// then bit `b` contributes `ones * zeros` to the sum over all `(i, j)` pairs!
long long totalHammingDistance(const std::vector<uint32_t>& nums) {
    long long total = 0;
    const long long n = static_cast<long long>(nums.size());
    for (int b = 0; b < 32; ++b) {
        long long ones = 0;
        for (uint32_t x : nums) {
            ones += static_cast<long long>((x >> b) & 1U);
        }
        total += ones * (n - ones);
    }
    return total;
}

// ============================================================================
// LEVEL 2 — PHASE 4: SORT BY 1-BIT COUNT & PRIME POPCOUNT RANGE
// ============================================================================

// [MEDIUM-2] Sort integers ascending by `(popcount(x), x)` (LeetCode 1356).
std::vector<int> sortByPopcount(std::vector<int> nums) {
    std::sort(nums.begin(), nums.end(), [](int a, int b) {
        int pa = popcountSwar32(static_cast<uint32_t>(a));
        int pb = popcountSwar32(static_cast<uint32_t>(b));
        if (pa != pb) return pa < pb;
        return a < b;
    });
    return nums;
}

// [MEDIUM-3] Count integers in `[left .. right]` whose popcount is prime
// (LeetCode 762). Since `right <= 10^6 < 2^20`, popcount <= 19; primes <= 19
// fit in a single 32-bit bitmask `0b10100010100010101100` (`0xA28AC`)!
int countPrimeSetBitsInRange(uint32_t left, uint32_t right) {
    // Bit `p` is 1 iff `p` is prime: {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31}
    constexpr uint32_t PRIME_MASK =
        (1U << 2) | (1U << 3) | (1U << 5) | (1U << 7) |
        (1U << 11) | (1U << 13) | (1U << 17) | (1U << 19) |
        (1U << 23) | (1U << 29) | (1U << 31);

    int count = 0;
    for (uint32_t x = left; x <= right; ++x) {
        int pc = popcountSwar32(x);
        if ((PRIME_MASK >> pc) & 1U) ++count;
    }
    return count;
}

// ============================================================================
// LEVEL 2 — PHASE 5: MINIMUM BIT OPERATIONS TO ZERO (GRAY CODE INVERSE)
// ============================================================================
// LeetCode 1611: Using Gray-code rules (flip bit 0, or flip bit `i` if bit `i-1`
// is 1 and bits `0..i-2` are 0), the minimum operations to reduce `n` to `0` is
// literally the inverse Gray Code of `n`:
//   `ans = n ^ (n >> 1) ^ (n >> 2) ^ ...`!

uint32_t minOneBitOperationsToZero(uint32_t n) {
    uint32_t ans = 0;
    while (n > 0U) {
        ans ^= n;
        n >>= 1;
    }
    return ans;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced Kernighan on 0b10110 (22) ===\n";
    //   n = 0b10110 (22) -> 22 & 21 = 20 (0b10100), count=1
    //   n = 0b10100 (20) -> 20 & 19 = 16 (0b10000), count=2
    //   n = 0b10000 (16) -> 16 & 15 =  0 (0b00000), count=3!
    uint32_t m = 0b10110U;
    std::cout << "  Kernighan=" << popcountKernighan(m)
              << ", SWAR=" << popcountSwar32(m)
              << ", bitset=" << std::bitset<8>(m).count() << "\n";

    std::cout << "\n=== Phase 6B: Traced `totalHammingDistance({4, 14, 2})` ===\n";
    //   4  = 0100, 14 = 1110, 2 = 0010 (N = 3)
    //   bit 0: 0 ones -> 0*3 = 0
    //   bit 1: 2 ones -> 2*1 = 2
    //   bit 2: 2 ones -> 2*1 = 2
    //   bit 3: 1 one  -> 1*2 = 2
    //   Total = 6!
    std::cout << "  Total Hamming Distance = "
              << totalHammingDistance({4, 14, 2}) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests: All 4 popcount methods agree!
    auto lut = buildBytePopcountLut();
    for (uint32_t x : {0U, 1U, 22U, 255U, 0x12345678U, 0xFFFFFFFFU}) {
        int expected = static_cast<int>(std::bitset<32>(x).count());
        assert(popcountKernighan(x) == expected);
        assert(popcountLut32(x, lut) == expected);
        assert(popcountSwar32(x) == expected);
    }

    // Phase 3 tests: Hamming distance
    assert(hammingDistance(1, 4) == 2);
    assert(totalHammingDistance({4, 14, 2}) == 6);
    assert(totalHammingDistance({4, 14, 4}) == 4);

    // Phase 4 tests: Sort by popcount & Prime popcount
    assert((sortByPopcount({0, 1, 2, 3, 4, 5, 6, 7, 8}) ==
            std::vector<int>{0, 1, 2, 4, 8, 3, 5, 6, 7}));
    assert(countPrimeSetBitsInRange(6, 10) == 4);  // 6(2),7(3),9(2),10(2)
    assert(countPrimeSetBitsInRange(10, 15) == 5); // 10(2),11(3),12(2),13(3),14(3)

    // Phase 5 tests: Gray code inverse
    assert(minOneBitOperationsToZero(3) == 2);
    assert(minOneBitOperationsToZero(6) == 4);

    std::cout << "\n[PASS] All G07 popcount & Hamming assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
