// I09. Static Range Queries - Gait Telemetry Analytics
// CerebraCare Context: Answer fast range queries over recorded daily gait-step
//   counts: Prefix Sum (range total), Sparse Table (range min/max/GCD), and
//   Mo's Algorithm (offline distinct-score count in [L, R]).
// Concepts: Prefix Sum O(1), Sparse Table O(1) RMQ, Mo's Algorithm O((N+Q) sqrt N)
// Target Complexity: Prefix O(N)/O(1); Sparse Table O(N log N)/O(1); Mo O((N+Q) sqrt N)

#include <algorithm>
#include <cmath>
#include <iostream>
#include <numeric>
#include <vector>

struct PrefixSum {
    std::vector<long long> pref;
    explicit PrefixSum(const std::vector<long long>& a) : pref(a.size() + 1, 0) {
        for (size_t i = 0; i < a.size(); ++i) pref[i + 1] = pref[i] + a[i];
    }
    long long query(int l, int r) const {
        return (l > r) ? 0 : pref[r + 1] - pref[l];
    }
};

struct SparseTableMin {
    std::vector<std::vector<long long>> st;
    std::vector<int> lg;

    explicit SparseTableMin(const std::vector<long long>& a) {
        int n = static_cast<int>(a.size());
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; ++i) lg[i] = lg[i / 2] + 1;
        int kMax = lg[n] + 1;
        st.assign(kMax, std::vector<long long>(n));
        st[0] = a;
        for (int k = 1; k < kMax; ++k) {
            for (int i = 0; i + (1 << k) <= n; ++i) {
                st[k][i] = std::min(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
            }
        }
    }

    long long queryMin(int l, int r) const {
        int k = lg[r - l + 1];
        return std::min(st[k][l], st[k][r - (1 << k) + 1]);
    }
};

struct MoQuery {
    int l, r, idx;
};

std::vector<int> mosDistinctCount(const std::vector<int>& a, std::vector<MoQuery> queries) {
    int n = static_cast<int>(a.size());
    int block = std::max(1, static_cast<int>(std::sqrt(n)));
    std::sort(queries.begin(), queries.end(), [block](const MoQuery& x, const MoQuery& y) {
        int bx = x.l / block, by = y.l / block;
        if (bx != by) return bx < by;
        return (bx & 1) ? (x.r > y.r) : (x.r < y.r);
    });

    int maxVal = *std::max_element(a.begin(), a.end());
    std::vector<int> freq(maxVal + 1, 0);
    std::vector<int> ans(queries.size(), 0);
    int distinct = 0, curL = 0, curR = -1;

    auto add = [&](int idx) { if (++freq[a[idx]] == 1) ++distinct; };
    auto remove = [&](int idx) { if (--freq[a[idx]] == 0) --distinct; };

    for (const auto& q : queries) {
        while (curL > q.l) add(--curL);
        while (curR < q.r) add(++curR);
        while (curL < q.l) remove(curL++);
        while (curR > q.r) remove(curR--);
        ans[q.idx] = distinct;
    }
    return ans;
}

int main() {
    std::vector<long long> dailySteps = {420, 510, 480, 600, 550, 490, 630};
    PrefixSum ps(dailySteps);
    SparseTableMin rmq(dailySteps);

    std::cout << "Steps total [Day 1..4] : " << ps.query(1, 4) << "\n";
    std::cout << "Min steps   [Day 1..4] : " << rmq.queryMin(1, 4) << "\n";

    std::vector<int> activityCodes = {1, 2, 1, 3, 4, 2, 4};
    auto distinctCounts = mosDistinctCount(activityCodes, {{0, 3, 0}, {2, 6, 1}});
    std::cout << "Distinct activities [0..3]: " << distinctCounts[0] << "\n";
    std::cout << "Distinct activities [2..6]: " << distinctCounts[1] << "\n";
    return 0;
}
