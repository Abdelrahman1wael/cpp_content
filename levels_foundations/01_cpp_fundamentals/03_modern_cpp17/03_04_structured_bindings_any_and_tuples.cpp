// ============================================================================
// 03_04. Modern C++17: Structured Bindings, std::tuple & std::any
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | DEEP C++17 KNOWLEDGE GUIDE
//
//   LEVEL 1 — Tuples & C++17 Structured Bindings
//     Phase 1: `std::tuple`, `std::make_tuple`, `std::tie` & `std::ignore`
//     Phase 2: C++17 Structured Bindings (`auto [a, b, c] = ...`)
//     Phase 3: Binding Maps & Structs by Reference (`auto& [k, v]`)
//
//   LEVEL 2 — `std::any` vs `std::variant` & Multi-Return Functions
//     Phase 4: Type-Safe Arbitrary Storage with `std::any` & `std::any_cast`
//     Phase 5: Returning Multiple Values Cleanly (`computeStats`)
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Tuple / Structured Binding access : O(1) compile-time offset
//   - computeStats(N elements)          : O(N) time, O(1) extra space
// ============================================================================

#include <any>         // std::any, std::any_cast, std::bad_any_cast
#include <cassert>     // assert()
#include <iostream>    // std::cout
#include <map>         // std::map
#include <string>      // std::string
#include <tuple>       // std::tuple, std::tie, std::ignore
#include <vector>      // std::vector

// ============================================================================
// LEVEL 1 & 2 — MULTI-RETURN TUPLES, STRUCTURED BINDINGS & std::any
// ============================================================================

std::tuple<int, int, double> computeMinMaxAvg(const std::vector<int>& nums) {
    if (nums.empty()) return {0, 0, 0.0};
    int mn = nums[0], mx = nums[0];
    long long sum = 0;
    for (int x : nums) {
        if (x < mn) mn = x;
        if (x > mx) mx = x;
        sum += x;
    }
    return {mn, mx, static_cast<double>(sum) / static_cast<double>(nums.size())};
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of Structured Bindings on `std::map::insert`:
//   - `map.insert({key, val})` returns `std::pair<iterator, bool>`.
//   - `auto [it, inserted] = scores.insert({"Alice", 95});`
//     1. `it` points to the inserted (or existing) `{"Alice", 95}` node.
//     2. `inserted` is `true` if newly inserted, `false` if `"Alice"` already existed!
// ============================================================================

int main() {
    std::cout << "=== 03_04: Structured Bindings, tuple & std::any (2 Levels) ===\n";

    // 1. Multi-return unpacked cleanly via C++17 structured bindings
    auto [mn, mx, avg] = computeMinMaxAvg({10, 20, 30, 40});
    assert(mn == 10 && mx == 40 && avg == 25.0);

    // 2. std::tie + std::ignore (pre-C++17 style, still useful to ignore fields)
    int onlyMin = 0;
    std::tie(onlyMin, std::ignore, std::ignore) = computeMinMaxAvg({5, 15, 25});
    assert(onlyMin == 5);

    // 3. Map insert & iteration with structured bindings
    std::map<std::string, int> scores;
    auto [it1, ok1] = scores.insert({"Alice", 90});
    auto [it2, ok2] = scores.insert({"Alice", 50}); // Key exists -> NOT overwritten!
    assert(ok1 == true && ok2 == false && it2->second == 90);

    for (auto& [name, score] : scores) score += 5; // Mutate value via auto&!
    assert(scores["Alice"] == 95);

    // 4. std::any (holds ANY copyable type; unlike variant, type set is open)
    std::any box = 42;
    assert(box.has_value() && std::any_cast<int>(box) == 42);
    box = std::string("DynamicPayload");
    assert(std::any_cast<std::string>(&box) != nullptr);
    assert(std::any_cast<int>(&box) == nullptr); // Wrong type -> nullptr!

    std::cout << "All structured-binding, tuple & std::any assertions passed!\n";
    return 0;
}
