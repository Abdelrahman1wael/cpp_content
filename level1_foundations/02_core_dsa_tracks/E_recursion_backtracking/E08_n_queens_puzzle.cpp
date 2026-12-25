// ============================================================================
// E08. Constraint Backtracking — N-Queens (Arrays, Bitmask) & Sudoku Solver
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> E Recursion & Backtracking
// Standard: C++17 (<cassert>, <cstddef>, <cstdint>, <iostream>, <string>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — N-Queens Diagonal Geometry & Board Enumeration
//     Phase 1: O(1) Conflict Arrays (`col`, `r - c + n`, `r + c`) & Counting
//     Phase 2: Enumerating All Valid `N x N` Board Configurations
//
//   LEVEL 2 — Bitmask N-Queens, Mirror Symmetry & 9x9 Sudoku Solver
//     Phase 3: Bitmask N-Queens (`avail & -avail` + Diagonal Bit-Shifts)
//     Phase 4: Left-Right Mirror Symmetry Halving Optimization
//     Phase 5: 9x9 Sudoku Backtracking with O(1) Row/Col/Box Bitmasks
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - N-Queens : O(N!) worst-case, heavily pruned by O(1) conflict masks
//   - Sudoku   : Backtracking with O(1) constraint checks per cell
// ============================================================================

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: N-QUEENS CONFLICT ARRAYS & BOARD ENUMERATION
// ============================================================================
// Placing 1 queen per row (`row = 0 .. N - 1`) eliminates row conflicts.
// For any cell `(r, c)`:
//   - Same column      : `col[c]`
//   - Main diagonal \  : `r - c` is constant! Shift by `N - 1` -> `[0 .. 2N - 2]`
//   - Anti-diagonal /  : `r + c` is constant! Range `[0 .. 2N - 2]`

void countQueensHelper(int row, int n, std::vector<bool>& col,
                       std::vector<bool>& d1, std::vector<bool>& d2,
                       int& count) {
    if (row == n) {
        ++count;
        return;
    }
    for (int c = 0; c < n; ++c) {
        size_t id1 = static_cast<size_t>(row - c + n - 1);
        size_t id2 = static_cast<size_t>(row + c);
        if (col[static_cast<size_t>(c)] || d1[id1] || d2[id2]) continue;

        col[static_cast<size_t>(c)] = d1[id1] = d2[id2] = true;
        countQueensHelper(row + 1, n, col, d1, d2, count);
        col[static_cast<size_t>(c)] = d1[id1] = d2[id2] = false;
    }
}

// [SIMPLE-1] Count all valid N-Queens solutions.
int countNQueens(int n) {
    if (n <= 0) return 0;
    int count = 0;
    std::vector<bool> col(static_cast<size_t>(n), false);
    std::vector<bool> d1(static_cast<size_t>(2 * n), false);
    std::vector<bool> d2(static_cast<size_t>(2 * n), false);
    countQueensHelper(0, n, col, d1, d2, count);
    return count;
}

// [MEDIUM-1] Enumerate all valid `N x N` board strings (`'.'` and `'Q'`).
void boardsHelper(int row, int n, std::vector<bool>& col,
                  std::vector<bool>& d1, std::vector<bool>& d2,
                  std::vector<std::string>& board,
                  std::vector<std::vector<std::string>>& out) {
    if (row == n) {
        out.push_back(board);
        return;
    }
    for (int c = 0; c < n; ++c) {
        size_t id1 = static_cast<size_t>(row - c + n - 1);
        size_t id2 = static_cast<size_t>(row + c);
        if (col[static_cast<size_t>(c)] || d1[id1] || d2[id2]) continue;

        col[static_cast<size_t>(c)] = d1[id1] = d2[id2] = true;
        board[static_cast<size_t>(row)][static_cast<size_t>(c)] = 'Q';
        boardsHelper(row + 1, n, col, d1, d2, board, out);
        board[static_cast<size_t>(row)][static_cast<size_t>(c)] = '.';
        col[static_cast<size_t>(c)] = d1[id1] = d2[id2] = false;
    }
}

std::vector<std::vector<std::string>> solveAllNQueensBoards(int n) {
    std::vector<std::vector<std::string>> out;
    if (n <= 0) return out;
    std::vector<bool> col(static_cast<size_t>(n), false);
    std::vector<bool> d1(static_cast<size_t>(2 * n), false);
    std::vector<bool> d2(static_cast<size_t>(2 * n), false);
    std::vector<std::string> board(static_cast<size_t>(n),
                                   std::string(static_cast<size_t>(n), '.'));
    boardsHelper(0, n, col, d1, d2, board, out);
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 3: BITMASK N-QUEENS (ZERO ALLOCATION & ULTRA-FAST)
// ============================================================================
// For `N <= 31`, represent `cols`, `diag1`, and `diag2` as `uint32_t` bitmasks:
//   - `avail = allMask & ~(cols | d1 | d2)` has 1s at every safe column!
//   - Isolate lowest safe bit: `uint32_t bit = avail & (~avail + 1U);`
//   - Clear that bit: `avail ^= bit;`
//   - Advance to next row:
//       * `cols | bit`
//       * `(d1 | bit) << 1` (main diagonals shift 1 column right on next row!)
//       * `(d2 | bit) >> 1` (anti-diagonals shift 1 column left on next row!)

void bitmaskQueensHelper(uint32_t allMask, uint32_t cols, uint32_t d1,
                         uint32_t d2, int& count) {
    if (cols == allMask) {
        ++count;
        return;
    }
    uint32_t avail = allMask & ~(cols | d1 | d2);
    while (avail != 0) {
        uint32_t bit = avail & (~avail + 1U);
        avail ^= bit;
        bitmaskQueensHelper(allMask, cols | bit, (d1 | bit) << 1U,
                            (d2 | bit) >> 1U, count);
    }
}

int countNQueensBitmask(int n) {
    if (n <= 0) return 0;
    assert(n <= 31);
    uint32_t allMask = (uint32_t{1} << n) - 1U;
    int count = 0;
    bitmaskQueensHelper(allMask, 0, 0, 0, count);
    return count;
}

// ============================================================================
// LEVEL 2 — PHASE 4: MIRROR SYMMETRY HALVING OPTIMIZATION
// ============================================================================
// Every N-Queens board has a vertical mirror image (reflecting column `c` to
// `N - 1 - c`). So at `row == 0`:
//   - Try columns `0 .. (N / 2) - 1` and MULTIPLY their count by 2!
//   - If `N` is odd, run the single center column `N / 2` once (unmultiplied).
// Cuts the search tree roughly in HALF!

int countNQueensSymmetric(int n) {
    if (n <= 0) return 0;
    if (n == 1) return 1;
    assert(n <= 31);

    uint32_t allMask = (uint32_t{1} << n) - 1U;
    int halfCount = 0;
    for (int c = 0; c < n / 2; ++c) {
        uint32_t bit = uint32_t{1} << c;
        bitmaskQueensHelper(allMask, bit, bit << 1U, bit >> 1U, halfCount);
    }
    int total = halfCount * 2;

    if (n % 2 == 1) {
        int midCount = 0;
        uint32_t bit = uint32_t{1} << (n / 2);
        bitmaskQueensHelper(allMask, bit, bit << 1U, bit >> 1U, midCount);
        total += midCount;
    }
    return total;
}

// ============================================================================
// LEVEL 2 — PHASE 5: 9X9 SUDOKU SOLVER WITH O(1) BITMASK CONSTRAINTS
// ============================================================================
// Each row `0..8`, col `0..8`, and 3x3 box `(r / 3) * 3 + (c / 3)` stores a
// 9-bit mask of already-placed digits `1..9`.
// Checking whether digit `d` is valid at `(r, c)` takes ONE bitwise `&`!

class SudokuSolver {
public:
    bool solve(std::vector<std::vector<int>>& board) {
        assert(board.size() == 9 && board[0].size() == 9);
        rowMask_.fill(0);
        colMask_.fill(0);
        boxMask_.fill(0);
        empties_.clear();

        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                int val = board[static_cast<size_t>(r)][static_cast<size_t>(c)];
                if (val == 0) {
                    empties_.emplace_back(r, c);
                } else {
                    uint16_t bit = static_cast<uint16_t>(1U << (val - 1));
                    int b = boxIndex(r, c);
                    if ((rowMask_[r] & bit) || (colMask_[c] & bit) ||
                        (boxMask_[b] & bit)) {
                        return false; // Invalid initial board
                    }
                    rowMask_[r] |= bit;
                    colMask_[c] |= bit;
                    boxMask_[b] |= bit;
                }
            }
        }
        return backtrack(board, 0);
    }

private:
    std::array<uint16_t, 9> rowMask_{};
    std::array<uint16_t, 9> colMask_{};
    std::array<uint16_t, 9> boxMask_{};
    std::vector<std::pair<int, int>> empties_;

    static int boxIndex(int r, int c) { return (r / 3) * 3 + (c / 3); }

    bool backtrack(std::vector<std::vector<int>>& board, size_t idx) {
        if (idx == empties_.size()) return true;
        auto [r, c] = empties_[idx];
        int b = boxIndex(r, c);
        uint16_t used = rowMask_[r] | colMask_[c] | boxMask_[b];

        for (int d = 1; d <= 9; ++d) {
            uint16_t bit = static_cast<uint16_t>(1U << (d - 1));
            if (used & bit) continue;

            board[static_cast<size_t>(r)][static_cast<size_t>(c)] = d;
            rowMask_[r] |= bit;
            colMask_[c] |= bit;
            boxMask_[b] |= bit;

            if (backtrack(board, idx + 1)) return true;

            board[static_cast<size_t>(r)][static_cast<size_t>(c)] = 0;
            rowMask_[r] ^= bit;
            colMask_[c] ^= bit;
            boxMask_[b] ^= bit;
        }
        return false;
    }
};

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced 4-Queens Solutions ===\n";
    // Solution 1: cols [1, 3, 0, 2]
    // Solution 2: cols [2, 0, 3, 1]
    auto boards = solveAllNQueensBoards(4);
    std::cout << "  Total 4-Queens boards: " << boards.size() << "\n";
    for (size_t i = 0; i < boards.size(); ++i) {
        std::cout << "  Board #" << (i + 1) << ":\n";
        for (const auto& row : boards[i]) {
            std::cout << "    " << row << "\n";
        }
    }
}

void runSelfTests() {
    // Phase 1..4 tests: Known N-Queens counts for N = 1..10
    const int expected[11] = {0, 1, 0, 0, 2, 10, 4, 40, 92, 352, 724};
    for (int n = 1; n <= 10; ++n) {
        assert(countNQueens(n) == expected[n]);
        assert(countNQueensBitmask(n) == expected[n]);
        assert(countNQueensSymmetric(n) == expected[n]);
    }
    assert(solveAllNQueensBoards(4).size() == 2);

    // Phase 5 tests: 9x9 Sudoku Solver
    std::vector<std::vector<int>> sudoku = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };
    SudokuSolver solver;
    assert(solver.solve(sudoku));
    assert(sudoku[0][2] == 4 && sudoku[8][8] == 9);

    std::cout << "\n[PASS] All E08 N-Queens & Sudoku assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
