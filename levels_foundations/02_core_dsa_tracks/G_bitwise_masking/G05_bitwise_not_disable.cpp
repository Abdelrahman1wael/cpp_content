// ============================================================================
// G05. Bitwise NOT (`~`) — Two's Complement, Width Complement, Reverse & SWAR
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> G Bitwise Masking
// Standard: C++17 (<bitset>, <cassert>, <cstddef>, <cstdint>, <iostream>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Bitwise NOT (`~`), Promotion Pitfall & Two's Complement
//     Phase 1: Integral Promotion Trap (`~uint8_t` -> `int`) & Range Clearing
//     Phase 2: Two's Complement (`-x == ~x + 1`), Lowest 0-Bit & Clear Range
//
//   LEVEL 2 — Width Complement, Alternating Bits, Reverse Bits & SWAR
//     Phase 3: Bit-Width Complement (`(~n) & widthMask`, LeetCode 476/1009)
//     Phase 4: O(1) Alternating-Bits Check (`x = n ^ (n >> 1)`)
//     Phase 5: O(1) 32-Bit Reversal & SWAR `hasZeroByte` (Fast `strlen` Trick)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - All bitwise NOT / complement / reverse / SWAR operations : O(1)
// ============================================================================

#include <bitset>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: PROMOTION PITFALL, CLEARING & TWO'S COMPLEMENT
// ============================================================================
// INTEGRAL PROMOTION TRAP WITH `~`:
//   Suppose `uint8_t m = 0xFF;` (all 8 bits set).
//   In C++, `~m` first promotes `m` to 32-bit `int` (`0x000000FF`), THEN flips
//   all 32 bits to `0xFFFFFF00` (`-256`)!
//   So `~m == 0` is FALSE! Always cast back to `uint8_t` when comparing:
//     `static_cast<uint8_t>(~m) == 0`.

// [SIMPLE-1] Clear a single flag or a contiguous bit range `[lo .. hi]`.
constexpr uint8_t clearFlag(uint8_t mask, uint8_t flag) {
    return static_cast<uint8_t>(mask & static_cast<uint8_t>(~flag));
}

constexpr uint32_t clearBitRange(uint32_t x, int lo, int hi) {
    assert(lo >= 0 && lo <= hi && hi < 32);
    uint32_t widthMask = (hi - lo + 1 == 32)
                             ? 0xFFFFFFFFU
                             : ((uint32_t{1} << (hi - lo + 1)) - 1U);
    return x & ~(widthMask << lo);
}

// [SIMPLE-2] Two's Complement Negation (`-x == ~x + 1`) & Lowest Zero Bit:
//   - `~x & (x + 1U)` isolates the rightmost `0`-bit as a `1`-bit!
//     (Useful for finding the first free slot in a packed availability bitmask.)
constexpr uint32_t lowestZeroBit(uint32_t x) {
    return ~x & (x + 1U);
}

// Set the lowest `0`-bit of `x` to `1`: `x | (x + 1U)`.
constexpr uint32_t setLowestZeroBit(uint32_t x) {
    return x | (x + 1U);
}

// ============================================================================
// LEVEL 2 — PHASE 3: BIT-WIDTH COMPLEMENT (LEETCODE 476 / 1009)
// ============================================================================
// Flipping ONLY the significant bits of `n` (without flipping leading zeros!):
//   Example: `n = 5` (`0b101`, 3 bits) -> complement is `2` (`0b010`), NOT `~5`!
//   Technique: smear the highest 1-bit of `n` downward to build `widthMask`,
//              then return `(~n) & widthMask` (or `n ^ widthMask`).
//   Edge case: `n == 0` has 1 significant bit (`0`), so its complement is `1`!

constexpr uint32_t bitwiseComplement(uint32_t n) {
    if (n == 0U) return 1U;
    uint32_t widthMask = n;
    widthMask |= (widthMask >> 1);
    widthMask |= (widthMask >> 2);
    widthMask |= (widthMask >> 4);
    widthMask |= (widthMask >> 8);
    widthMask |= (widthMask >> 16);
    return (~n) & widthMask;
}

// ============================================================================
// LEVEL 2 — PHASE 4: O(1) ALTERNATING-BITS CHECK (LEETCODE 693)
// ============================================================================
// Does `n` have strictly alternating bits (e.g. `0b1010`, `0b101`)?
//   Let `x = n ^ (n >> 1)`.
//   If `n` alternates, `x` is ALL `1`s (`0b111...1`)!
//   Check if `x` is all `1`s in O(1): `(x & (x + 1ULL)) == 0ULL`!

constexpr bool hasAlternatingBits(uint32_t n) {
    uint64_t x = n ^ (n >> 1);
    return (x & (x + 1ULL)) == 0ULL;
}

// ============================================================================
// LEVEL 2 — PHASE 5: O(1) 32-BIT REVERSAL & SWAR `hasZeroByte`
// ============================================================================

// [HARD-1] Reverse all 32 bits of `n` in O(1) (5 parallel swap steps):
// Notice how complementary masks use `~` (e.g. `0x55555555` vs `0xAAAAAAAA`).
constexpr uint32_t reverseBits32(uint32_t n) {
    n = ((n >> 1)  & 0x55555555U) | ((n & 0x55555555U) << 1);
    n = ((n >> 2)  & 0x33333333U) | ((n & 0x33333333U) << 2);
    n = ((n >> 4)  & 0x0F0F0F0FU) | ((n & 0x0F0F0F0FU) << 4);
    n = ((n >> 8)  & 0x00FF00FFU) | ((n & 0x00FF00FFU) << 8);
    n = (n >> 16)                 | (n << 16);
    return n;
}

// [HARD-2] SWAR (SIMD Within A Register) — Detect Any Zero Byte in 4 Bytes:
// Used in high-performance `strlen` / `memchr` implementations to scan 4 or 8
// bytes per CPU instruction!
// Formula: `(word - 0x01010101U) & (~word) & 0x80808080U`
//   - Subtracting `0x01` from a `0x00` byte borrows into bit 7 (`0xFF`, MSB=1),
//     and `& ~word` ensures `word`'s own bit 7 was 0 (so `0x80` doesn't false-hit).
constexpr bool hasZeroByte(uint32_t word) {
    return ((word - 0x01010101U) & (~word) & 0x80808080U) != 0U;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `bitwiseComplement(5)` ===\n";
    //   n = 5 (0b101)
    //   widthMask smeared -> 0b111 (7)
    //   (~5) & 7 = (...11111010) & 0b0111 = 0b010 = 2!
    std::cout << "  bitwiseComplement(5) = " << bitwiseComplement(5) << "\n";

    std::cout << "\n=== Phase 6B: Traced `hasAlternatingBits(10)` ===\n";
    //   n = 10 (0b1010), n >> 1 = 5 (0b0101)
    //   x = 1010 ^ 0101 = 1111 (15)
    //   x & (x + 1) = 15 & 16 = 0 -> true!
    std::cout << "  hasAlternatingBits(10) = "
              << (hasAlternatingBits(10) ? "true" : "false") << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    uint8_t mask = (1U << 0) | (1U << 1) | (1U << 2);
    mask = clearFlag(mask, 1U << 1);
    assert(mask == ((1U << 0) | (1U << 2)));
    assert(clearBitRange(0xFFU, 2, 5) == 0b11000011U);
    assert(lowestZeroBit(0b1011U) == 0b0100U);
    assert(setLowestZeroBit(0b1011U) == 0b1111U);

    // Phase 3 tests: Bit-width complement
    assert(bitwiseComplement(5U) == 2U);
    assert(bitwiseComplement(7U) == 0U);
    assert(bitwiseComplement(0U) == 1U);

    // Phase 4 tests: Alternating bits
    assert(hasAlternatingBits(5U));   // 0b101
    assert(hasAlternatingBits(10U));  // 0b1010
    assert(!hasAlternatingBits(7U));  // 0b111
    assert(!hasAlternatingBits(11U)); // 0b1011

    // Phase 5 tests: Reverse bits & SWAR hasZeroByte
    assert(reverseBits32(0b00000010100101000001111010011100U) == 964176192U);
    assert(hasZeroByte(0x12003456U));
    assert(!hasZeroByte(0x12345678U));
    assert(!hasZeroByte(0x80808080U)); // MSB=1 in every byte, but no zero byte!

    std::cout << "\n[PASS] All G05 bitwise-NOT assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
