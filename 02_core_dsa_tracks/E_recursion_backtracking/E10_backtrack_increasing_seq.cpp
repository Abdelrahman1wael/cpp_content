// E10. Backtracking - Increasing Difficulty Sequences
// CerebraCare Context: Generate all combinations of K exercises from N levels in increasing difficulty.
// Concepts: Combination backtracking
// Target Complexity: O(C(N,K) * K)

#include <iostream>
#include <vector>

void gen(int start, int n, int k, std::vector<int>& cur) {
    if (static_cast<int>(cur.size()) == k) {
        for (int x : cur) std::cout << x << " ";
        std::cout << "\n";
        return;
    }
    for (int i = start; i <= n; ++i) {
        cur.push_back(i);
        gen(i + 1, n, k, cur);
        cur.pop_back();
    }
}

int main() {
    std::vector<int> cur;
    gen(1, 4, 2, cur);
    return 0;
}
