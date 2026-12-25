// ZB03. Powered Wheelchair Obstacle Avoidance (Simple -> Medium -> Hard)
// CerebraCare Context: Assist GMFCS IV-V powered wheelchair users with
//   ultrasonic clearance checks, safe turn-direction selection, and grid path cost.
// Concepts: Sensor threshold check, argmax clearance steering, Dijkstra/BFS grid cost
// Complexity: O(K) for K sectors, O(R*C) for grid reachability

#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

// [SIMPLE] Check if forward ultrasonic sensor is within safe stopping distance
bool isForwardClear(double distCm, double minSafeCm) {
    return distCm >= minSafeCm;
}

// [MEDIUM] Recommend steering direction from [Left, Center, Right] sensor clearances
std::string recommendTurn(double leftCm, double centerCm, double rightCm, double minSafeCm) {
    if (centerCm >= minSafeCm) return "FORWARD";
    if (leftCm < minSafeCm && rightCm < minSafeCm) return "STOP";
    return (leftCm >= rightCm) ? "TURN_LEFT" : "TURN_RIGHT";
}

// [HARD] Minimum steps on a wheelchair-accessible grid (0=free, 1=obstacle)
int shortestWheelchairSteps(const std::vector<std::vector<int>>& grid) {
    int r = static_cast<int>(grid.size()), c = static_cast<int>(grid[0].size());
    if (grid[0][0] == 1 || grid[r - 1][c - 1] == 1) return -1;
    std::vector<std::vector<int>> dist(r, std::vector<int>(c, -1));
    std::queue<std::pair<int, int>> q;
    dist[0][0] = 0;
    q.push({0, 0});
    const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    while (!q.empty()) {
        auto [cr, cc] = q.front();
        q.pop();
        if (cr == r - 1 && cc == c - 1) return dist[cr][cc];
        for (int d = 0; d < 4; ++d) {
            int nr = cr + dr[d], nc = cc + dc[d];
            if (nr >= 0 && nr < r && nc >= 0 && nc < c && grid[nr][nc] == 0 && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[cr][cc] + 1;
                q.push({nr, nc});
            }
        }
    }
    return -1;
}

int main() {
    std::cout << "Steering advice: " << recommendTurn(120.0, 35.0, 80.0, 50.0) << "\n";
    std::cout << "Shortest accessible grid steps: "
              << shortestWheelchairSteps({{0, 0, 1}, {1, 0, 0}, {0, 0, 0}}) << "\n";
    return 0;
}
