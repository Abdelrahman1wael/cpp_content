// ============================================================================
// 00_01. C++ Syntax, Control Flow, Functions & Parameter Passing
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Foundations of Functions & Control Flow
//     Phase 1: Switch Statements, Enums & Tier Classification
//     Phase 2: Pass-by-Value vs Pass-by-Reference (&) vs Const Reference (const&)
//     Phase 3: Default Arguments & Function Overloading
//
//   LEVEL 2 — Applied Calculations, Recursion & Cohort Services
//     Phase 4: Range Loops, Accumulators & Threshold Filtering
//     Phase 5: Generic Gradebook / Score Analytics Helpers
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Single-value helpers : O(1) time, O(1) space
//   - Cohort loop helpers  : O(N) time, O(1) extra space
// ============================================================================

#include <algorithm>   // std::clamp
#include <cassert>     // assert()
#include <iostream>    // std::cout
#include <string>      // std::string
#include <vector>      // std::vector

// ============================================================================
// LEVEL 1 — FOUNDATIONS OF FUNCTIONS & CONTROL FLOW
// ============================================================================

// ----------------------------------------------------------------------------
// PHASE 1: Switch Statements & Tier Classification
// ----------------------------------------------------------------------------
// A `switch` jumps directly to matching integral/enum cases. Always include
// `return` or `break` in every case to prevent accidental fallthrough!
// ----------------------------------------------------------------------------

std::string classifyTier(int tier) {
    switch (tier) {
        case 1: return "Tier 1 - Beginner";
        case 2: return "Tier 2 - Intermediate";
        case 3: return "Tier 3 - Advanced";
        case 4: return "Tier 4 - Expert";
        default: return "Unknown Tier";
    }
}

// ----------------------------------------------------------------------------
// PHASE 2: Pass-by-Value vs Pass-by-Reference (&) vs Const Reference
// ----------------------------------------------------------------------------
//   1. Pass-by-value (`int x`): Makes a local COPY. Mutating `x` does NOT
//      affect the caller's variable. Best for small primitives (int, double).
//   2. Pass-by-reference (`int& x`): Binds directly to the caller's variable.
//      Mutating `x` updates the caller's variable in-place (zero copy).
//   3. Const reference (`const std::vector<int>& v`): Zero copy, read-only!
//      Always use `const&` for containers and strings you only read.
// ----------------------------------------------------------------------------

int projectScoreCopy(int currentScore, int bonus = 5) {
    return std::clamp(currentScore + bonus, 0, 100);
}

void applyScoreInPlace(int& score, int bonus) {
    score = std::clamp(score + bonus, 0, 100);
}

// ----------------------------------------------------------------------------
// PHASE 3: Function Overloading
// ----------------------------------------------------------------------------
// Multiple functions can share the same name if their parameter lists differ
// (different parameter count or types). The compiler picks the best match.
// ----------------------------------------------------------------------------

int totalMinutes(int sessions, int minutesPerSession) {
    return sessions * minutesPerSession;
}

double totalMinutes(double hours) {
    return hours * 60.0;
}

// ============================================================================
// LEVEL 2 — APPLIED ANALYTICS & COHORT HELPERS
// ============================================================================

// ----------------------------------------------------------------------------
// PHASE 4 & 5: Range Loops, Progress Percentage & Threshold Counting
// ----------------------------------------------------------------------------

double percentageChange(int baseline, int current) {
    if (baseline <= 0) return 0.0;
    return (static_cast<double>(current - baseline) / baseline) * 100.0;
}

int countPassingScores(const std::vector<int>& scores, int passThreshold) {
    int count = 0;
    for (int s : scores) {
        if (s >= passThreshold) ++count;
    }
    return count;
}

bool isTargetMet(int currentScore, int targetScore) {
    return currentScore >= targetScore;
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of Pass-by-Value vs Pass-by-Reference:
//   1. `int score = 74;`
//   2. `int projected = projectScoreCopy(score);`
//      - `currentScore` is a COPY of `score` (74). Default `bonus` = 5.
//      - `clamp(79, 0, 100)` returns 79.
//      - Caller's `score` is STILL 74!
//   3. `applyScoreInPlace(score, 6);`
//      - Parameter `int& score` is an ALIAS to caller's `score`.
//      - `score = clamp(74 + 6, 0, 100)` mutates caller's `score` to 80!
//   4. `percentageChange(70, 80)`:
//      - `(80 - 70) / 70.0 * 100.0` = `14.2857%`.
// ============================================================================

void runTracedTests() {
    std::cout << "\n--- [Level 2 | Phase 6] Traced Examples & Self-Tests ---\n";

    int score = 74;
    int projected = projectScoreCopy(score); // Uses default bonus = 5
    assert(projected == 79);
    assert(score == 74); // Original unchanged!

    applyScoreInPlace(score, 6);
    assert(score == 80); // Original mutated in-place!

    assert(classifyTier(2) == "Tier 2 - Intermediate");
    assert(totalMinutes(4, 45) == 180);
    assert(totalMinutes(1.5) == 90.0);
    assert(countPassingScores({65, 75, 82, 70, 90}, 75) == 3);
    assert(isTargetMet(score, 80) == true);

    std::cout << "Score after in-place +6: " << score
              << " | Tier: " << classifyTier(2) << "\n";
    std::cout << "All syntax & function assertions passed!\n";
}

int main() {
    std::cout << "====================================================\n";
    std::cout << " 00_01: C++ Syntax, Functions & References (2 Levels)\n";
    std::cout << "====================================================\n";

    runTracedTests();
    return 0;
}
