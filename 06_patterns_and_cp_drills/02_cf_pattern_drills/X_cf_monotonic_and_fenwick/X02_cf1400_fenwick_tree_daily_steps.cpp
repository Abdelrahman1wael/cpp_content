// X02. [CF ~1400] Fenwick Tree (BIT) - Dynamic Cumulative Gait Steps
// CerebraCare Problem: Support O(log N) point increments (adding extra rehab steps
//   on day i) and O(log N) range-sum queries [L, R] over a 1-indexed schedule.
// Approach: Binary Indexed Tree using `idx & -idx`.
// Complexity: O(log N) update and prefix/range query, O(N) space.

#include <iostream>
#include <vector>

class FenwickTree {
private:
    std::vector<long long> bit;
public:
    explicit FenwickTree(int n) : bit(n + 1, 0) {}

    void add(int idx, long long delta) {
        for (; idx < static_cast<int>(bit.size()); idx += idx & -idx) {
            bit[idx] += delta;
        }
    }

    long long prefixSum(int idx) const {
        long long sum = 0;
        for (; idx > 0; idx -= idx & -idx) {
            sum += bit[idx];
        }
        return sum;
    }

    long long rangeSum(int l, int r) const {
        return prefixSum(r) - prefixSum(l - 1);
    }
};

int main() {
    FenwickTree ft(6);
    std::vector<int> steps = {400, 500, 450, 600, 550, 700};
    for (int i = 0; i < 6; ++i) ft.add(i + 1, steps[i]);

    std::cout << "Steps [Day 2..5]: " << ft.rangeSum(2, 5) << "\n";
    ft.add(3, 100); // Patient walked 100 extra steps on Day 3
    std::cout << "Updated [Day 2..5]: " << ft.rangeSum(2, 5) << "\n";
    return 0;
}
