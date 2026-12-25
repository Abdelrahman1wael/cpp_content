// ============================================================================
// 02. Math & Numeric Built-in Functions — Deep C++17 Guide
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Core <cmath> Functions
//     Phase 1: Trigonometry & Hyperbolic Functions (acos, asin, atan, cos, cosh)
//     Phase 2: Exponentials & Logarithms (exp, expm1, log, log2, log10, log1p)
//     Phase 3: Rounding, Modulo & Remainder (ceil, floor, trunc, round, fmod, remainder)
//
//   LEVEL 2 — Precision IEEE-754 Tools & C++17 Numeric Algorithms
//     Phase 4: IEEE-754 Utilities (nextafter, copysign, hypot, cbrt)
//     Phase 5: C++17 <numeric> & <algorithm> (clamp, gcd, lcm, stoi, to_string)
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - <cmath> & std::clamp              : O(1) hardware/library operations
//   - std::gcd(a, b) / std::lcm(a, b)   : O(log(min(a, b))) Euclidean algorithm
// ============================================================================

#include <algorithm>   // std::clamp, std::min, std::max
#include <cassert>     // assert()
#include <cmath>       // acos, asin, atan, cos, cosh, exp, expm1, log, log2, log10, log1p, ceil, floor, trunc, round, fmod, remainder, hypot, cbrt, nextafter, copysign, abs, INFINITY
#include <iostream>    // std::cout
#include <numeric>     // std::gcd, std::lcm
#include <string>      // std::stoi, std::stod, std::to_string

// ============================================================================
// LEVEL 1 — CORE <cmath> FUNCTIONS
// ============================================================================
//
// KEY DISTINCTIONS IN <cmath>:
//   1. `trunc` vs `floor`:
//      - `floor(-3.7) == -4.0` (always rounds toward -infinity)
//      - `trunc(-3.7) == -3.0` (rounds toward zero — chops off fraction)
//   2. `expm1(x)` & `log1p(x)`:
//      - For very small `x` (e.g. `1e-12`), `exp(x) - 1` loses precision due to
//        catastrophic cancellation. `expm1(x)` and `log1p(x)` stay accurate!
//   3. `fmod(a, b)` vs `remainder(a, b)`:
//      - `fmod(17, 5)` returns `2.0` (quotient truncated toward zero).
//      - `remainder(17, 5)` returns `-3.0` (quotient rounded to nearest integer: 17 - 4*5 = -3? Wait: 17/5 = 3.4 -> nearest is 3 -> 17 - 3*5 = 2.0; for 18/5=3.6 -> nearest 4 -> -2.0!).
// ============================================================================

void demonstrateTrigAndLogs() {
    std::cout << "\n--- [Level 1 | Phase 1-2] Trig, Exp & Log ---\n";
    const double pi = std::acos(-1.0);
    const double e = std::exp(1.0);

    std::cout << "acos(0.5)=" << std::acos(0.5)
              << ", asin(0.5)=" << std::asin(0.5)
              << ", atan(1)=" << std::atan(1.0)
              << ", cos(pi/2)=" << std::cos(pi / 2.0) << "\n";
    std::cout << "cosh(1)=" << std::cosh(1.0)
              << ", exp(1)=" << e
              << ", expm1(1)=" << std::expm1(1.0) << "\n";
    std::cout << "log(e)=" << std::log(e)
              << ", log2(1024)=" << std::log2(1024.0)
              << ", log10(100)=" << std::log10(100.0)
              << ", log1p(1)=" << std::log1p(1.0) << "\n";
}

// ============================================================================
// LEVEL 2 — IEEE-754 TOOLS & C++17 NUMERIC ALGORITHMS
// ============================================================================

void demonstrateRoundingAndIeee754() {
    std::cout << "\n--- [Level 2 | Phase 3-4] Rounding & IEEE-754 ---\n";
    std::cout << "floor(-3.7)=" << std::floor(-3.7)
              << ", trunc(-3.7)=" << std::trunc(-3.7)
              << ", ceil(3.2)=" << std::ceil(3.2)
              << ", round(3.5)=" << std::round(3.5) << "\n";
    std::cout << "nextafter(1.0, +inf)=" << std::nextafter(1.0, INFINITY)
              << ", nextafter(1.0, -inf)=" << std::nextafter(1.0, -INFINITY)
              << ", copysign(5.0, -1.0)=" << std::copysign(5.0, -1.0) << "\n";
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of `std::gcd(48, 18)` and `std::lcm(48, 18)`:
//   1. Euclidean GCD:
//      - gcd(48, 18) -> 48 % 18 = 12 -> gcd(18, 12)
//      - gcd(18, 12) -> 18 % 12 = 6  -> gcd(12, 6)
//      - gcd(12, 6)  -> 12 % 6  = 0  -> returns 6!
//   2. Overflow-safe LCM:
//      - `(48 / gcd(48, 18)) * 18` = `(48 / 6) * 18` = `8 * 18 = 144`.
//      (Dividing BEFORE multiplying prevents intermediate 64-bit overflow!)
// ============================================================================

int main() {
    std::cout << "=== 02: Math & Numeric Built-ins (2 Levels) ===\n";
    demonstrateTrigAndLogs();
    demonstrateRoundingAndIeee754();

    assert(std::cbrt(27.0) == 3.0);
    assert(std::ceil(3.7) == 4.0 && std::floor(-3.7) == -4.0);
    assert(std::trunc(-3.7) == -3.0 && std::round(3.7) == 4.0);
    assert(std::fmod(17.0, 5.0) == 2.0);
    assert(std::remainder(18.0, 5.0) == -2.0);
    assert(std::hypot(3.0, 4.0) == 5.0);
    assert(std::log2(1024.0) == 10.0 && std::log10(100.0) == 2.0);
    assert(std::copysign(1.0, -1.0) == -1.0);
    assert(std::nextafter(1.0, 2.0) > 1.0);
    assert(std::nextafter(1.0, -INFINITY) < 1.0);
    assert(std::clamp(150, 0, 100) == 100);
    assert(std::gcd(48, 18) == 6 && std::lcm(48, 18) == 144);
    assert(std::stoi("42") == 42 && std::to_string(42) == "42");

    std::cout << "All math & numeric assertions passed!\n";
    return 0;
}
