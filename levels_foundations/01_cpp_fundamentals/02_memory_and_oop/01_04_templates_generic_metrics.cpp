// ============================================================================
// 01_04. C++ Templates — Generic Functions, Class Templates & Type Safety
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Foundations of Generic Programming
//     Phase 1: Why Templates Beat Macros & Duplicate Overloads
//     Phase 2: Function Templates (`template <typename T>`) & Type Deduction
//     Phase 3: Class Templates (`MetricBuffer<T>`)
//
//   LEVEL 2 — Generic Range Validators, Normalization & Instantiation Trace
//     Phase 4: Parameterized RangeValidator<T> (isInRange, normalizePercent)
//     Phase 5: Generic Stats Aggregator Across int & double Streams
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - clampMetric / isInRange / normalizePercent : O(1) time, O(1) space
//   - MetricBuffer<T>::average()                 : O(N) time
// ============================================================================

#include <cassert>     // assert()
#include <cmath>       // std::abs
#include <iostream>    // std::cout
#include <vector>      // std::vector

// ============================================================================
// LEVEL 1 — FOUNDATIONS OF GENERIC PROGRAMMING
// ============================================================================

template <typename T>
T clampValue(T value, T low, T high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

template <typename T>
class MetricBuffer {
private:
    std::vector<T> samples;

public:
    void add(const T& v) { samples.push_back(v); }
    size_t size() const { return samples.size(); }

    double average() const {
        if (samples.empty()) return 0.0;
        double sum = 0.0;
        for (const auto& s : samples) sum += static_cast<double>(s);
        return sum / static_cast<double>(samples.size());
    }
};

// ============================================================================
// LEVEL 2 — GENERIC RANGE VALIDATOR & NORMALIZATION
// ============================================================================

template <typename T>
class RangeValidator {
private:
    T minAllowed;
    T maxAllowed;

public:
    RangeValidator(T lo, T hi) : minAllowed(lo), maxAllowed(hi) {}

    bool isInRange(T value) const {
        return value >= minAllowed && value <= maxAllowed;
    }

    double normalizePercent(T value) const {
        if (maxAllowed <= minAllowed) return 0.0;
        T clamped = clampValue(value, minAllowed, maxAllowed);
        return (static_cast<double>(clamped - minAllowed) /
                static_cast<double>(maxAllowed - minAllowed)) * 100.0;
    }
};

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// How the compiler instantiates templates at compile time:
//   1. `RangeValidator<int> scoreVal(0, 100);`
//      - Compiler generates a concrete class `RangeValidator_int` with `int` fields.
//      - `scoreVal.normalizePercent(120)` -> clamps 120 to 100 -> `(100-0)/100 * 100 = 100.0%`.
//   2. `RangeValidator<double> tempVal(20.0, 60.0);`
//      - Compiler generates a separate class `RangeValidator_double`.
//      - `tempVal.normalizePercent(30.0)` -> `(30.0 - 20.0) / (60.0 - 20.0) * 100 = 25.0%`.
//   Zero runtime polymorphism overhead (no vtable, fully inlineable!).
// ============================================================================

void runTracedTemplateTests() {
    std::cout << "\n--- [Level 2 | Phase 6] Traced Template Tests ---\n";

    assert(clampValue(105, 0, 100) == 100);
    assert(clampValue(-3.5, 0.0, 10.0) == 0.0);

    RangeValidator<int> scoreVal(0, 100);
    assert(scoreVal.isInRange(82) == true);
    assert(scoreVal.isInRange(101) == false);
    assert(scoreVal.normalizePercent(120) == 100.0);

    RangeValidator<double> ratioVal(0.0, 4.0);
    assert(std::abs(ratioVal.normalizePercent(1.0) - 25.0) < 1e-9);

    MetricBuffer<double> buf;
    buf.add(10.0);
    buf.add(20.0);
    buf.add(30.0);
    assert(buf.average() == 20.0);

    std::cout << "Template average: " << buf.average()
              << " | Normalized 1.0/4.0: " << ratioVal.normalizePercent(1.0) << "%\n";
    std::cout << "All template assertions passed!\n";
}

int main() {
    std::cout << "====================================================\n";
    std::cout << " 01_04: C++ Templates & Generics (2 Levels)\n";
    std::cout << "====================================================\n";

    runTracedTemplateTests();
    return 0;
}
