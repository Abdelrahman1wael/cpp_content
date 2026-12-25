// ============================================================================
// 04. Set Algebra, Number Bases & ASCII Built-ins — Deep C++17 Guide
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Foundations of Sets & Number Bases
//     Phase 1: std::set Insertion, Membership (`count`) & Disjoint Check
//     Phase 2: Binary Representation with `std::bitset<N>`
//     Phase 3: Octal (`std::oct`), Hex (`std::hex`) & ASCII (`ord`/`chr`)
//
//   LEVEL 2 — Sorted Set Algebra (<algorithm>)
//     Phase 4: `std::set_union` & `std::set_intersection`
//     Phase 5: `std::set_difference` & `std::set_symmetric_difference`
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Set insert / count               : O(log N)
//   - set_union / intersection / diff  : O(N + M) linear merge on sorted sets
// ============================================================================

#include <algorithm>   // std::set_union, std::set_intersection, std::set_difference, std::set_symmetric_difference
#include <bitset>      // std::bitset
#include <cassert>     // assert()
#include <iostream>    // std::cout
#include <iterator>    // std::inserter
#include <set>         // std::set
#include <string>      // std::string

// ============================================================================
// LEVEL 1 — DISJOINT CHECK & BASE CONVERSIONS
// ============================================================================

bool areSetsDisjoint(const std::set<std::string>& a, const std::set<std::string>& b) {
    // Iterate over the smaller set for optimal O(min(N, M) * log max(N, M))
    const auto& small = (a.size() <= b.size()) ? a : b;
    const auto& large = (a.size() <= b.size()) ? b : a;
    for (const auto& el : small) {
        if (large.count(el)) return false;
    }
    return true;
}

// ============================================================================
// LEVEL 2 — SORTED SET ALGEBRA
// ============================================================================
// Note: `std::set_union`, `std::set_intersection`, `std::set_difference`, and
// `std::set_symmetric_difference` work on ANY sorted ranges (vector or set)!
// Pass `std::inserter(out, out.begin())` when writing into a `std::set`.
// ============================================================================

std::set<std::string> setUnion(const std::set<std::string>& a, const std::set<std::string>& b) {
    std::set<std::string> out;
    std::set_union(a.begin(), a.end(), b.begin(), b.end(), std::inserter(out, out.begin()));
    return out;
}

std::set<std::string> setIntersection(const std::set<std::string>& a, const std::set<std::string>& b) {
    std::set<std::string> out;
    std::set_intersection(a.begin(), a.end(), b.begin(), b.end(), std::inserter(out, out.begin()));
    return out;
}

std::set<std::string> setDifference(const std::set<std::string>& a, const std::set<std::string>& b) {
    std::set<std::string> out;
    std::set_difference(a.begin(), a.end(), b.begin(), b.end(), std::inserter(out, out.begin()));
    return out;
}

std::set<std::string> setSymmetricDiff(const std::set<std::string>& a, const std::set<std::string>& b) {
    std::set<std::string> out;
    std::set_symmetric_difference(a.begin(), a.end(), b.begin(), b.end(),
                                  std::inserter(out, out.begin()));
    return out;
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace on `x = {"apple", "pear"}` and `y = {"google", "pear"}`:
//   - `setUnion(x, y)`         -> `{"apple", "google", "pear"}` (all unique)
//   - `setIntersection(x, y)`  -> `{"pear"}`                    (in BOTH)
//   - `setDifference(x, y)`    -> `{"apple"}`                   (in x, NOT in y)
//   - `setSymmetricDiff(x, y)` -> `{"apple", "google"}`         (in exactly ONE)
//
// Trace of `std::bitset<8>(36)`:
//   - 36 = 32 + 4 = 2^5 + 2^2 -> bits 5 and 2 are 1 -> `"00100100"`.
//   - `bin36.count()` == 2 (number of set bits).
// ============================================================================

int main() {
    std::cout << "=== 04: Set Algebra & Bases (2 Levels) ===\n";

    std::set<std::string> x = {"apple", "pear"};
    std::set<std::string> y = {"google", "pear"};

    assert(areSetsDisjoint({"apple"}, {"google"}) == true);
    assert(areSetsDisjoint(x, y) == false);
    assert((setUnion(x, y) == std::set<std::string>{"apple", "google", "pear"}));
    assert((setIntersection(x, y) == std::set<std::string>{"pear"}));
    assert((setDifference(x, y) == std::set<std::string>{"apple"}));
    assert((setSymmetricDiff(x, y) == std::set<std::string>{"apple", "google"}));

    std::bitset<8> bin36(36);
    assert(bin36.to_string() == "00100100" && bin36.count() == 2);
    assert(static_cast<int>('h') == 104 && static_cast<char>(104) == 'h');

    std::cout << "Bin(36)=" << bin36 << " | Oct(12)=" << std::oct << 12
              << " | Hex(255)=" << std::hex << 255 << std::dec
              << " | ASCII('h')=" << static_cast<int>('h') << "\n";
    std::cout << "All set algebra & base assertions passed!\n";
    return 0;
}
