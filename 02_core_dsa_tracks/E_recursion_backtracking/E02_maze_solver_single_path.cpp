// E2. Recursion - Maze Solver (Single Path)
// CerebraCare Context: Find a path from (0,0) to (N-1,M-1) in a rehabilitation maze grid.
// Concepts: 4-direction DFS, visited matrix
// Target Complexity: O(N*M) time

#include <iostream>
#include <vector>

bool solveMaze(const std::vector<std::vector<int>>& maze, int r, int c,
               std::vector<std::vector<bool>>& vis) {
    int n = static_cast<int>(maze.size()), m = static_cast<int>(maze[0].size());
    if (r < 0 || c < 0 || r >= n || c >= m || maze[r][c] == 1 || vis[r][c]) return false;
    if (r == n - 1 && c == m - 1) return true;
    vis[r][c] = true;
    return solveMaze(maze, r + 1, c, vis) || solveMaze(maze, r, c + 1, vis) ||
           solveMaze(maze, r - 1, c, vis) || solveMaze(maze, r, c - 1, vis);
}

int main() {
    std::vector<std::vector<int>> maze = {{0, 1, 0}, {0, 0, 0}, {1, 0, 0}};
    std::vector<std::vector<bool>> vis(3, std::vector<bool>(3, false));
    std::cout << "Path exists: " << solveMaze(maze, 0, 0, vis) << "\n";
    return 0;
}
