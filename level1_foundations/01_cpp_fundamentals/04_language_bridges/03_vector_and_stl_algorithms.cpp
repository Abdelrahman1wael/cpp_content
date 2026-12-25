// ============================================================================
// 03. Vector & STL Algorithm Built-ins — Deep C++17 Guide
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Core Vector Operations
//     Phase 1: Slicing, Filling, Resizing & Equality Comparison
//     Phase 2: Ascending/Descending Sort & Accumulate
//     Phase 3: 2D Matrix Construction & Traversal
//
//   LEVEL 2 — Binary Search & Missing STL Gems
//     Phase 4: `binary_search`, `lower_bound` (first >= x) & `upper_bound` (first > x)
//     Phase 5: `std::iota`, `std::rotate`, `std::unique` + `erase`
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - sort / unique-after-sort : O(N log N)
//   - binary_search / bounds   : O(log N) on sorted data
//   - iota / rotate / fill     : O(N)
// ============================================================================

#include <algorithm>   // sort, binary_search, lower_bound, upper_bound, unique, rotate, fill
#include <cassert>     // assert()
#include <iostream>    // std::cout
#include <numeric>     // std::accumulate, std::iota
#include <vector>      // std::vector

// ============================================================================
// LEVEL 1 — CORE VECTOR OPERATIONS
// ============================================================================

void demonstrateVectorBasics() {
    std::cout << "\n--- [Level 1 | Phase 1-3] Slice, Fill, Resize & 2D Matrix ---\n";
    std::vector<int> arr = {5, 2, 8, 3, 1};
    std::sort(arr.begin(), arr.end()); // {1, 2, 3, 5, 8}

    // Slicing [1..3) -> elements at index 1 and 2
    std::vector<int> sliced(arr.begin() + 1, arr.begin() + 3);
    std::vector<int> filled(5, 5);
    std::vector<int> resized = {1, 2, 3};
    resized.resize(5, 0);

    std::vector<std::vector<int>> mat = {{1, 2}, {3, 4}};
    std::cout << "sliced={" << sliced[0] << "," << sliced[1] << "}"
              << " | filled[0]=" << filled[0]
              << " | resized.size=" << resized.size()
              << " | mat[1][1]=" << mat[1][1] << "\n";
}

// ============================================================================
// LEVEL 2 — BINARY SEARCH & MISSING STL GEMS
// ============================================================================
//
// HOW `lower_bound` AND `upper_bound` DIFFER (on sorted `arr = {1, 2, 3, 3, 5, 8}`):
//   - `lower_bound(3)` -> iterator to FIRST element >= 3 (index 2, value 3)
//   - `upper_bound(3)` -> iterator to FIRST element >  3 (index 4, value 5)
//   - Count of `3`s    -> `upper_bound(3) - lower_bound(3)` = `4 - 2 = 2`!
// ============================================================================

size_t countOccurrencesSorted(const std::vector<int>& sorted, int target) {
    auto lo = std::lower_bound(sorted.begin(), sorted.end(), target);
    auto hi = std::upper_bound(sorted.begin(), sorted.end(), target);
    return static_cast<size_t>(hi - lo);
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of `std::iota` + `std::rotate` + `std::unique`:
//   1. `std::vector<int> seq(5); std::iota(seq.begin(), seq.end(), 10);`
//      - Writes 10, 11, 12, 13, 14 -> `seq = {10, 11, 12, 13, 14}`.
//   2. `std::rotate(seq.begin(), seq.begin() + 2, seq.end());`
//      - Middle iterator points to `12` (index 2).
//      - Moves `[12, 13, 14]` to front and `[10, 11]` to back -> `{12, 13, 14, 10, 11}`.
//   3. `std::unique` on sorted `{1, 1, 2, 3, 3}`:
//      - Compacts consecutive duplicates -> `{1, 2, 3, ?, ?}`, returns `newEnd` at index 3.
//      - `erase(newEnd, end())` trims the tail -> `{1, 2, 3}`.
// ============================================================================

int main() {
    std::cout << "=== 03: Vector & STL Algorithms (2 Levels) ===\n";
    demonstrateVectorBasics();

    std::vector<int> sorted = {1, 2, 3, 3, 5, 8};
    assert(std::binary_search(sorted.begin(), sorted.end(), 3));
    assert(!std::binary_search(sorted.begin(), sorted.end(), 4));
    assert(*std::lower_bound(sorted.begin(), sorted.end(), 4) == 5);
    assert(countOccurrencesSorted(sorted, 3) == 2);
    assert(std::accumulate(sorted.begin(), sorted.end(), 0) == 22);

    std::vector<int> desc = sorted;
    std::sort(desc.rbegin(), desc.rend());
    assert((desc == std::vector<int>{8, 5, 3, 3, 2, 1}));

    std::vector<int> seq(5);
    std::iota(seq.begin(), seq.end(), 10);
    std::rotate(seq.begin(), seq.begin() + 2, seq.end());
    assert((seq == std::vector<int>{12, 13, 14, 10, 11}));

    sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
    assert((sorted == std::vector<int>{1, 2, 3, 5, 8}));

    std::cout << "All vector & STL algorithm assertions passed!\n";
    return 0;
}
