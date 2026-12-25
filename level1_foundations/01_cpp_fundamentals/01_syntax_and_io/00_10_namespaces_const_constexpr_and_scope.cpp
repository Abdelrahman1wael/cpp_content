// ============================================================================
// 00_10. Namespaces, Scope, `static`, `const`, `constexpr` & `auto`
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Scope, Storage Duration & Namespaces
//     Phase 1: Block Scope, Name Shadowing Pitfalls & Nested Namespaces (C++17)
//     Phase 2: Why `using namespace std;` in Headers Is Dangerous
//     Phase 3: `static` Local Variables (Persistent Counter Across Calls)
//
//   LEVEL 2 — Compile-Time Constants & Type Deduction
//     Phase 4: `const` (Runtime Constant) vs `constexpr` (Compile-Time Constant)
//     Phase 5: `auto`, `const auto&` & `decltype` Type Deduction Rules
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - `constexpr` functions evaluated at compile time : O(0) runtime cost!
// ============================================================================

#include <cassert>     // assert()
#include <iostream>    // std::cout
#include <string>      // std::string

// C++17 nested namespace syntax
namespace app::config {
    constexpr int kMaxConnections = 64;
    constexpr int squareCompileTime(int x) { return x * x; }
}

// ============================================================================
// LEVEL 1 — STATIC LOCAL VARIABLES & SCOPE
// ============================================================================

int nextGeneratedId() {
    static int counter = 1000; // Initialized ONCE, persists across calls!
    return ++counter;
}

// ============================================================================
// LEVEL 2 — `constexpr` COMPILE-TIME EVALUATION & `auto` RULES
// ============================================================================
//
//   1. `const int n = getRuntimeInput();` -> cannot be modified, initialized at runtime.
//   2. `constexpr int k = 8 * 8;`         -> MUST be known at compile time!
//      Can be used as array size `int buf[k];` or `static_assert(k == 64)`.
//   3. `auto` drops top-level `const` and `&`!
//      - `const int& ref = x; auto copy = ref;` -> `copy` is a MUTABLE `int` copy!
//      - Use `const auto&` when you want a read-only reference without copying.
// ============================================================================

static_assert(app::config::squareCompileTime(8) == 64, "Must evaluate at compile time!");

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of `nextGeneratedId()`:
//   - Call 1: `counter` initialized to 1000 -> `++counter` -> returns 1001.
//   - Call 2: `counter` is NOT re-initialized; stays 1001 -> `++counter` -> returns 1002.
//   - Call 3: returns 1003.
// ============================================================================

int main() {
    std::cout << "=== 00_10: Namespaces, const, constexpr & auto (2 Levels) ===\n";

    assert(app::config::kMaxConnections == 64);
    assert(app::config::squareCompileTime(5) == 25);

    assert(nextGeneratedId() == 1001);
    assert(nextGeneratedId() == 1002);
    assert(nextGeneratedId() == 1003);

    int base = 10;
    const int& ref = base;
    auto copy = ref;        // `copy` is `int` (mutable copy)
    copy = 20;
    assert(copy == 20 && base == 10); // `base` is unaffected

    decltype(base) sameType = 42;
    assert(sameType == 42);

    std::cout << "All namespace, constexpr & scope assertions passed!\n";
    return 0;
}
