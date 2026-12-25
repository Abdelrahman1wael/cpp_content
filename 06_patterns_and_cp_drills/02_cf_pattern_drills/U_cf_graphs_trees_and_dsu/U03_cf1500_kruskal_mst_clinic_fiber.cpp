// U03. [CF ~1500] Kruskal's MST (DSU) - Minimum-Cost Telemetry Cabling
// CerebraCare Problem: Connect N gait-lab sensor stations with minimum total
//   fiber-optic cable length using Kruskal's Minimum Spanning Tree algorithm.
// Approach: Sort edges by weight + Disjoint Set Union (path compression + rank).
// Complexity: O(M log M) time, O(N + M) space.

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

struct Edge { int u, v, cost; };

struct DSU {
    std::vector<int> p, r;
    explicit DSU(int n) : p(n), r(n, 0) { std::iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : (p[x] = find(p[x])); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (r[a] < r[b]) std::swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) ++r[a];
        return true;
    }
};

int main() {
    int n = 4;
    std::vector<Edge> edges = {{0, 1, 10}, {0, 2, 6}, {0, 3, 5}, {1, 3, 15}, {2, 3, 4}};
    std::sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.cost < b.cost;
    });

    DSU dsu(n);
    int totalCost = 0;
    for (const auto& e : edges) {
        if (dsu.unite(e.u, e.v)) totalCost += e.cost;
    }
    std::cout << "Minimum gait-lab telemetry cabling cost: " << totalCost << " m\n";
    return 0;
}
