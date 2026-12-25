// ============================================================================
// D10. 2D Prefix Sum — Integral Image, Box Blur, 2D Kadane & Submatrix Target
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> D Prefix & Suffix
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <limits>, <unordered_map>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — 2D Inclusion-Exclusion & Integral Image Box Filter
//     Phase 1: 1-Padded 2D Prefix Sum (O(R*C) Build, O(1) Subrectangle Query)
//     Phase 2: Matrix Block Sum / 2D Box Blur Filter in O(R * C)
//
//   LEVEL 2 — 2D Binary Search, 2D Kadane & Submatrix Sum Target
//     Phase 3: Max Square Side with Sum <= Threshold & All-Ones Square Check
//     Phase 4: Maximum Sum Subrectangle (2D Kadane in O(R^2 * C))
//     Phase 5: Count Submatrices Summing to Target (O(R^2 * C))
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Subrectangle Sum / Box Blur : O(R * C) build, O(1) per query
//   - 2D Kadane / Target Count    : O(R^2 * C) time
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <limits>
#include <unordered_map>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: 2D INCLUSION-EXCLUSION (INTEGRAL IMAGE)
// ============================================================================
// Inclusion-Exclusion Geometry:
//   +-----------+-----------+
//   | P[r1][c1] |           |
//   +-----------+-----------+  <-- subtract P[r1][c2+1] (top strip)
//   |           |  QUERY    |  <-- subtract P[r2+1][c1] (left strip)
//   |           | [r1..r2]  |  <-- add back P[r1][c1]   (subtracted twice!)
//   +-----------+-----------+
//   sum = P[r2+1][c2+1] - P[r1][c2+1] - P[r2+1][c1] + P[r1][c1]

class IntegralImage2D {
public:
    explicit IntegralImage2D(const std::vector<std::vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return;
        rows_ = grid.size();
        cols_ = grid[0].size();
        p_.assign(rows_ + 1, std::vector<long long>(cols_ + 1, 0));

        for (size_t r = 1; r <= rows_; ++r) {
            for (size_t c = 1; c <= cols_; ++c) {
                p_[r][c] = grid[r - 1][c - 1] + p_[r - 1][c] +
                           p_[r][c - 1] - p_[r - 1][c - 1];
            }
        }
    }

    // 0-based inclusive subrectangle [r1..r2] x [c1..c2] in O(1)
    long long sumRect0Based(size_t r1, size_t c1, size_t r2, size_t c2) const {
        assert(r1 <= r2 && r2 < rows_ && c1 <= c2 && c2 < cols_);
        return p_[r2 + 1][c2 + 1] - p_[r1][c2 + 1] -
               p_[r2 + 1][c1] + p_[r1][c1];
    }

    double meanRect0Based(size_t r1, size_t c1, size_t r2, size_t c2) const {
        long long area = static_cast<long long>((r2 - r1 + 1) * (c2 - c1 + 1));
        return static_cast<double>(sumRect0Based(r1, c1, r2, c2)) /
               static_cast<double>(area);
    }

    size_t rows() const { return rows_; }
    size_t cols() const { return cols_; }

private:
    size_t rows_ = 0;
    size_t cols_ = 0;
    std::vector<std::vector<long long>> p_;
};

// ============================================================================
// LEVEL 1 — PHASE 2: MATRIX BLOCK SUM / 2D BOX BLUR (O(R * C))
// ============================================================================
// Given `mat` and radius `k`, replace each cell `(r, c)` with the sum of all
// cells `(i, j)` where `|i - r| <= k` and `|j - c| <= k`.
// Using `IntegralImage2D`, every cell's box sum takes O(1) -> O(R * C) total!

std::vector<std::vector<long long>> matrixBlockSum(
    const std::vector<std::vector<int>>& mat, int k) {
    if (mat.empty() || mat[0].empty()) return {};
    IntegralImage2D ii(mat);
    const int R = static_cast<int>(ii.rows());
    const int C = static_cast<int>(ii.cols());

    std::vector<std::vector<long long>> out(
        static_cast<size_t>(R), std::vector<long long>(static_cast<size_t>(C), 0));

    for (int r = 0; r < R; ++r) {
        size_t r1 = static_cast<size_t>(std::max(0, r - k));
        size_t r2 = static_cast<size_t>(std::min(R - 1, r + k));
        for (int c = 0; c < C; ++c) {
            size_t c1 = static_cast<size_t>(std::max(0, c - k));
            size_t c2 = static_cast<size_t>(std::min(C - 1, c + k));
            out[static_cast<size_t>(r)][static_cast<size_t>(c)] =
                ii.sumRect0Based(r1, c1, r2, c2);
        }
    }
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 3: MAX SQUARE WITH SUM <= THRESHOLD & ALL-ONES SQUARE
// ============================================================================

// [MEDIUM-1] Largest square side `s` whose cell sum <= `threshold`:
// Exploits monotonic property: if a `s x s` square has sum <= threshold, any
// smaller square inside it also does (for non-negative matrices).
// Checks each `(r, c)` as the bottom-right corner and tries growing `best + 1`
// in O(R * C) total time!
size_t maxSquareSideAtMost(const std::vector<std::vector<int>>& mat,
                           long long threshold) {
    if (mat.empty() || mat[0].empty()) return 0;
    IntegralImage2D ii(mat);
    const size_t R = ii.rows();
    const size_t C = ii.cols();

    size_t best = 0;
    for (size_t r = 0; r < R; ++r) {
        for (size_t c = 0; c < C; ++c) {
            size_t nextSide = best + 1;
            if (r + 1 >= nextSide && c + 1 >= nextSide) {
                long long s = ii.sumRect0Based(r + 1 - nextSide,
                                               c + 1 - nextSide, r, c);
                if (s <= threshold) {
                    best = nextSide;
                }
            }
        }
    }
    return best;
}

// [MEDIUM-2] Area of the largest square of all `1`s in a binary matrix
// using `IntegralImage2D`: a `side x side` square is all 1s iff `sum == side*side`.
size_t maxAllOnesSquareArea(const std::vector<std::vector<int>>& binGrid) {
    if (binGrid.empty() || binGrid[0].empty()) return 0;
    IntegralImage2D ii(binGrid);
    const size_t R = ii.rows();
    const size_t C = ii.cols();

    size_t best = 0;
    for (size_t r = 0; r < R; ++r) {
        for (size_t c = 0; c < C; ++c) {
            size_t nextSide = best + 1;
            if (r + 1 >= nextSide && c + 1 >= nextSide) {
                long long ones = ii.sumRect0Based(r + 1 - nextSide,
                                                  c + 1 - nextSide, r, c);
                if (ones == static_cast<long long>(nextSide * nextSide)) {
                    best = nextSide;
                }
            }
        }
    }
    return best * best;
}

// ============================================================================
// LEVEL 2 — PHASE 4: 2D KADANE (MAXIMUM SUM SUBRECTANGLE IN O(R^2 * C))
// ============================================================================
// Fix top row `top` and bottom row `bot` (`0 <= top <= bot < R`).
// Accumulate `colSum[c] += grid[bot][c]` as `bot` expands downward.
// Now `colSum` is a 1D array of column sums between `top..bot`: running 1D
// Kadane on `colSum` finds the best `[left..right]` for that row band!
// Complexity: O(R^2 * C) time, O(C) extra space.

long long maxSubmatrixSum(const std::vector<std::vector<int>>& grid) {
    assert(!grid.empty() && !grid[0].empty());
    const size_t R = grid.size();
    const size_t C = grid[0].size();
    long long best = std::numeric_limits<long long>::min();

    for (size_t top = 0; top < R; ++top) {
        std::vector<long long> colSum(C, 0);
        for (size_t bot = top; bot < R; ++bot) {
            for (size_t c = 0; c < C; ++c) {
                colSum[c] += grid[bot][c];
            }
            // 1D Kadane on colSum
            long long cur = colSum[0];
            long long bandBest = colSum[0];
            for (size_t c = 1; c < C; ++c) {
                cur = std::max(colSum[c], cur + colSum[c]);
                bandBest = std::max(bandBest, cur);
            }
            best = std::max(best, bandBest);
        }
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 5: COUNT SUBMATRICES SUMMING TO TARGET (LEETCODE 1074)
// ============================================================================
// Same row-band compression `[top..bot]` -> `colSum[c]`, then run 1D
// "Subarray Sum Equals K" (`prefixFreq`) across `colSum` in O(R^2 * C)!

int countSubmatricesWithSum(const std::vector<std::vector<int>>& grid,
                            int target) {
    if (grid.empty() || grid[0].empty()) return 0;
    const size_t R = grid.size();
    const size_t C = grid[0].size();
    int total = 0;

    for (size_t top = 0; top < R; ++top) {
        std::vector<long long> colSum(C, 0);
        for (size_t bot = top; bot < R; ++bot) {
            for (size_t c = 0; c < C; ++c) {
                colSum[c] += grid[bot][c];
            }
            std::unordered_map<long long, int> prefFreq;
            prefFreq.reserve(C + 1);
            prefFreq[0] = 1;
            long long running = 0;
            for (size_t c = 0; c < C; ++c) {
                running += colSum[c];
                if (auto it = prefFreq.find(running - target);
                    it != prefFreq.end()) {
                    total += it->second;
                }
                ++prefFreq[running];
            }
        }
    }
    return total;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced 2D Prefix Heatmap ===\n";
    // Grid:
    //   [5, 6, 7]
    //   [8, 9, 4]
    //   [6, 7, 10]
    // Query 0-based (1,1)..(2,2) -> 9 + 4 + 7 + 10 = 30
    IntegralImage2D ii({{5, 6, 7}, {8, 9, 4}, {6, 7, 10}});
    std::cout << "  Sub-rectangle (1,1)..(2,2) sum = "
              << ii.sumRect0Based(1, 1, 2, 2)
              << ", mean = " << ii.meanRect0Based(1, 1, 2, 2) << "\n";

    std::cout << "\n=== Phase 6B: Traced 2D Kadane ===\n";
    // Grid:
    //   [ 1,  2, -1, -4, -20]
    //   [-8, -3,  4,  2,   1]
    //   [ 3,  8, 10,  1,   3]
    //   [-4, -1,  1,  7,  -6]
    // Optimal band rows [1..3], cols [1..3]: (-3+4+2)+(8+10+1)+(-1+1+7) = 29!
    long long best2d = maxSubmatrixSum({
        {1, 2, -1, -4, -20},
        {-8, -3, 4, 2, 1},
        {3, 8, 10, 1, 3},
        {-4, -1, 1, 7, -6}
    });
    std::cout << "  Max submatrix sum = " << best2d << "\n";
}

void runSelfTests() {
    // Phase 1 tests
    IntegralImage2D ii({{5, 6, 7}, {8, 9, 4}, {6, 7, 10}});
    assert(ii.sumRect0Based(1, 1, 2, 2) == 30);
    assert(ii.sumRect0Based(0, 0, 2, 2) == 62);

    // Phase 2 tests: Matrix Block Sum
    auto blur = matrixBlockSum({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}, 1);
    assert((blur[0] == std::vector<long long>{12, 21, 16}));
    assert((blur[1] == std::vector<long long>{27, 45, 33}));
    assert((blur[2] == std::vector<long long>{24, 39, 28}));

    // Phase 3 tests: Max square <= threshold & All-Ones square
    assert(maxSquareSideAtMost({{1, 1, 3, 2, 4, 3, 2},
                                {1, 1, 3, 2, 4, 3, 2},
                                {1, 1, 3, 2, 4, 3, 2}}, 4) == 2);
    assert(maxAllOnesSquareArea({{1, 0, 1, 0, 0},
                                 {1, 0, 1, 1, 1},
                                 {1, 1, 1, 1, 1},
                                 {1, 0, 0, 1, 0}}) == 4);

    // Phase 4 tests: 2D Kadane
    assert(maxSubmatrixSum({{1, 2, -1, -4, -20},
                            {-8, -3, 4, 2, 1},
                            {3, 8, 10, 1, 3},
                            {-4, -1, 1, 7, -6}}) == 29);

    // Phase 5 tests: Count submatrices with sum == target
    assert(countSubmatricesWithSum({{0, 1, 0}, {1, 1, 1}, {0, 1, 0}}, 0) == 4);
    assert(countSubmatricesWithSum({{1, -1}, {-1, 1}}, 0) == 5);

    std::cout << "\n[PASS] All D10 2D prefix-sum assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
