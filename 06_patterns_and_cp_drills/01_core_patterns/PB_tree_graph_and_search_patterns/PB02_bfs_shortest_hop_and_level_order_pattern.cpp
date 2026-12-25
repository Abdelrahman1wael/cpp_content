// PATTERN PB02: Breadth-First Search (Unweighted Shortest Path & Level-Order)
// When to Use: Finding minimum hops in clinic layouts, level-order tree/graph
//   traversal, or multi-source spreading from nearest accessible stations.
// Complexity: O(V + E) time, O(V) space.

#include <iostream>
#include <queue>
#include <vector>

std::vector<int> bfsDistances(int start, const std::vector<std::vector<int>>& adj) {
    std::vector<int> dist(adj.size(), -1);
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
    return dist;
}

int main() {
    std::vector<std::vector<int>> clinic = {{1, 2}, {0, 3}, {0, 3}, {1, 2}};
    auto dist = bfsDistances(0, clinic);
    std::cout << "Hops from Entrance (0): ";
    for (int d : dist) std::cout << d << " ";
    std::cout << "\n";
    return 0;
}
