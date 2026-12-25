// J05. Segment Tree - Dynamic Daily Step-Count Queries & Updates
// CerebraCare Context: Support both O(log N) updates when a patient's daily
//   gait-step count is corrected and O(log N) range-sum queries over [L, R].
// Concepts: Segment tree build, point update, range sum query
// Target Complexity: O(N) build, O(log N) update and range query

#include <iostream>
#include <vector>

class StepSegmentTree {
private:
    int n;
    std::vector<long long> tree;

    void build(const std::vector<int>& a, int node, int l, int r) {
        if (l == r) {
            tree[node] = a[l];
            return;
        }
        int mid = l + (r - l) / 2;
        build(a, 2 * node, l, mid);
        build(a, 2 * node + 1, mid + 1, r);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    void update(int node, int l, int r, int idx, int val) {
        if (l == r) {
            tree[node] = val;
            return;
        }
        int mid = l + (r - l) / 2;
        if (idx <= mid) update(2 * node, l, mid, idx, val);
        else update(2 * node + 1, mid + 1, r, idx, val);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    long long query(int node, int l, int r, int ql, int qr) const {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return tree[node];
        int mid = l + (r - l) / 2;
        return query(2 * node, l, mid, ql, qr) +
               query(2 * node + 1, mid + 1, r, ql, qr);
    }

public:
    explicit StepSegmentTree(const std::vector<int>& a)
        : n(static_cast<int>(a.size())), tree(4 * n, 0) {
        if (n > 0) build(a, 1, 0, n - 1);
    }

    void setDaySteps(int idx, int val) { update(1, 0, n - 1, idx, val); }
    long long rangeSteps(int l, int r) const { return query(1, 0, n - 1, l, r); }
};

int main() {
    std::vector<int> steps = {400, 520, 480, 610, 590, 640};
    StepSegmentTree seg(steps);

    std::cout << "Initial steps [Day 1..4]: " << seg.rangeSteps(1, 4) << "\n";
    seg.setDaySteps(2, 550); // Correct Day 2 wearable sensor reading
    std::cout << "Updated steps [Day 1..4]: " << seg.rangeSteps(1, 4) << "\n";
    return 0;
}
