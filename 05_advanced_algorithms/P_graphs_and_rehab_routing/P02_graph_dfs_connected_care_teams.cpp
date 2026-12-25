// P02. Graph DFS - Connected Multidisciplinary Care Teams
// CerebraCare Context: Count independent care-team clusters (PT, OT, Speech,
//   Neurologist) collaborating across a clinic network using Depth-First Search.
// Concepts: DFS traversal, visited array, connected components
// Target Complexity: O(V + E) time, O(V) space

#include <iostream>
#include <vector>

void dfs(int u, const std::vector<std::vector<int>>& adj, std::vector<bool>& visited) {
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) dfs(v, adj, visited);
    }
}

int main() {
    int n = 6; // 6 clinicians
    std::vector<std::vector<int>> adj(n);
    auto addLink = [&](int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    };
    addLink(0, 1); addLink(1, 2); // Care Team 1: clinicians 0,1,2
    addLink(3, 4);                // Care Team 2: clinicians 3,4
    // Clinician 5 is independent

    std::vector<bool> visited(n, false);
    int teams = 0;
    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            ++teams;
            dfs(i, adj, visited);
        }
    }
    std::cout << "Connected care-team clusters: " << teams << "\n";
    return 0;
}
