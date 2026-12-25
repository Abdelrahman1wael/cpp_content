// ============================================================================
// 03_05. Modern C++17: `if constexpr` & Variadic Fold Expressions
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | DEEP C++17 KNOWLEDGE GUIDE
//
//   LEVEL 1 — Variadic Fold Expressions (C++17)
//     Phase 1: Unary & Binary Fold Expressions `(args + ...)`
//     Phase 2: Variadic `allTrue(args...)` & `anyTrue(args...)`
//     Phase 3: Variadic Logger Using Comma Fold `((os << args << ' '), ...)`
//
//   LEVEL 2 — Compile-Time Branching with `if constexpr`
//     Phase 4: Why Runtime `if` Fails in Templates & How `if constexpr` Solves It
//     Phase 5: Generic `toDebugString<T>()` & `countElements<T>()`
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Compile-time `if constexpr` : Zero runtime branch overhead!
//   - Fold expressions            : Expanded inline at compile time (O(K) args)
// ============================================================================

#include <cassert>     // assert()
#include <iostream>    // std::cout
#include <sstream>     // std::ostringstream
#include <string>      // std::string, std::to_string
#include <type_traits> // std::is_arithmetic_v, std::is_same_v, std::decay_t
#include <vector>      // std::vector

// ============================================================================
// LEVEL 1 — C++17 FOLD EXPRESSIONS
// ============================================================================

template <typename... Args>
auto sumAll(Args... args) {
    return (args + ... + 0); // Binary right fold with identity 0 (handles 0 args!)
}

template <typename... Bools>
bool allTrue(Bools... flags) {
    return (flags && ...); // Unary logical AND fold (true if empty!)
}

template <typename... Args>
std::string joinArgs(const Args&... args) {
    std::ostringstream oss;
    ((oss << args << " "), ...); // Comma fold expression
    return oss.str();
}

// ============================================================================
// LEVEL 2 — COMPILE-TIME `if constexpr`
// ============================================================================
//
// With normal `if`, the compiler MUST compile BOTH branches even if `T` doesn't
// support one of them (e.g., `std::to_string(std::string)` fails to compile!).
// With `if constexpr`, the discarded branch is NOT instantiated at all!
// ============================================================================

template <typename T>
std::string toDebugString(const T& val) {
    using BaseT = std::decay_t<T>;
    if constexpr (std::is_same_v<BaseT, bool>) {
        return val ? "true" : "false";
    } else if constexpr (std::is_arithmetic_v<BaseT>) {
        return std::to_string(val);
    } else if constexpr (std::is_same_v<BaseT, std::string>) {
        return "\"" + val + "\"";
    } else {
        return "<custom>";
    }
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of `sumAll(10, 20, 30)`:
//   - Binary right fold `(args + ... + 0)` expands at compile time to:
//     `10 + (20 + (30 + 0))` = `60`!
//   - `sumAll()` with 0 arguments expands to `0`!
//
// Trace of `toDebugString(std::string("hi"))`:
//   - `is_same_v<string, bool>` -> false (discarded!)
//   - `is_arithmetic_v<string>` -> false (`std::to_string(val)` NOT instantiated!)
//   - `is_same_v<string, string>` -> TRUE -> compiles `return "\"" + val + "\"";`
// ============================================================================

int main() {
    std::cout << "=== 03_05: if constexpr & Fold Expressions (2 Levels) ===\n";

    assert(sumAll() == 0);
    assert(sumAll(10, 20, 30, 40) == 100);
    assert(allTrue(true, true, true) == true);
    assert(allTrue(true, false, true) == false);
    assert(joinArgs("A", 42, 3.5) == "A 42 3.5 ");

    assert(toDebugString(true) == "true");
    assert(toDebugString(42) == "42");
    assert(toDebugString(std::string("C++17")) == "\"C++17\"");

    std::cout << "All if constexpr & fold-expression assertions passed!\n";
    return 0;
}
