// ZC02. Maximum Bipartite Matching (Kuhn's Algorithm) - Therapist Assignment
// CerebraCare Context: Match N Cerebral Palsy patients to M qualified therapists
//   where each patient has a list of compatible specialists.
// Concepts: Bipartite graph, augmenting path DFS (Kuhn's algorithm)
// Complexity: O(V * E) time, O(V + E) space

#include <algorithm>
#include <iostream>
#include <vector>

// [SIMPLE] Check if patient u has at least one compatible therapist
bool hasCompatibleTherapist(const std::vector<std::vector<int>>& compat, int u) {
    return !compat[u].empty();
}

// [MEDIUM] DFS augmenting path for Kuhn's matching
bool tryMatchDfs(int u, const std::vector<std::vector<int>>& compat,
                 std::vector<int>& matchTherapist, std::vector<bool>& seen) {
    for (int v : compat[u]) {
        if (seen[v]) continue;
        seen[v] = true;
        if (matchTherapist[v] == -1 ||
            tryMatchDfs(matchTherapist[v], compat, matchTherapist, seen)) {
            matchTherapist[v] = u;
            return true;
        }
    }
    return false;
}

// [HARD] Compute maximum number of patient-therapist pairings
int maxTherapistMatches(int numPatients, int numTherapists,
                        const std::vector<std::vector<int>>& compat) {
    std::vector<int> matchTherapist(numTherapists, -1);
    int matched = 0;
    for (int u = 0; u < numPatients; ++u) {
        if (!hasCompatibleTherapist(compat, u)) continue;
        std::vector<bool> seen(numTherapists, false);
        if (tryMatchDfs(u, compat, matchTherapist, seen)) ++matched;
    }
    return matched;
}

int main() {
    std::vector<std::vector<int>> compat = {{0, 1}, {0}, {1, 2}};
    std::cout << "Maximum patient-therapist matches: "
              << maxTherapistMatches(3, 3, compat) << "\n";
    return 0;
}
