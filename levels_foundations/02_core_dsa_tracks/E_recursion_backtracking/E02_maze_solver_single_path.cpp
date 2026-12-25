// ============================================================================
// E02. Grid Recursion & Backtracking — Maze Paths, Word Search & Shortest BFS
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> E Recursion & Backtracking
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <queue>, <string>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — 4-Direction Grid DFS, Path Backtracking & Flood Fill
//     Phase 1: Reachability (`hasMazePath`) & Clean Path Reconstruction
//     Phase 2: Flood Fill — Counting Regions & Largest Connected Area
//
//   LEVEL 2 — In-Place Grid Backtracking, Shortest BFS & Path Counting
//     Phase 3: Grid Word Search (In-Place Cell Masking + Restore)
//     Phase 4: Why DFS != Shortest Path -> BFS Shortest Path + Parent Trace
//     Phase 5: All Simple Paths (Backtracking) vs Right/Down Obstacle DP
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Single-path DFS / Flood Fill / BFS / DP : O(R * C) time & space
//   - Word Search / All Simple Paths          : Exponential in path length
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: REACHABILITY & PATH RECONSTRUCTION (SIMPLE -> MEDIUM)
// ============================================================================
// Maze convention: `0` = open cell, `1` = wall.
// Notice the difference between:
//   - Reachability (`hasMazePath`): keeps `vis[r][c] = true` permanently because
//     once a cell is proven to be a dead end, no future branch needs to revisit it!
//   - Path Reconstruction (`findMazePath`): pushes `(r, c)` on entry and
//     `path.pop_back()` on dead-end failure so `path` holds ONLY the winning route.

bool hasMazePathHelper(const std::vector<std::vector<int>>& maze, int r, int c,
                       std::vector<std::vector<bool>>& vis) {
    const int R = static_cast<int>(maze.size());
    const int C = static_cast<int>(maze[0].size());
    if (r < 0 || c < 0 || r >= R || c >= C ||
        maze[static_cast<size_t>(r)][static_cast<size_t>(c)] == 1 ||
        vis[static_cast<size_t>(r)][static_cast<size_t>(c)]) {
        return false;
    }
    if (r == R - 1 && c == C - 1) return true;

    vis[static_cast<size_t>(r)][static_cast<size_t>(c)] = true;
    return hasMazePathHelper(maze, r + 1, c, vis) ||
           hasMazePathHelper(maze, r, c + 1, vis) ||
           hasMazePathHelper(maze, r - 1, c, vis) ||
           hasMazePathHelper(maze, r, c - 1, vis);
}

// [SIMPLE-1] Return true if any path exists from `(0,0)` to `(R-1, C-1)`.
bool hasMazePath(const std::vector<std::vector<int>>& maze) {
    if (maze.empty() || maze[0].empty()) return false;
    std::vector<std::vector<bool>> vis(
        maze.size(), std::vector<bool>(maze[0].size(), false));
    return hasMazePathHelper(maze, 0, 0, vis);
}

// [MEDIUM-1] Find and return a single valid path `[(0,0), ..., (R-1,C-1)]`.
bool findPathHelper(const std::vector<std::vector<int>>& maze, int r, int c,
                    std::vector<std::vector<bool>>& vis,
                    std::vector<std::pair<int, int>>& path) {
    const int R = static_cast<int>(maze.size());
    const int C = static_cast<int>(maze[0].size());
    if (r < 0 || c < 0 || r >= R || c >= C ||
        maze[static_cast<size_t>(r)][static_cast<size_t>(c)] == 1 ||
        vis[static_cast<size_t>(r)][static_cast<size_t>(c)]) {
        return false;
    }

    vis[static_cast<size_t>(r)][static_cast<size_t>(c)] = true;
    path.emplace_back(r, c);
    if (r == R - 1 && c == C - 1) return true;

    const int dr[4] = {1, 0, -1, 0};
    const int dc[4] = {0, 1, 0, -1};
    for (int d = 0; d < 4; ++d) {
        if (findPathHelper(maze, r + dr[d], c + dc[d], vis, path)) {
            return true;
        }
    }
    path.pop_back(); // Dead end -> backtrack!
    return false;
}

std::vector<std::pair<int, int>> findSingleMazePath(
    const std::vector<std::vector<int>>& maze) {
    if (maze.empty() || maze[0].empty()) return {};
    std::vector<std::vector<bool>> vis(
        maze.size(), std::vector<bool>(maze[0].size(), false));
    std::vector<std::pair<int, int>> path;
    findPathHelper(maze, 0, 0, vis, path);
    return path;
}

// ============================================================================
// LEVEL 1 — PHASE 2: FLOOD FILL (CONNECTED REGIONS & MAX AREA)
// ============================================================================

int floodAreaDfs(const std::vector<std::vector<int>>& grid, int r, int c,
                 std::vector<std::vector<bool>>& vis) {
    const int R = static_cast<int>(grid.size());
    const int C = static_cast<int>(grid[0].size());
    if (r < 0 || c < 0 || r >= R || c >= C ||
        grid[static_cast<size_t>(r)][static_cast<size_t>(c)] == 0 ||
        vis[static_cast<size_t>(r)][static_cast<size_t>(c)]) {
        return 0;
    }
    vis[static_cast<size_t>(r)][static_cast<size_t>(c)] = true;
    return 1 + floodAreaDfs(grid, r + 1, c, vis) +
               floodAreaDfs(grid, r - 1, c, vis) +
               floodAreaDfs(grid, r, c + 1, vis) +
               floodAreaDfs(grid, r, c - 1, vis);
}

// [MEDIUM-2] Return `{regionCount, maxRegionArea}` for `1`-cells in a binary grid.
std::pair<int, int> analyzeIslands(const std::vector<std::vector<int>>& grid) {
    if (grid.empty() || grid[0].empty()) return {0, 0};
    const int R = static_cast<int>(grid.size());
    const int C = static_cast<int>(grid[0].size());
    std::vector<std::vector<bool>> vis(
        static_cast<size_t>(R), std::vector<bool>(static_cast<size_t>(C), false));

    int count = 0;
    int maxArea = 0;
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            if (grid[static_cast<size_t>(r)][static_cast<size_t>(c)] == 1 &&
                !vis[static_cast<size_t>(r)][static_cast<size_t>(c)]) {
                ++count;
                maxArea = std::max(maxArea, floodAreaDfs(grid, r, c, vis));
            }
        }
    }
    return {count, maxArea};
}

// ============================================================================
// LEVEL 2 — PHASE 3: GRID WORD SEARCH (IN-PLACE BACKTRACKING)
// ============================================================================
// Classic Backtracking (LeetCode 79):
//   To avoid allocating a separate `vis` matrix, temporarily overwrite
//   `board[r][c] = '#'` while exploring neighbors, then RESTORE `board[r][c]`
//   before returning so other starting branches can reuse that cell!

bool wordSearchHelper(std::vector<std::vector<char>>& board, int r, int c,
                      const std::string& word, size_t idx) {
    if (idx == word.size()) return true;
    const int R = static_cast<int>(board.size());
    const int C = static_cast<int>(board[0].size());
    if (r < 0 || c < 0 || r >= R || c >= C ||
        board[static_cast<size_t>(r)][static_cast<size_t>(c)] != word[idx]) {
        return false;
    }

    char saved = board[static_cast<size_t>(r)][static_cast<size_t>(c)];
    board[static_cast<size_t>(r)][static_cast<size_t>(c)] = '#'; // Mark visited

    bool found = wordSearchHelper(board, r + 1, c, word, idx + 1) ||
                 wordSearchHelper(board, r - 1, c, word, idx + 1) ||
                 wordSearchHelper(board, r, c + 1, word, idx + 1) ||
                 wordSearchHelper(board, r, c - 1, word, idx + 1);

    board[static_cast<size_t>(r)][static_cast<size_t>(c)] = saved; // Restore!
    return found;
}

bool existWordInGrid(std::vector<std::vector<char>> board,
                     const std::string& word) {
    if (word.empty()) return true;
    if (board.empty() || board[0].empty()) return false;
    for (int r = 0; r < static_cast<int>(board.size()); ++r) {
        for (int c = 0; c < static_cast<int>(board[0].size()); ++c) {
            if (wordSearchHelper(board, r, c, word, 0)) return true;
        }
    }
    return false;
}

// ============================================================================
// LEVEL 2 — PHASE 4: SHORTEST MAZE PATH VIA BFS + PARENT TRACE
// ============================================================================
// DFS finds *a* path, NOT necessarily the *shortest* path!
// BFS explores layer-by-layer (distance 0, 1, 2, ...), guaranteeing the first
// time `(R-1, C-1)` is reached is the minimum-step path.

std::vector<std::pair<int, int>> shortestMazePathBfs(
    const std::vector<std::vector<int>>& maze) {
    if (maze.empty() || maze[0].empty()) return {};
    const int R = static_cast<int>(maze.size());
    const int C = static_cast<int>(maze[0].size());
    if (maze[0][0] == 1 ||
        maze[static_cast<size_t>(R - 1)][static_cast<size_t>(C - 1)] == 1) {
        return {};
    }

    std::vector<std::vector<std::pair<int, int>>> parent(
        static_cast<size_t>(R),
        std::vector<std::pair<int, int>>(static_cast<size_t>(C), {-1, -1}));
    std::vector<std::vector<bool>> vis(
        static_cast<size_t>(R), std::vector<bool>(static_cast<size_t>(C), false));

    std::queue<std::pair<int, int>> q;
    vis[0][0] = true;
    q.emplace(0, 0);

    const int dr[4] = {1, 0, -1, 0};
    const int dc[4] = {0, 1, 0, -1};
    bool reached = false;

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        if (r == R - 1 && c == C - 1) {
            reached = true;
            break;
        }
        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if (nr >= 0 && nr < R && nc >= 0 && nc < C &&
                maze[static_cast<size_t>(nr)][static_cast<size_t>(nc)] == 0 &&
                !vis[static_cast<size_t>(nr)][static_cast<size_t>(nc)]) {
                vis[static_cast<size_t>(nr)][static_cast<size_t>(nc)] = true;
                parent[static_cast<size_t>(nr)][static_cast<size_t>(nc)] = {r, c};
                q.emplace(nr, nc);
            }
        }
    }

    if (!reached) return {};
    std::vector<std::pair<int, int>> path;
    for (std::pair<int, int> cur = {R - 1, C - 1}; cur.first != -1;
         cur = parent[static_cast<size_t>(cur.first)][static_cast<size_t>(cur.second)]) {
        path.push_back(cur);
    }
    std::reverse(path.begin(), path.end());
    return path;
}

// ============================================================================
// LEVEL 2 — PHASE 5: ALL SIMPLE PATHS (BACKTRACKING) VS OBSTACLE DP
// ============================================================================

// [HARD-1] Count ALL simple 4-direction paths from `(0,0)` to `(R-1, C-1)`:
// Notice `vis[r][c] = false;` on return (unlike `hasMazePath`)!
int countAllSimplePathsHelper(const std::vector<std::vector<int>>& maze,
                              int r, int c,
                              std::vector<std::vector<bool>>& vis) {
    const int R = static_cast<int>(maze.size());
    const int C = static_cast<int>(maze[0].size());
    if (r < 0 || c < 0 || r >= R || c >= C ||
        maze[static_cast<size_t>(r)][static_cast<size_t>(c)] == 1 ||
        vis[static_cast<size_t>(r)][static_cast<size_t>(c)]) {
        return 0;
    }
    if (r == R - 1 && c == C - 1) return 1;

    vis[static_cast<size_t>(r)][static_cast<size_t>(c)] = true;
    int ways = countAllSimplePathsHelper(maze, r + 1, c, vis) +
               countAllSimplePathsHelper(maze, r - 1, c, vis) +
               countAllSimplePathsHelper(maze, r, c + 1, vis) +
               countAllSimplePathsHelper(maze, r, c - 1, vis);
    vis[static_cast<size_t>(r)][static_cast<size_t>(c)] = false; // Unmark!
    return ways;
}

int countAllSimplePaths(const std::vector<std::vector<int>>& maze) {
    if (maze.empty() || maze[0].empty()) return 0;
    std::vector<std::vector<bool>> vis(
        maze.size(), std::vector<bool>(maze[0].size(), false));
    return countAllSimplePathsHelper(maze, 0, 0, vis);
}

// [MEDIUM-3] Count Right/Down-Only Paths with Obstacles in O(R * C) DP:
long long countRightDownPaths(const std::vector<std::vector<int>>& maze) {
    if (maze.empty() || maze[0].empty() || maze[0][0] == 1) return 0;
    const size_t R = maze.size();
    const size_t C = maze[0].size();
    std::vector<long long> dp(C, 0);
    dp[0] = 1;

    for (size_t r = 0; r < R; ++r) {
        for (size_t c = 0; c < C; ++c) {
            if (maze[r][c] == 1) {
                dp[c] = 0;
            } else if (c > 0) {
                dp[c] += dp[c - 1];
            }
        }
    }
    return dp[C - 1];
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced Maze Path & Shortest BFS ===\n";
    std::vector<std::vector<int>> maze = {
        {0, 1, 0},
        {0, 0, 0},
        {1, 0, 0}
    };
    auto dfsPath = findSingleMazePath(maze);
    auto bfsPath = shortestMazePathBfs(maze);
    std::cout << "  DFS path len=" << dfsPath.size()
              << ", BFS shortest len=" << bfsPath.size() << ": ";
    for (const auto& [r, c] : bfsPath) {
        std::cout << "(" << r << "," << c << ") ";
    }
    std::cout << "\n";
}

void runSelfTests() {
    // Phase 1 tests
    std::vector<std::vector<int>> maze = {{0, 1, 0}, {0, 0, 0}, {1, 0, 0}};
    assert(hasMazePath(maze));
    auto p = findSingleMazePath(maze);
    assert(!p.empty() && p.front() == std::make_pair(0, 0) &&
           p.back() == std::make_pair(2, 2));

    std::vector<std::vector<int>> blocked = {{0, 1}, {1, 0}};
    assert(!hasMazePath(blocked) && findSingleMazePath(blocked).empty());

    // Phase 2 tests: Flood fill
    auto islands = analyzeIslands({
        {1, 1, 0, 0},
        {1, 0, 0, 1},
        {0, 0, 1, 1}
    });
    assert((islands == std::pair<int, int>{2, 3}));

    // Phase 3 tests: Word search
    std::vector<std::vector<char>> board = {
        {'A', 'B', 'C', 'E'},
        {'S', 'F', 'C', 'S'},
        {'A', 'D', 'E', 'E'}
    };
    assert(existWordInGrid(board, "ABCCED"));
    assert(existWordInGrid(board, "SEE"));
    assert(!existWordInGrid(board, "ABCB"));

    // Phase 4 tests: Shortest BFS
    auto bfs = shortestMazePathBfs(maze);
    assert(bfs.size() == 5); // 4 steps = 5 cells

    // Phase 5 tests: All simple paths vs Right/Down DP
    assert(countAllSimplePaths({{0, 0}, {0, 0}}) == 2);
    assert(countRightDownPaths(maze) == 2);

    std::cout << "\n[PASS] All E02 maze & grid-backtracking assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
