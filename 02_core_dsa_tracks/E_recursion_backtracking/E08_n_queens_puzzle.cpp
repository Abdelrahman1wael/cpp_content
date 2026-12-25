// E8. Backtracking - N-Queens Cognitive Puzzle
// CerebraCare Context: Count valid N-Queens placements on an N x N board.
// Concepts: Column and diagonal conflict tracking
// Target Complexity: O(N!) worst case

#include <iostream>
#include <vector>

void solveNQueens(int row, int n, std::vector<bool>& col,
                  std::vector<bool>& d1, std::vector<bool>& d2, int& count) {
    if (row == n) { ++count; return; }
    for (int c = 0; c < n; ++c) {
        if (col[c] || d1[row - c + n] || d2[row + c]) continue;
        col[c] = d1[row - c + n] = d2[row + c] = true;
        solveNQueens(row + 1, n, col, d1, d2, count);
        col[c] = d1[row - c + n] = d2[row + c] = false;
    }
}

int main() {
    int n = 4, count = 0;
    std::vector<bool> col(n, false), d1(2 * n, false), d2(2 * n, false);
    solveNQueens(0, n, col, d1, d2, count);
    std::cout << "4-Queens solutions: " << count << "\n";
    return 0;
}
