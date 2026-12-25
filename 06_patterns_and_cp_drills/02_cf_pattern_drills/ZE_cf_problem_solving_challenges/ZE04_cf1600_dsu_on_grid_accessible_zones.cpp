// ZE04. [CF ~1600] Flood Fill - Largest Accessible Rehab Zone (Problem Solving)
// Problem: Given an R x C clinic floor grid (1 = wheelchair-accessible, 0 = blocked),
//   count distinct accessible zones and find the largest zone's area.
// Complexity: O(R * C) time, O(R * C) space.

#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

int bfsZoneArea(std::vector<std::vector<int>>& grid, int sr, int sc) {
    int r = static_cast<int>(grid.size()), c = static_cast<int>(grid[0].size());
    std::queue<std::pair<int, int>> q;
    grid[sr][sc] = 0;
    q.push({sr, sc});
    int area = 0;
    const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    while (!q.empty()) {
        auto [cr, cc] = q.front();
        q.pop();
        ++area;
        for (int d = 0; d < 4; ++d) {
            int nr = cr + dr[d], nc = cc + dc[d];
            if (nr >= 0 && nr < r && nc >= 0 && nc < c && grid[nr][nc] == 1) {
                grid[nr][nc] = 0;
                q.push({nr, nc});
            }
        }
    }
    return area;
}

std::pair<int, int> analyzeAccessibleZones(std::vector<std::vector<int>> grid) {
    int zones = 0, maxArea = 0;
    for (int i = 0; i < static_cast<int>(grid.size()); ++i) {
        for (int j = 0; j < static_cast<int>(grid[0].size()); ++j) {
            if (grid[i][j] == 1) {
                ++zones;
                maxArea = std::max(maxArea, bfsZoneArea(grid, i, j));
            }
        }
    }
    return {zones, maxArea};
}

int main() {
    auto [zones, maxArea] = analyzeAccessibleZones({
        {1, 1, 0, 0},
        {1, 0, 0, 1},
        {0, 0, 1, 1}
    });
    assert(zones == 2 && maxArea == 3);
    std::cout << "ZE04 passed: " << zones << " zones, largest area = " << maxArea << "\n";
    return 0;
}
