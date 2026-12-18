// D10. 2D Prefix Sum - Weekly Activity Heatmap
// CerebraCare Context: Query total score in any sub-rectangle of a weekly session matrix in O(1).
// Concepts: 2D prefix sum inclusion-exclusion
// Target Complexity: O(R*C + Q) time

#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> grid = {
        {5, 6, 7},
        {8, 9, 4},
        {6, 7, 10}
    };
    int R = 3, C = 3;
    std::vector<std::vector<int>> p(R + 1, std::vector<int>(C + 1, 0));
    for (int r = 1; r <= R; ++r)
        for (int c = 1; c <= C; ++c)
            p[r][c] = grid[r - 1][c - 1] + p[r - 1][c] + p[r][c - 1] - p[r - 1][c - 1];

    // Query sub-rectangle (2,2) to (3,3) -> 9 + 4 + 7 + 10 = 30
    int r1 = 2, c1 = 2, r2 = 3, c2 = 3;
    int ans = p[r2][c2] - p[r1 - 1][c2] - p[r2][c1 - 1] + p[r1 - 1][c1 - 1];
    std::cout << "Sub-rectangle sum: " << ans << "\n";
    return 0;
}
