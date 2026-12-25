// P03. Dijkstra's Algorithm - Lowest-Effort Accessible Campus Route
// CerebraCare Context: Compute the minimum-effort wheelchair/walker route
//   across weighted campus corridors (edge weight = slope/effort cost).
// Concepts: Weighted graph, min-heap priority_queue, edge relaxation
// Target Complexity: O((V + E) log V) time, O(V + E) space

#include <iostream>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

int main() {
    const int inf = std::numeric_limits<int>::max();
    int n = 4; // 0: Entrance, 1: Ramp-A, 2: Elevator-B, 3: Gait-Lab
    std::vector<std::vector<std::pair<int, int>>> adj(n);
    adj[0].push_back({1, 4});
    adj[0].push_back({2, 2});
    adj[2].push_back({1, 1});
    adj[1].push_back({3, 3});
    adj[2].push_back({3, 7});

    std::vector<int> dist(n, inf);
    using Node = std::pair<int, int>; // (effort, vertex)
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;

    dist[0] = 0;
    pq.push({0, 0});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    std::cout << "Minimum wheelchair effort Entrance -> Gait-Lab: " << dist[3] << "\n";
    return 0;
}
