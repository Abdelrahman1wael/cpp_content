// ============================================================================
// 03_03. Modern C++17: Exceptions, Custom Error Types & RAII Scope Guards
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Foundations of Exception Handling & RAII
//     Phase 1: Throwing & Catching by `const&` (`std::invalid_argument`)
//     Phase 2: Custom Exception Classes Inheriting `std::invalid_argument`
//     Phase 3: Stack Unwinding & Why RAII Guarantees Zero Resource Leaks
//
//   LEVEL 2 — Exception-Safe Batch Importer & Guard Pattern
//     Phase 4: Designing Non-Copyable RAII Resource Guards
//     Phase 5: Batch Validator That Isolates Failures Without Aborting
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Normal execution (no throw) : Zero overhead on modern C++17 compilers
//   - Batch validation of N items : O(N) time
// ============================================================================

#include <cassert>     // assert()
#include <iostream>    // std::cout
#include <stdexcept>   // std::invalid_argument
#include <string>      // std::string
#include <utility>     // std::pair
#include <vector>      // std::vector

// ============================================================================
// LEVEL 1 — FOUNDATIONS OF EXCEPTIONS & STACK UNWINDING
// ============================================================================
//
// GOLDEN RULES FOR C++ EXCEPTIONS:
//   1. Throw by VALUE, catch by CONST REFERENCE (`catch (const std::exception& e)`).
//      Catching by value slices derived exception types!
//   2. NEVER throw from a destructor (`~Class()`).
//   3. Always wrap locks, files, and memory in RAII objects so stack unwinding
//      cleans them up automatically when an exception is thrown.
// ============================================================================

class ValidationException : public std::invalid_argument {
public:
    explicit ValidationException(const std::string& msg)
        : std::invalid_argument(msg) {}
};

class ResourceLockGuard {
private:
    std::string resourceName;
    bool* activeFlag;

public:
    ResourceLockGuard(std::string name, bool* flag = nullptr)
        : resourceName(std::move(name)), activeFlag(flag) {
        if (activeFlag) *activeFlag = true;
    }

    ~ResourceLockGuard() {
        if (activeFlag) *activeFlag = false;
    }

    ResourceLockGuard(const ResourceLockGuard&) = delete;
    ResourceLockGuard& operator=(const ResourceLockGuard&) = delete;
};

void validateAndRecord(int tier, int score, bool* lockFlag = nullptr) {
    ResourceLockGuard guard("WriteChannel", lockFlag);
    if (tier < 1 || tier > 5) {
        throw ValidationException("Tier must be between 1 and 5.");
    }
    if (score < 0 || score > 100) {
        throw ValidationException("Score must be between 0 and 100.");
    }
    // `guard` releases lock on normal return OR if an exception was thrown!
}

// ============================================================================
// LEVEL 2 — EXCEPTION-SAFE BATCH IMPORTER SERVICE
// ============================================================================

struct BatchResult {
    int accepted = 0;
    int rejected = 0;
    std::vector<std::string> errors;
};

BatchResult batchImportRecords(const std::vector<std::pair<int, int>>& records) {
    BatchResult res;
    for (const auto& [tier, score] : records) {
        try {
            validateAndRecord(tier, score);
            ++res.accepted;
        } catch (const ValidationException& ex) {
            ++res.rejected;
            res.errors.emplace_back(ex.what());
        }
    }
    return res;
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of Stack Unwinding when `validateAndRecord(7, 80, &isLocked)` is called:
//   1. `ResourceLockGuard guard("WriteChannel", &isLocked)` runs constructor:
//      - Sets `isLocked = true`.
//   2. `if (tier < 1 || tier > 5)` is TRUE (7 > 5) -> throws `ValidationException`.
//   3. C++ runtime unwinds the stack frame of `validateAndRecord`:
//      - Calls `~ResourceLockGuard()` BEFORE entering the `catch` block!
//      - `~ResourceLockGuard()` sets `isLocked = false`!
//   4. Control enters `catch (const ValidationException& ex)` with `isLocked == false`
//      — zero leaked locks!
// ============================================================================

void runTracedExceptionTests() {
    std::cout << "\n--- [Level 2 | Phase 6] Traced Exception & RAII Tests ---\n";

    bool isLocked = false;
    bool threw = false;
    try {
        validateAndRecord(7, 80, &isLocked);
    } catch (const ValidationException&) {
        threw = true;
    }
    assert(threw == true);
    assert(isLocked == false); // Proves RAII released lock during stack unwinding!

    auto summary = batchImportRecords({{2, 84}, {7, 80}, {3, 72}, {1, 120}});
    assert(summary.accepted == 2);
    assert(summary.rejected == 2);
    assert(summary.errors.size() == 2);

    std::cout << "Batch import -> Accepted: " << summary.accepted
              << ", Rejected: " << summary.rejected << "\n";
    std::cout << "All exception & RAII assertions passed!\n";
}

int main() {
    std::cout << "====================================================\n";
    std::cout << " 03_03: Exceptions & RAII Guards (2 Levels)\n";
    std::cout << "====================================================\n";

    runTracedExceptionTests();
    return 0;
}
