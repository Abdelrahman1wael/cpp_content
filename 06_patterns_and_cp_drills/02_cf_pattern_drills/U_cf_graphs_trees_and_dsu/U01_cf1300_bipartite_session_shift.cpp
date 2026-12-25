// U01. [CF ~1300] Bipartite Graph Check - Morning vs Afternoon Therapy Shifts
// CerebraCare Problem: Given N therapy sessions and M conflict pairs (two sessions
//   sharing the same specialist cannot be in the same shift), check if all sessions
//   can be 2-colored into Morning (0) and Afternoon (1) shifts.
// Approach: BFS 2-coloring across all connected components.
// Complexity: O(N + M) time, O(N + M) space.

#include <iostream>
#include <queue>
#include <vector>

bool isBipartiteSchedule(int n, const std::vector<std::vector<int>>& adj) {
    std::vector<int> color(n, -1);
    for (int i = 0; i < n; ++i) {
        if (color[i] != -1) continue;
        std::queue<int> q;
        color[i] = 0;
        q.push(i);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (color[v] == -1) {
                    color[v] = color[u] ^ 1;
                    q.push(v);
                } else if (color[v] == color[u]) {
                    return false;
                }
            }
        }
    }
    return true;
}

int main() {
    std::vector<std::vector<int>> adj1 = {{1}, {0, 2}, {1, 3}, {2}};
    std::vector<std::vector<int>> adj2 = {{1, 2}, {0, 2}, {0, 1}}; // Odd cycle
    std::cout << "Schedule 1 valid 2-shift? " << (isBipartiteSchedule(4, adj1) ? "YES" : "NO") << "\n";
    std::cout << "Schedule 2 valid 2-shift? " << (isBipartiteSchedule(3, adj2) ? "YES" : "NO") << "\n";
    return 0;
}
