// P01. Graph BFS - Shortest Path Between Rehab Clinic Rooms
// CerebraCare Context: Find the minimum number of accessible hallway hops
//   between clinic stations (Reception -> PT Gym -> Gait Lab -> Hydrotherapy).
// Concepts: Adjacency list, Breadth-First Search (std::queue), distance array
// Target Complexity: O(V + E) time, O(V) space

#include <iostream>
#include <queue>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> rooms = {
        "Reception", "PT-Gym", "Gait-Lab", "OT-Room", "Hydrotherapy"
    };
    std::vector<std::vector<int>> adj = {
        {1, 3},    // Reception -> PT-Gym, OT-Room
        {0, 2},    // PT-Gym -> Reception, Gait-Lab
        {1, 4},    // Gait-Lab -> PT-Gym, Hydrotherapy
        {0, 4},    // OT-Room -> Reception, Hydrotherapy
        {2, 3}     // Hydrotherapy -> Gait-Lab, OT-Room
    };

    int start = 0; // Reception
    std::vector<int> dist(rooms.size(), -1);
    std::queue<int> q;
    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    std::cout << "=== BFS Hallway Hops from Reception ===\n";
    for (size_t i = 0; i < rooms.size(); ++i) {
        std::cout << "  " << rooms[i] << ": " << dist[i] << " hops\n";
    }
    return 0;
}
