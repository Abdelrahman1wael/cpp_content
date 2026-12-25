// ============================================================================
// G06. Right Shift (`>>`) — Extraction, ARGB Unpack, Counting Bits & UTF-8
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> G Bitwise Masking
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <cstdint>, <iostream>, <limits>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Logical vs Arithmetic Shift, Bit Extraction & Overflow-Free Avg
//     Phase 1: Unsigned vs Signed `>>`, `(mask >> k) & 1` & Multi-Bit Slices
//     Phase 2: ARGB32 Channel Unpacking & Overflow-Free `(a & b) + ((a ^ b) >> 1)`
//
//   LEVEL 2 — Right-Shift Algorithms (Counting Bits, Long Division & UTF-8)
//     Phase 3: Counting Bits `0 .. N` in O(N) (`dp[i] = dp[i >> 1] + (i & 1)`)
//     Phase 4: Divide Two Integers Without `/` or `*` (O(32) Shift-Subtract)
//     Phase 5: UTF-8 Byte-Sequence Validator & Max Binary Gap
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Bit extraction / ARGB / Avg / Division : O(1)
//   - Counting Bits 0..N / UTF-8 Validator   : O(N) time
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: BIT EXTRACTION, ARGB UNPACK & BITWISE AVERAGE
// ============================================================================
// Shift Safety Rules:
//   1. Always right-shift UNSIGNED types (`uint32_t`, `uint64_t`) when
//      extracting bit fields so `0`s shift into the MSB (logical shift).
//   2. Shifting by `< 0` or `>= bitWidth` (e.g. `x >> 32` on 32-bit `uint32_t`)
//      is UNDEFINED BEHAVIOR in C++!

// [SIMPLE-1] Extract single bit `k` (0 or 1) and multi-bit slice `[offset .. offset+width-1]`.
constexpr uint32_t getBit(uint32_t mask, int k) {
    assert(k >= 0 && k < 32);
    return (mask >> k) & 1U;
}

constexpr uint32_t extractSlice(uint32_t word, int offset, int width) {
    assert(offset >= 0 && width >= 1 && offset + width <= 32);
    uint32_t mask = (width == 32) ? 0xFFFFFFFFU : ((uint32_t{1} << width) - 1U);
    return (word >> offset) & mask;
}

// [SIMPLE-2] Unpack 32-bit ARGB color (`0xAARRGGBB`) into 8-bit channels.
struct ArgbColor {
    uint8_t a, r, g, b;
    bool operator==(const ArgbColor& o) const {
        return a == o.a && r == o.r && g == o.g && b == o.b;
    }
};

constexpr ArgbColor unpackArgb(uint32_t argb) {
    return {
        static_cast<uint8_t>((argb >> 24) & 0xFFU),
        static_cast<uint8_t>((argb >> 16) & 0xFFU),
        static_cast<uint8_t>((argb >> 8) & 0xFFU),
        static_cast<uint8_t>(argb & 0xFFU)
    };
}

// [MEDIUM-1] Overflow-Free Floor Average of Two Unsigned Integers:
// `(a + b) / 2` can overflow `UINT32_MAX`!
// Using `a + b == 2*(a & b) + (a ^ b)`, dividing by 2 yields:
//   `(a & b) + ((a ^ b) >> 1)` — NEVER overflows!
constexpr uint32_t safeAverage(uint32_t a, uint32_t b) {
    return (a & b) + ((a ^ b) >> 1);
}

// ============================================================================
// LEVEL 2 — PHASE 3: COUNTING BITS 0 .. N IN O(N) (LEETCODE 338)
// ============================================================================
// `i >> 1` is `i / 2` (all bits except the LSB), whose popcount is ALREADY
// computed in `dp[i >> 1]`! Adding `(i & 1)` gives `dp[i]` in O(1) per number!

std::vector<int> countBitsZeroToN(int n) {
    assert(n >= 0);
    std::vector<int> dp(static_cast<size_t>(n) + 1, 0);
    for (int i = 1; i <= n; ++i) {
        dp[static_cast<size_t>(i)] =
            dp[static_cast<size_t>(i >> 1)] + (i & 1);
    }
    return dp;
}

// ============================================================================
// LEVEL 2 — PHASE 4: INTEGER DIVISION VIA RIGHT-SHIFTING (O(32))
// ============================================================================
// Compute `dividend / divisor` (truncating toward zero) without `/`, `*`, `%`:
//   Work in `uint64_t` magnitudes; scan bit `b` from `31` down to `0`:
//   If `(rem >> b) >= dvs`, then `dvs << b <= rem`, so subtract `dvs << b`
//   and set bit `b` in quotient `q |= (1ULL << b)`!

int divideViaShifts(int dividend, int divisor) {
    assert(divisor != 0);
    if (dividend == std::numeric_limits<int>::min() && divisor == -1) {
        return std::numeric_limits<int>::max(); // Clamp signed overflow
    }
    bool negative = (dividend < 0) ^ (divisor < 0);
    uint64_t dvd = (dividend < 0) ? -static_cast<int64_t>(dividend)
                                  : static_cast<uint64_t>(dividend);
    uint64_t dvs = (divisor < 0) ? -static_cast<int64_t>(divisor)
                                 : static_cast<uint64_t>(divisor);

    uint64_t q = 0;
    for (int b = 31; b >= 0; --b) {
        if ((dvd >> b) >= dvs) {
            dvd -= (dvs << b);
            q |= (uint64_t{1} << b);
        }
    }
    return negative ? -static_cast<int>(q) : static_cast<int>(q);
}

// ============================================================================
// LEVEL 2 — PHASE 5: UTF-8 VALIDATOR & MAX BINARY GAP
// ============================================================================

// [HARD-1] UTF-8 Encoding Validation (LeetCode 393):
// Inspect leading bits of each byte via `>>`:
//   - 1-byte char: `0xxxxxxx` (`byte >> 7 == 0b0`)
//   - 2-byte char: `110xxxxx` (`byte >> 5 == 0b110`)   + 1 continuation `10xxxxxx`
//   - 3-byte char: `1110xxxx` (`byte >> 4 == 0b1110`)  + 2 continuations
//   - 4-byte char: `11110xxx` (`byte >> 3 == 0b11110`) + 3 continuations
bool isValidUtf8(const std::vector<uint8_t>& bytes) {
    int remaining = 0;
    for (uint8_t b : bytes) {
        if (remaining == 0) {
            if ((b >> 7) == 0b0) {
                remaining = 0;
            } else if ((b >> 5) == 0b110) {
                remaining = 1;
            } else if ((b >> 4) == 0b1110) {
                remaining = 2;
            } else if ((b >> 3) == 0b11110) {
                remaining = 3;
            } else {
                return false;
            }
        } else {
            if ((b >> 6) != 0b10) return false;
            --remaining;
        }
    }
    return remaining == 0;
}

// [MEDIUM-2] Binary Gap (LeetCode 868): longest distance between two adjacent 1-bits.
int maxBinaryGap(uint32_t n) {
    int lastOne = -1;
    int best = 0;
    for (int pos = 0; n > 0; ++pos, n >>= 1) {
        if (n & 1U) {
            if (lastOne != -1) {
                best = std::max(best, pos - lastOne);
            }
            lastOne = pos;
        }
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced Week-Mask Bit Extraction ===\n";
    uint8_t weekMask = 0b0101011; // Days 0, 1, 3, 5 completed
    std::cout << "  Completed days: ";
    for (int d = 0; d < 7; ++d) {
        std::cout << "d" << d << "=" << getBit(weekMask, d) << " ";
    }
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced `countBitsZeroToN(5)` ===\n";
    //   dp[0] = 0
    //   dp[1] = dp[0] + 1 = 1  (001)
    //   dp[2] = dp[1] + 0 = 1  (010)
    //   dp[3] = dp[1] + 1 = 2  (011)
    //   dp[4] = dp[2] + 0 = 1  (100)
    //   dp[5] = dp[2] + 1 = 2  (101)
    auto cb = countBitsZeroToN(5);
    std::cout << "  Popcounts 0..5: ";
    for (int c : cb) std::cout << c << " ";
    std::cout << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    assert(getBit(0b0101011U, 0) == 1 && getBit(0b0101011U, 2) == 0);
    assert(extractSlice(0x1234ABCDU, 8, 8) == 0xABU);
    assert((unpackArgb(0x80FF4020U) == ArgbColor{0x80, 0xFF, 0x40, 0x20}));
    assert(safeAverage(0xFFFFFFFFU, 0xFFFFFFFFU) == 0xFFFFFFFFU);
    assert(safeAverage(10, 21) == 15);

    // Phase 3 tests: Counting Bits
    assert((countBitsZeroToN(5) == std::vector<int>{0, 1, 1, 2, 1, 2}));

    // Phase 4 tests: Shift Division
    assert(divideViaShifts(43, 5) == 8);
    assert(divideViaShifts(-43, 5) == -8);
    assert(divideViaShifts(0, 7) == 0);

    // Phase 5 tests: UTF-8 & Binary Gap
    assert(isValidUtf8({0xC5, 0x82, 0x41}));   // 2-byte + 1-byte ASCII
    assert(!isValidUtf8({0xEB, 0x8C, 0x24}));  // 3-byte missing 2nd continuation
    assert(maxBinaryGap(22) == 2);             // 22 = 0b10110 -> gap 2
    assert(maxBinaryGap(8) == 0);              // 8  = 0b1000  -> only one 1-bit

    std::cout << "\n[PASS] All G06 right-shift assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
