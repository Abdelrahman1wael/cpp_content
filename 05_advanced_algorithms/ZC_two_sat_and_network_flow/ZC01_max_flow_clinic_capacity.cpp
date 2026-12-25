// ZC01. Max Flow (Edmonds-Karp) - Clinic Therapist & Room Capacity
// CerebraCare Context: Model clinic capacity as a flow network (Source ->
//   Specialists -> Therapy Rooms -> Sink) and compute maximum concurrent patients.
// Concepts: Residual graph, BFS augmenting path, Edmonds-Karp max flow
// Complexity: O(V * E^2) time, O(V^2) space

#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

// [SIMPLE] Add directed capacity edge to residual matrix
void addCapacityEdge(std::vector<std::vector<int>>& cap, int u, int v, int c) {
    cap[u][v] += c;
}

// [MEDIUM] BFS to find shortest augmenting path and return bottleneck flow
int bfsAugment(int s, int t, const std::vector<std::vector<int>>& cap,
               std::vector<int>& parent) {
    std::fill(parent.begin(), parent.end(), -1);
    parent[s] = -2;
    std::queue<std::pair<int, int>> q;
    q.push({s, 1000000000});

    while (!q.empty()) {
        auto [u, flow] = q.front();
        q.pop();
        for (int v = 0; v < static_cast<int>(cap.size()); ++v) {
            if (parent[v] == -1 && cap[u][v] > 0) {
                parent[v] = u;
                int nextFlow = std::min(flow, cap[u][v]);
                if (v == t) return nextFlow;
                q.push({v, nextFlow});
            }
        }
    }
    return 0;
}

// [HARD] Edmonds-Karp Max-Flow
int maxClinicThroughput(int n, int s, int t, std::vector<std::vector<int>> cap) {
    int totalFlow = 0;
    std::vector<int> parent(n);
    int pushed = 0;
    while ((pushed = bfsAugment(s, t, cap, parent)) > 0) {
        totalFlow += pushed;
        int cur = t;
        while (cur != s) {
            int prev = parent[cur];
            cap[prev][cur] -= pushed;
            cap[cur][prev] += pushed;
            cur = prev;
        }
    }
    return totalFlow;
}

int main() {
    // 0:Source, 1:PT-Lead, 2:OT-Lead, 3:GaitLab, 4:OTRoom, 5:Sink
    std::vector<std::vector<int>> cap(6, std::vector<int>(6, 0));
    addCapacityEdge(cap, 0, 1, 3);
    addCapacityEdge(cap, 0, 2, 2);
    addCapacityEdge(cap, 1, 3, 2);
    addCapacityEdge(cap, 1, 4, 1);
    addCapacityEdge(cap, 2, 4, 2);
    addCapacityEdge(cap, 3, 5, 2);
    addCapacityEdge(cap, 4, 5, 3);

    std::cout << "Max concurrent clinic patient throughput: "
              << maxClinicThroughput(6, 0, 5, cap) << "\n";
    return 0;
}
