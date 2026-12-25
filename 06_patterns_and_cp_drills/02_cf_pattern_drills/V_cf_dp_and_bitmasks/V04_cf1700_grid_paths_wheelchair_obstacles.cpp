// V04. [CF ~1700] Grid Paths with Obstacles DP - Wheelchair Clinic Navigation
// CerebraCare Problem: Count distinct accessible right/down wheelchair paths from
//   (0,0) to (R-1, C-1) in a clinic floor grid where '1' marks blocked equipment.
// Approach: 2D grid DP modulo 1e9+7.
// Complexity: O(R * C) time, O(R * C) space.

#include <iostream>
#include <vector>

int countAccessiblePaths(const std::vector<std::vector<int>>& grid) {
    const int mod = 1000000007;
    int r = static_cast<int>(grid.size());
    int c = static_cast<int>(grid[0].size());
    if (grid[0][0] == 1 || grid[r - 1][c - 1] == 1) return 0;

    std::vector<std::vector<int>> dp(r, std::vector<int>(c, 0));
    dp[0][0] = 1;
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < c; ++j) {
            if (grid[i][j] == 1) { dp[i][j] = 0; continue; }
            if (i > 0) dp[i][j] = (dp[i][j] + dp[i - 1][j]) % mod;
            if (j > 0) dp[i][j] = (dp[i][j] + dp[i][j - 1]) % mod;
        }
    }
    return dp[r - 1][c - 1];
}

int main() {
    std::vector<std::vector<int>> clinicFloor = {
        {0, 0, 0},
        {0, 1, 0},
        {0, 0, 0}
    };
    std::cout << "Accessible wheelchair paths: " << countAccessiblePaths(clinicFloor) << "\n";
    return 0;
}
