// ============================================================================
// 00_07. Operators, Precedence, Short-Circuiting & Bitwise Basics
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Arithmetic, Precedence & Logical Operators
//     Phase 1: Integer vs Floating-Point Division & Negative Modulo Pitfalls
//     Phase 2: Pre-increment (++i) vs Post-increment (i++) & Precedence Table
//     Phase 3: Short-Circuit Evaluation (&&, ||) for Safe Guard Clauses
//
//   LEVEL 2 — Bitwise Operators & Practical Bit Tricks
//     Phase 4: Bitwise &, |, ^, ~, <<, >> Explained Bit-by-Bit
//     Phase 5: Power-of-2 Check, Parity Check & Permission Flag Masking
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - All arithmetic, logical & bitwise operations : O(1) CPU instructions
// ============================================================================

#include <cassert>     // assert()
#include <cstdint>     // uint8_t
#include <iostream>    // std::cout

// ============================================================================
// LEVEL 1 — ARITHMETIC, PRECEDENCE & SHORT-CIRCUITING
// ============================================================================
//
// CRITICAL PITFALLS:
//   1. `5 / 2` is `2` (integer division), NOT `2.5`! Cast one operand: `5.0 / 2`.
//   2. Modulo `%` in C++ keeps the sign of the DIVIDEND: `-7 % 3 == -1`!
//      For always-non-negative modulo `m`: `((a % m) + m) % m`.
//   3. Operator Precedence (Highest -> Lowest among common operators):
//        1) `++` `--` (postfix), `()` `[]`
//        2) `++` `--` (prefix), `!`, `~`, unary `-`
//        3) `*`, `/`, `%`
//        4) `+`, `-`
//        5) `<<`, `>>`
//        6) `<`, `<=`, `>`, `>=`
//        7) `==`, `!=`
//        8) `&` (bitwise AND)  <-- LOWER than `==`! Always parenthesize `(x & 1) == 0`!
//        9) `^` (bitwise XOR)
//       10) `|` (bitwise OR)
//       11) `&&` (logical AND)
//       12) `||` (logical OR)
//       13) `?:` (ternary), `=`, `+=`
// ============================================================================

int positiveMod(int a, int m) {
    return ((a % m) + m) % m;
}

bool safeDivideCheck(int num, int den, int minRatio) {
    // Short-circuit: if `den == 0`, `(num / den)` is NEVER evaluated!
    return den != 0 && (num / den) >= minRatio;
}

// ============================================================================
// LEVEL 2 — BITWISE OPERATORS & PRACTICAL TRICKS
// ============================================================================

bool isEvenBitwise(int n) { return (n & 1) == 0; }
bool isPowerOfTwo(int n) { return n > 0 && (n & (n - 1)) == 0; }

constexpr uint8_t FLAG_READ  = 1 << 0; // 0b0001 = 1
constexpr uint8_t FLAG_WRITE = 1 << 1; // 0b0010 = 2
constexpr uint8_t FLAG_EXEC  = 1 << 2; // 0b0100 = 4

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace 1: `isPowerOfTwo(8)` vs `isPowerOfTwo(6)`:
//   - n = 8: 8 in binary = `1000`, 8 - 1 = 7 = `0111`.
//     `1000 & 0111` = `0000` == 0 -> TRUE!
//   - n = 6: 6 in binary = `0110`, 6 - 1 = 5 = `0101`.
//     `0110 & 0101` = `0100` != 0 -> FALSE!
//
// Trace 2: Pre-increment vs Post-increment:
//   - `int x = 5; int a = ++x;` -> increments x to 6 FIRST, then assigns `a = 6`.
//   - `int y = 5; int b = y++;` -> assigns `b = 5` FIRST, then increments y to 6.
// ============================================================================

int main() {
    std::cout << "=== 00_07: Operators, Precedence & Bitwise (2 Levels) ===\n";

    assert(5 / 2 == 2 && 5.0 / 2 == 2.5);
    assert(positiveMod(-7, 3) == 2);
    assert(safeDivideCheck(10, 0, 2) == false); // No division-by-zero crash!
    assert(safeDivideCheck(10, 2, 5) == true);

    int x = 5, a = ++x;
    int y = 5, b = y++;
    assert(a == 6 && x == 6 && b == 5 && y == 6);

    assert(isEvenBitwise(42) && !isEvenBitwise(43));
    assert(isPowerOfTwo(1) && isPowerOfTwo(8) && !isPowerOfTwo(6) && !isPowerOfTwo(0));

    uint8_t perms = FLAG_READ | FLAG_WRITE; // 0b0011 = 3
    assert((perms & FLAG_READ) != 0);
    assert((perms & FLAG_EXEC) == 0);
    perms ^= FLAG_WRITE; // Toggle WRITE off -> 0b0001
    assert((perms & FLAG_WRITE) == 0);

    std::cout << "All operator & bitwise assertions passed!\n";
    return 0;
}
