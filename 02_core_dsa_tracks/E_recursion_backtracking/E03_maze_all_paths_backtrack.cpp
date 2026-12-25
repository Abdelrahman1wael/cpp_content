// E3. Backtracking - All Paths in Maze
// CerebraCare Context: Count all simple paths from start to goal by unmarking visited cells on backtrack.
// Concepts: Backtracking state restoration
// Target Complexity: Exponential

#include <iostream>
#include <vector>

int countPaths(const std::vector<std::vector<int>>& maze, int r, int c,
               std::vector<std::vector<bool>>& vis) {
    int n = static_cast<int>(maze.size()), m = static_cast<int>(maze[0].size());
    if (r < 0 || c < 0 || r >= n || c >= m || maze[r][c] == 1 || vis[r][c]) return 0;
    if (r == n - 1 && c == m - 1) return 1;
    vis[r][c] = true;
    int total = countPaths(maze, r + 1, c, vis) + countPaths(maze, r, c + 1, vis) +
                countPaths(maze, r - 1, c, vis) + countPaths(maze, r, c - 1, vis);
    vis[r][c] = false; // backtrack
    return total;
}

int main() {
    std::vector<std::vector<int>> maze = {{0, 0, 0}, {0, 1, 0}, {0, 0, 0}};
    std::vector<std::vector<bool>> vis(3, std::vector<bool>(3, false));
    std::cout << "Total paths: " << countPaths(maze, 0, 0, vis) << "\n";
    return 0;
}
