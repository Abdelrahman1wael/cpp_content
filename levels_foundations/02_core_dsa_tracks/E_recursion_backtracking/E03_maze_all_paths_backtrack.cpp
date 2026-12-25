// ============================================================================
// E03. Backtracking — All Paths, State Restoration, Hamiltonian & Pruning
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> E Recursion & Backtracking
// Standard: C++17 (<algorithm>, <cassert>, <cmath>, <cstddef>, <iostream>, <limits>, <string>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Choose -> Explore -> Unchoose & Direction-String Enumeration
//     Phase 1: State Restoration (`vis[r][c] = false`) & Path Counting
//     Phase 2: Rat-in-a-Maze (Sorted Direction Strings "D/L/R/U")
//
//   LEVEL 2 — Hamiltonian Grid Paths, DAG All-Paths & Branch-and-Bound
//     Phase 3: Unique Paths III (Visit Every Open Cell Exactly Once)
//     Phase 4: All Paths Source -> Target in a Directed Acyclic Graph (DAG)
//     Phase 5: Weighted Min-Cost Grid Path with Branch-and-Bound Pruning
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - All-paths backtracking : Exponential in grid size / path count
//   - Branch-and-bound       : Prunes suboptimal subtrees early
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: STATE RESTORATION & DIRECTION-STRING ROUTES
// ============================================================================
// The 3-Step Backtracking Template ("Choose -> Explore -> Unchoose"):
//   1. CHOOSE   : mark `vis[r][c] = true`, push step to `curPath`.
//   2. EXPLORE  : recurse into valid neighbors.
//   3. UNCHOOSE : `curPath.pop_back()`, `vis[r][c] = false` so sibling branches
//                 can reuse cell `(r, c)`.

// [SIMPLE-1] Count all simple 4-direction paths from `(0,0)` to `(R-1, C-1)`.
int countPathsHelper(const std::vector<std::vector<int>>& maze, int r, int c,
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
    int total = countPathsHelper(maze, r + 1, c, vis) +
                countPathsHelper(maze, r, c + 1, vis) +
                countPathsHelper(maze, r - 1, c, vis) +
                countPathsHelper(maze, r, c - 1, vis);
    vis[static_cast<size_t>(r)][static_cast<size_t>(c)] = false; // Unchoose!
    return total;
}

int countAllMazePaths(const std::vector<std::vector<int>>& maze) {
    if (maze.empty() || maze[0].empty()) return 0;
    std::vector<std::vector<bool>> vis(
        maze.size(), std::vector<bool>(maze[0].size(), false));
    return countPathsHelper(maze, 0, 0, vis);
}

// [MEDIUM-1] Rat in a Maze — Collect ALL valid direction strings (e.g. "DDRR")
// Exploring `'D'`, `'L'`, `'R'`, `'U'` in alphabetical order produces routes
// in sorted lexicographical order automatically!
void collectRoutesHelper(const std::vector<std::vector<int>>& maze, int r, int c,
                         std::vector<std::vector<bool>>& vis,
                         std::string& cur, std::vector<std::string>& out) {
    const int R = static_cast<int>(maze.size());
    const int C = static_cast<int>(maze[0].size());
    if (r == R - 1 && c == C - 1) {
        out.push_back(cur);
        return;
    }

    // Alphabetical order: 'D', 'L', 'R', 'U'
    const int dr[4] = {1, 0, 0, -1};
    const int dc[4] = {0, -1, 1, 0};
    const char dirChar[4] = {'D', 'L', 'R', 'U'};

    vis[static_cast<size_t>(r)][static_cast<size_t>(c)] = true;
    for (int d = 0; d < 4; ++d) {
        int nr = r + dr[d];
        int nc = c + dc[d];
        if (nr >= 0 && nr < R && nc >= 0 && nc < C &&
            maze[static_cast<size_t>(nr)][static_cast<size_t>(nc)] == 0 &&
            !vis[static_cast<size_t>(nr)][static_cast<size_t>(nc)]) {
            cur.push_back(dirChar[d]);
            collectRoutesHelper(maze, nr, nc, vis, cur, out);
            cur.pop_back(); // Unchoose step
        }
    }
    vis[static_cast<size_t>(r)][static_cast<size_t>(c)] = false; // Unchoose cell
}

std::vector<std::string> findAllMazeRoutes(
    const std::vector<std::vector<int>>& maze) {
    std::vector<std::string> out;
    if (maze.empty() || maze[0].empty() || maze[0][0] == 1) return out;
    std::vector<std::vector<bool>> vis(
        maze.size(), std::vector<bool>(maze[0].size(), false));
    std::string cur;
    collectRoutesHelper(maze, 0, 0, vis, cur, out);
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 3: UNIQUE PATHS III (HAMILTONIAN WALK ON GRID)
// ============================================================================
// Grid legend: `1` = start, `2` = end, `0` = open cell, `-1` = obstacle.
// Count paths from `1` to `2` that walk over EVERY open `0` cell exactly once!
// Trick: Count `totalWalkable` (`1` + all `0`s) upfront. When reaching `2`,
//        add 1 iff `remainingToVisit == 0`!

int hamiltonianHelper(std::vector<std::vector<int>>& grid, int r, int c,
                      int remaining) {
    const int R = static_cast<int>(grid.size());
    const int C = static_cast<int>(grid[0].size());
    if (r < 0 || c < 0 || r >= R || c >= C ||
        grid[static_cast<size_t>(r)][static_cast<size_t>(c)] == -1) {
        return 0;
    }
    if (grid[static_cast<size_t>(r)][static_cast<size_t>(c)] == 2) {
        return (remaining == 0) ? 1 : 0;
    }

    int saved = grid[static_cast<size_t>(r)][static_cast<size_t>(c)];
    grid[static_cast<size_t>(r)][static_cast<size_t>(c)] = -1; // Mark visited
    int ways = hamiltonianHelper(grid, r + 1, c, remaining - 1) +
               hamiltonianHelper(grid, r - 1, c, remaining - 1) +
               hamiltonianHelper(grid, r, c + 1, remaining - 1) +
               hamiltonianHelper(grid, r, c - 1, remaining - 1);
    grid[static_cast<size_t>(r)][static_cast<size_t>(c)] = saved; // Restore!
    return ways;
}

int countHamiltonianGridPaths(std::vector<std::vector<int>> grid) {
    int startR = 0, startC = 0, walkable = 0;
    for (int r = 0; r < static_cast<int>(grid.size()); ++r) {
        for (int c = 0; c < static_cast<int>(grid[0].size()); ++c) {
            int v = grid[static_cast<size_t>(r)][static_cast<size_t>(c)];
            if (v == 1) {
                startR = r;
                startC = c;
                ++walkable;
            } else if (v == 0) {
                ++walkable;
            }
        }
    }
    return hamiltonianHelper(grid, startR, startC, walkable);
}

// ============================================================================
// LEVEL 2 — PHASE 4: ALL PATHS IN A DAG (SOURCE 0 -> TARGET N-1)
// ============================================================================
// In a Directed Acyclic Graph (DAG), cycles cannot exist, so no `vis` array is
// needed — just Choose (`path.push_back(v)`), Explore, Unchoose (`pop_back`).

void dagPathsHelper(const std::vector<std::vector<int>>& adj, int u, int target,
                    std::vector<int>& path,
                    std::vector<std::vector<int>>& allPaths) {
    if (u == target) {
        allPaths.push_back(path);
        return;
    }
    for (int v : adj[static_cast<size_t>(u)]) {
        path.push_back(v);
        dagPathsHelper(adj, v, target, path, allPaths);
        path.pop_back();
    }
}

std::vector<std::vector<int>> allPathsSourceToTarget(
    const std::vector<std::vector<int>>& adj) {
    std::vector<std::vector<int>> allPaths;
    if (adj.empty()) return allPaths;
    std::vector<int> path = {0};
    dagPathsHelper(adj, 0, static_cast<int>(adj.size()) - 1, path, allPaths);
    return allPaths;
}

// ============================================================================
// LEVEL 2 — PHASE 5: BRANCH-AND-BOUND PRUNING (MIN-COST GRID PATH)
// ============================================================================
// On a grid with cell costs `>= 1`, if `curCost + manhattanDistToGoal >= bestCost`,
// this branch can NEVER beat `bestCost`, so we PRUNE immediately!

void minCostPruneHelper(const std::vector<std::vector<int>>& costGrid,
                        int r, int c, int curCost, int& bestCost,
                        std::vector<std::vector<bool>>& vis, int& visitedStates) {
    const int R = static_cast<int>(costGrid.size());
    const int C = static_cast<int>(costGrid[0].size());
    if (r < 0 || c < 0 || r >= R || c >= C ||
        vis[static_cast<size_t>(r)][static_cast<size_t>(c)]) {
        return;
    }

    int nextCost = curCost + costGrid[static_cast<size_t>(r)][static_cast<size_t>(c)];
    int minRemaining = (R - 1 - r) + (C - 1 - c); // Lower bound (each step >= 1)
    if (nextCost + minRemaining >= bestCost) {
        return; // Branch-and-bound prune!
    }

    ++visitedStates;
    if (r == R - 1 && c == C - 1) {
        bestCost = std::min(bestCost, nextCost);
        return;
    }

    vis[static_cast<size_t>(r)][static_cast<size_t>(c)] = true;
    minCostPruneHelper(costGrid, r + 1, c, nextCost, bestCost, vis, visitedStates);
    minCostPruneHelper(costGrid, r, c + 1, nextCost, bestCost, vis, visitedStates);
    minCostPruneHelper(costGrid, r - 1, c, nextCost, bestCost, vis, visitedStates);
    minCostPruneHelper(costGrid, r, c - 1, nextCost, bestCost, vis, visitedStates);
    vis[static_cast<size_t>(r)][static_cast<size_t>(c)] = false;
}

int minCostGridPathBranched(const std::vector<std::vector<int>>& costGrid,
                            int& visitedStates) {
    visitedStates = 0;
    int bestCost = std::numeric_limits<int>::max();
    std::vector<std::vector<bool>> vis(
        costGrid.size(), std::vector<bool>(costGrid[0].size(), false));
    minCostPruneHelper(costGrid, 0, 0, 0, bestCost, vis, visitedStates);
    return bestCost;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `findAllMazeRoutes` ===\n";
    // Grid:
    //   [0, 0, 0]
    //   [0, 1, 0]
    //   [0, 0, 0]
    // Valid routes in alphabetical D/L/R/U order:
    //   1. "DDRR" (down, down, right, right)
    //   2. "RRDD" (right, right, down, down)
    auto routes = findAllMazeRoutes({{0, 0, 0}, {0, 1, 0}, {0, 0, 0}});
    std::cout << "  Routes (" << routes.size() << "): ";
    for (const auto& s : routes) std::cout << s << " ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced Branch-and-Bound Min-Cost Path ===\n";
    int states = 0;
    int minC = minCostGridPathBranched({{1, 3, 1}, {1, 5, 1}, {4, 2, 1}}, states);
    std::cout << "  Min cost = " << minC << " (states explored: " << states << ")\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    std::vector<std::vector<int>> maze = {{0, 0, 0}, {0, 1, 0}, {0, 0, 0}};
    assert(countAllMazePaths(maze) == 2);
    assert((findAllMazeRoutes(maze) == std::vector<std::string>{"DDRR", "RRDD"}));

    // Phase 3 tests: Hamiltonian Grid Paths
    assert(countHamiltonianGridPaths({{1, 0, 0, 0},
                                      {0, 0, 0, 0},
                                      {0, 0, 2, -1}}) == 2);
    assert(countHamiltonianGridPaths({{0, 1}, {2, 0}}) == 0);

    // Phase 4 tests: DAG all paths
    auto dagPaths = allPathsSourceToTarget({{1, 2}, {3}, {3}, {}});
    assert((dagPaths == std::vector<std::vector<int>>{{0, 1, 3}, {0, 2, 3}}));

    // Phase 5 tests: Branch-and-bound min cost
    int states = 0;
    assert(minCostGridPathBranched({{1, 3, 1}, {1, 5, 1}, {4, 2, 1}}, states) == 7);

    std::cout << "\n[PASS] All E03 all-paths backtracking assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
