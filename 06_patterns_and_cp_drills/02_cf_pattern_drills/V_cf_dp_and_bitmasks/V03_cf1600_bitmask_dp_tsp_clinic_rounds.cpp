// V03. [CF ~1600] Bitmask DP (TSP) - Therapist Shortest Room Rounds
// CerebraCare Problem: A physical therapist starts at Room 0 and must visit all
//   N patient rooms once before returning to Room 0, minimizing walking distance.
// Approach: Held-Karp bitmask DP: dp[mask][u] = min cost ending at u with visited mask.
// Complexity: O(2^N * N^2) time, O(2^N * N) space.

#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

int main() {
    const int n = 4;
    const int inf = 1e9;
    std::vector<std::vector<int>> dist = {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    };

    int full = 1 << n;
    std::vector<std::vector<int>> dp(full, std::vector<int>(n, inf));
    dp[1][0] = 0;

    for (int mask = 1; mask < full; ++mask) {
        for (int u = 0; u < n; ++u) {
            if (dp[mask][u] >= inf) continue;
            for (int v = 0; v < n; ++v) {
                if (mask & (1 << v)) continue;
                int nextMask = mask | (1 << v);
                dp[nextMask][v] = std::min(dp[nextMask][v], dp[mask][u] + dist[u][v]);
            }
        }
    }

    int bestTour = inf;
    for (int u = 1; u < n; ++u) {
        bestTour = std::min(bestTour, dp[full - 1][u] + dist[u][0]);
    }
    std::cout << "Shortest therapist round-trip across 4 rooms: " << bestTour << " m\n";
    return 0;
}
