// L02. Disjoint Set Union (Union-Find) - Clinic Care Network Connectivity
// CerebraCare Context: Dynamically merge rehabilitation centers and therapists
//   into shared care networks and check if two clinics share a referral group.
// Concepts: Path compression, union by rank, connected() in ~O(alpha(N))
// Target Complexity: O(alpha(N)) amortized per find/unite

#include <iostream>
#include <numeric>
#include <vector>

class CareNetworkDSU {
private:
    std::vector<int> parent, rankVec;
public:
    explicit CareNetworkDSU(int n) : parent(n), rankVec(n, 0) {
        std::iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }

    void unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return;
        if (rankVec[ra] < rankVec[rb]) std::swap(ra, rb);
        parent[rb] = ra;
        if (rankVec[ra] == rankVec[rb]) rankVec[ra]++;
    }

    bool connected(int a, int b) { return find(a) == find(b); }
};

int main() {
    CareNetworkDSU dsu(5); // Clinics 0..4
    dsu.unite(0, 1);
    dsu.unite(1, 2);
    dsu.unite(3, 4);

    std::cout << "Clinic 0 & 2 linked? " << (dsu.connected(0, 2) ? "Yes" : "No") << "\n";
    std::cout << "Clinic 0 & 4 linked? " << (dsu.connected(0, 4) ? "Yes" : "No") << "\n";
    return 0;
}
