// ZC03. Floyd-Warshall All-Pairs Shortest Accessible Paths (Simple -> Medium -> Hard)
// CerebraCare Context: Precompute shortest wheelchair distances between every pair
//   of clinic rooms and find the central room minimizing worst-case travel time.
// Concepts: All-pairs DP relaxation, graph eccentricity / center selection
// Complexity: O(V^3) time, O(V^2) space

#include <algorithm>
#include <iostream>
#include <vector>

constexpr int kInf = 1000000000;

// [SIMPLE] Initialize adjacency matrix with 0 diagonal
std::vector<std::vector<int>> initDistMatrix(int n) {
    std::vector<std::vector<int>> d(n, std::vector<int>(n, kInf));
    for (int i = 0; i < n; ++i) d[i][i] = 0;
    return d;
}

// [MEDIUM] Floyd-Warshall 3-loop relaxation
void floydWarshall(std::vector<std::vector<int>>& d) {
    int n = static_cast<int>(d.size());
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (d[i][k] < kInf && d[k][j] < kInf) {
                    d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);
                }
            }
        }
    }
}

// [HARD] Find the most central clinic room (minimizes max distance to any other room)
int findCentralClinicRoom(const std::vector<std::vector<int>>& d) {
    int n = static_cast<int>(d.size());
    int bestRoom = 0, bestMax = kInf;
    for (int i = 0; i < n; ++i) {
        int ecc = 0;
        for (int j = 0; j < n; ++j) ecc = std::max(ecc, d[i][j]);
        if (ecc < bestMax) { bestMax = ecc; bestRoom = i; }
    }
    return bestRoom;
}

int main() {
    auto d = initDistMatrix(4);
    d[0][1] = d[1][0] = 5;
    d[1][2] = d[2][1] = 4;
    d[2][3] = d[3][2] = 6;
    floydWarshall(d);

    std::cout << "Distance Room 0 -> Room 3: " << d[0][3] << " m\n";
    std::cout << "Most central accessible room: Room " << findCentralClinicRoom(d) << "\n";
    return 0;
}
