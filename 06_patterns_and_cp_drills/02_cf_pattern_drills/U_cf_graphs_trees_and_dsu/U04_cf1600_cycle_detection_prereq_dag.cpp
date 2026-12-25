// U04. [CF ~1600] Directed Cycle Detection - Validating Therapy Prerequisite DAG
// CerebraCare Problem: Verify that a clinician-authored motor-skill prerequisite
//   graph has no circular dependencies before generating a patient roadmap.
// Approach: 3-state DFS (0=unvisited, 1=visiting/on-stack, 2=done).
// Complexity: O(V + E) time, O(V) space.

#include <iostream>
#include <vector>

bool hasCycleDfs(int u, const std::vector<std::vector<int>>& adj, std::vector<int>& state) {
    state[u] = 1;
    for (int v : adj[u]) {
        if (state[v] == 1) return true;
        if (state[v] == 0 && hasCycleDfs(v, adj, state)) return true;
    }
    state[u] = 2;
    return false;
}

bool containsCycle(int n, const std::vector<std::vector<int>>& adj) {
    std::vector<int> state(n, 0);
    for (int i = 0; i < n; ++i) {
        if (state[i] == 0 && hasCycleDfs(i, adj, state)) return true;
    }
    return false;
}

int main() {
    std::vector<std::vector<int>> validDag = {{1}, {2}, {}};
    std::vector<std::vector<int>> cyclic   = {{1}, {2}, {0}};
    std::cout << "Valid DAG has cycle? " << (containsCycle(3, validDag) ? "YES" : "NO") << "\n";
    std::cout << "Cyclic plan has cycle? " << (containsCycle(3, cyclic) ? "YES" : "NO") << "\n";
    return 0;
}
