// P04. Topological Sort (Kahn's Algorithm) - Motor Skill Prerequisites
// CerebraCare Context: Order Cerebral Palsy motor-rehabilitation milestones
//   respecting clinical prerequisites (Head Control -> Sitting -> Standing -> Gait).
// Concepts: Directed Acyclic Graph (DAG), in-degree array, Kahn's BFS ordering
// Target Complexity: O(V + E) time, O(V + E) space

#include <iostream>
#include <queue>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> skills = {
        "Head Control", "Trunk Sitting", "Supported Standing", "Independent Gait"
    };
    int n = static_cast<int>(skills.size());
    std::vector<std::vector<int>> adj(n);
    std::vector<int> indeg(n, 0);

    auto addPrereq = [&](int u, int v) {
        adj[u].push_back(v);
        indeg[v]++;
    };
    addPrereq(0, 1);
    addPrereq(1, 2);
    addPrereq(2, 3);

    std::queue<int> q;
    for (int i = 0; i < n; ++i) {
        if (indeg[i] == 0) q.push(i);
    }

    std::cout << "=== Recommended Motor Progression Order ===\n";
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        std::cout << "  -> " << skills[u] << "\n";
        for (int v : adj[u]) {
            if (--indeg[v] == 0) q.push(v);
        }
    }
    return 0;
}
