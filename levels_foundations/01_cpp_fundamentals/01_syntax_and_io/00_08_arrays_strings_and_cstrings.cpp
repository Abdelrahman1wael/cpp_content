// ============================================================================
// 00_08. Fixed Arrays, std::array, C-Strings & C++17 std::string_view
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — C-Arrays, std::array & C-Strings
//     Phase 1: Raw C-Arrays `int a[5]` vs Bounds-Safe `std::array<int, 5>`
//     Phase 2: Null-Terminated C-Strings (`'\0'`), `strlen` & Buffer Overflow Pitfalls
//     Phase 3: Safe Bounds Checking (`.at()` vs `operator[]`)
//
//   LEVEL 2 — Zero-Copy String Views & 2D Grids
//     Phase 4: C++17 `std::string_view` (Zero-Allocation Read-Only Slicing!)
//     Phase 5: 2D Grid / Matrix Indexing & Row-Major Memory Layout
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - std::array / C-array random access : O(1)
//   - std::string_view::substr()         : O(1) (NO heap copy, unlike std::string::substr!)
// ============================================================================

#include <array>       // std::array
#include <cassert>     // assert()
#include <cstring>     // std::strlen
#include <iostream>    // std::cout
#include <stdexcept>   // std::out_of_range
#include <string>      // std::string
#include <string_view> // std::string_view

// ============================================================================
// LEVEL 1 — std::array & C-STRINGS
// ============================================================================
//
// WHY PREFER `std::array<T, N>` OVER `T arr[N]`?
//   1. `T arr[N]` silently decays to `T*` when passed to a function (loses size!).
//   2. `std::array<T, N>` knows its `.size()`, supports `==`, `.fill()`, and `.at()`.
//   3. Zero overhead compared to raw C-arrays!
// ============================================================================

int sumFixedArray(const std::array<int, 4>& arr) {
    int sum = 0;
    for (int x : arr) sum += x;
    return sum;
}

// ============================================================================
// LEVEL 2 — C++17 std::string_view & 2D ROW-MAJOR GRIDS
// ============================================================================
//
// `std::string_view` is just `{ const char* ptr, size_t length }` (16 bytes).
// Passing `std::string_view` avoids allocating a new `std::string` when passing
// string literals `"hello"` OR substrings!
//
// PITFALL: Never return a `std::string_view` pointing to a destroyed local
// `std::string` (dangling view)!
// ============================================================================

std::string_view extractTokenView(std::string_view full, size_t start, size_t len) {
    if (start >= full.size()) return {};
    return full.substr(start, len); // O(1) pointer+length adjustment, ZERO heap alloc!
}

int sumRowMajorGrid(const std::array<std::array<int, 3>, 2>& grid) {
    int total = 0;
    for (size_t r = 0; r < grid.size(); ++r) {
        for (size_t c = 0; c < grid[r].size(); ++c) {
            total += grid[r][c];
        }
    }
    return total;
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of `extractTokenView("2026-12-25", 5, 2)`:
//   - Original buffer: `"2026-12-25"` at address `P`, length 10.
//   - `full.substr(5, 2)` creates a `string_view{ ptr = P + 5, length = 2 }`.
//   - Zero `new`/`malloc` calls! Points directly at `"12"`.
// ============================================================================

int main() {
    std::cout << "=== 00_08: Arrays, C-Strings & string_view (2 Levels) ===\n";

    std::array<int, 4> nums = {10, 20, 30, 40};
    assert(nums.size() == 4 && sumFixedArray(nums) == 100);

    bool caughtOutOfRange = false;
    try {
        (void)nums.at(10); // Throws std::out_of_range instead of silent UB!
    } catch (const std::out_of_range&) {
        caughtOutOfRange = true;
    }
    assert(caughtOutOfRange);

    const char cstr[] = "ABC"; // 4 bytes in memory: 'A', 'B', 'C', '\0'
    assert(sizeof(cstr) == 4 && std::strlen(cstr) == 3);

    std::string_view month = extractTokenView("2026-12-25", 5, 2);
    assert(month == "12");

    std::array<std::array<int, 3>, 2> grid = {{{1, 2, 3}, {4, 5, 6}}};
    assert(sumRowMajorGrid(grid) == 21);

    std::cout << "All array, C-string & string_view assertions passed!\n";
    return 0;
}
