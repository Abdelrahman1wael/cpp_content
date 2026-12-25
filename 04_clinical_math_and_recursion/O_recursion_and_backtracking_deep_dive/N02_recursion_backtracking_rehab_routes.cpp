// K02. Recursion & Backtracking Patterns
// CerebraCare Context: Demonstrate direct, indirect, and tail recursion,
//   recursive binary search on sorted motor scores, Tower of Hanoi, and N-Queens
//   constraint-satisfaction (analogous to conflict-free therapy room scheduling).
// Concepts: Direct/indirect/tail recursion, binary search, Tower of Hanoi, N-Queens
// Target Complexity: Binary search O(log N), Hanoi O(2^N), N-Queens O(N!)

#include <iostream>
#include <vector>

void directCountdown(int n) {
    if (n == 0) return;
    std::cout << n << " ";
    directCountdown(n - 1);
}

void stepB(int n);
void stepA(int n) {
    if (n <= 0) return;
    std::cout << "PT:" << n << " ";
    stepB(n - 1);
}
void stepB(int n) {
    if (n <= 0) return;
    std::cout << "OT:" << n << " ";
    stepA(n - 1);
}

int recursiveBinarySearch(const std::vector<int>& scores, int low, int high, int target) {
    if (low > high) return -1;
    int mid = low + (high - low) / 2;
    if (scores[mid] == target) return mid;
    if (scores[mid] > target) return recursiveBinarySearch(scores, low, mid - 1, target);
    return recursiveBinarySearch(scores, mid + 1, high, target);
}

bool isSafeQueen(const std::vector<std::vector<int>>& board, int row, int col, int n) {
    for (int i = 0; i < row; ++i)
        if (board[i][col] == 1) return false;
    for (int i = row, j = col; i >= 0 && j >= 0; --i, --j)
        if (board[i][j] == 1) return false;
    for (int i = row, j = col; i >= 0 && j < n; --i, ++j)
        if (board[i][j] == 1) return false;
    return true;
}

bool solveNQueens(std::vector<std::vector<int>>& board, int row, int n) {
    if (row == n) return true;
    for (int col = 0; col < n; ++col) {
        if (isSafeQueen(board, row, col, n)) {
            board[row][col] = 1;
            if (solveNQueens(board, row + 1, n)) return true;
            board[row][col] = 0; // Backtrack
        }
    }
    return false;
}

int main() {
    std::cout << "Direct recursion rest countdown: ";
    directCountdown(4);
    std::cout << "\nIndirect PT/OT alternation     : ";
    stepA(4);
    std::cout << "\n";

    std::vector<int> sortedScores = {62, 68, 74, 81, 88, 93};
    std::cout << "Binary search for score 81 -> index "
              << recursiveBinarySearch(sortedScores, 0, static_cast<int>(sortedScores.size()) - 1, 81)
              << "\n";

    const int n = 4;
    std::vector<std::vector<int>> board(n, std::vector<int>(n, 0));
    if (solveNQueens(board, 0, n)) {
        std::cout << "4-Queens conflict-free placement:\n";
        for (const auto& r : board) {
            for (int cell : r) std::cout << (cell ? "Q " : ". ");
            std::cout << "\n";
        }
    }
    return 0;
}
