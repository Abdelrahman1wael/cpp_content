// ============================================================================
// 03_06. Modern C++17: <filesystem> & <numeric> Reductions (reduce / transform_reduce)
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | DEEP C++17 KNOWLEDGE GUIDE
//
//   LEVEL 1 — Portable Path Manipulation with std::filesystem
//     Phase 1: `fs::path` Composition (`/` operator) & Cross-Platform Separators
//     Phase 2: Inspecting `filename()`, `stem()`, `extension()`, `parent_path()`
//     Phase 3: Creating & Cleaning Temp Directories Safely (`create_directories`, `remove_all`)
//
//   LEVEL 2 — C++17 Numeric Reductions & Dot Product
//     Phase 4: `std::reduce` (Order-Independent Sum) vs `std::accumulate`
//     Phase 5: `std::transform_reduce` (Fused Map + Reduce / Dot Product)
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Path decomposition : O(path length)
//   - reduce / transform_reduce : O(N) time, O(1) extra space
// ============================================================================

#include <cassert>     // assert()
#include <filesystem>  // std::filesystem::path, exists, create_directories, remove_all
#include <fstream>     // std::ofstream
#include <iostream>    // std::cout
#include <numeric>     // std::reduce, std::transform_reduce
#include <vector>      // std::vector

namespace fs = std::filesystem;

// ============================================================================
// LEVEL 1 — PORTABLE std::filesystem::path
// ============================================================================
// Why use `fs::path` instead of `std::string` for file paths?
//   - `dir / "sub" / "file.txt"` automatically uses `\` on Windows and `/` on Linux!
//   - `.stem()`, `.extension()`, `.parent_path()` handle edge cases cleanly.
// ============================================================================

void demonstratePathDecomposition() {
    std::cout << "\n--- [Level 1 | Phase 1-2] fs::path Decomposition ---\n";
    fs::path p = fs::path("logs") / "2026" / "report_01.csv";
    std::cout << "Full      : " << p.generic_string() << "\n";
    std::cout << "Parent    : " << p.parent_path().generic_string() << "\n";
    std::cout << "Filename  : " << p.filename().string() << "\n";
    std::cout << "Stem      : " << p.stem().string() << "\n";
    std::cout << "Extension : " << p.extension().string() << "\n";
}

// ============================================================================
// LEVEL 2 — C++17 std::reduce & std::transform_reduce
// ============================================================================
//   - `std::accumulate` MUST execute strictly left-to-right.
//   - `std::reduce` allows out-of-order / parallel execution (for associative ops).
//   - `std::transform_reduce(a.begin(), a.end(), b.begin(), 0)` computes a
//     dot product `sum(a[i] * b[i])` in a SINGLE pass with zero temp vector!
// ============================================================================

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of `std::transform_reduce` dot product on `a = {2, 3, 4}`, `b = {10, 20, 30}`:
//   - i=0: `2 * 10 = 20`
//   - i=1: `3 * 20 = 60`  -> running sum = 80
//   - i=2: `4 * 30 = 120` -> running sum = 200
//   Returns `200` in O(N) time and O(1) space!
// ============================================================================

int main() {
    std::cout << "=== 03_06: std::filesystem & Numeric Reductions (2 Levels) ===\n";
    demonstratePathDecomposition();

    fs::path p("logs/2026/report_01.csv");
    assert(p.filename() == "report_01.csv");
    assert(p.stem() == "report_01");
    assert(p.extension() == ".csv");

    // Temp directory create + write + verify + cleanup
    fs::path tempDir = fs::path("temp_fs_demo") / "nested";
    fs::create_directories(tempDir);
    fs::path tempFile = tempDir / "data.txt";
    {
        std::ofstream out(tempFile);
        out << "ok\n";
    }
    assert(fs::exists(tempFile));
    fs::remove_all("temp_fs_demo");
    assert(!fs::exists("temp_fs_demo"));

    // C++17 reduce & transform_reduce
    std::vector<int> a = {2, 3, 4};
    std::vector<int> b = {10, 20, 30};
    assert(std::reduce(a.begin(), a.end(), 0) == 9);
    assert(std::transform_reduce(a.begin(), a.end(), b.begin(), 0) == 200);

    std::cout << "All filesystem & numeric reduction assertions passed!\n";
    return 0;
}
