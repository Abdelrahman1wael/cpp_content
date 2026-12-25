// U02. [CF ~1400] Tree Diameter - Clinic Referral Network Span
// CerebraCare Problem: Given a tree of N regional Cerebral Palsy clinics, find
//   the longest shortest-path (diameter) between any two clinics.
// Approach: Two-BFS trick (farthest node from 0 -> farthest node from that).
// Complexity: O(N) time, O(N) space.

#include <iostream>
#include <queue>
#include <utility>
#include <vector>

std::pair<int, int> bfsFarthest(int start, const std::vector<std::vector<int>>& adj) {
    std::vector<int> dist(adj.size(), -1);
    std::queue<int> q;
    dist[start] = 0;
    q.push(start);
    int farNode = start;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (dist[u] > dist[farNode]) farNode = u;
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return {farNode, dist[farNode]};
}

int main() {
    std::vector<std::vector<int>> tree = {
        {1, 2}, {0, 3, 4}, {0}, {1}, {1, 5}, {4}
    };
    auto [endA, _] = bfsFarthest(0, tree);
    auto [endB, diameter] = bfsFarthest(endA, tree);
    std::cout << "Referral network diameter: " << diameter
              << " hops (clinic " << endA << " to " << endB << ")\n";
    return 0;
}
