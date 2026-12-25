// D3. Prefix Sum - Range Totals & Zero-Sum Balance Problem Solving (Simple -> Medium -> Hard)
// Problem Solving: Build O(1) range-sum queries over daily motor-score deltas,
//   and find the longest contiguous period with net-zero change (balanced plateau).
// Complexity: O(N) build, O(1) range query, O(N) longest zero-sum subarray.

#include <algorithm>
#include <cassert>
#include <iostream>
#include <unordered_map>
#include <vector>

// [SIMPLE] Build 1-indexed prefix sum array
std::vector<long long> buildPrefix(const std::vector<int>& a) {
    std::vector<long long> pref(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); ++i) pref[i + 1] = pref[i] + a[i];
    return pref;
}

// [MEDIUM] O(1) inclusive range sum [L..R] (0-indexed)
long long rangeSum(const std::vector<long long>& pref, int l, int r) {
    return pref[r + 1] - pref[l];
}

// [HARD] Longest contiguous subarray with sum == 0
int longestZeroSumPlateau(const std::vector<int>& deltas) {
    std::unordered_map<long long, int> firstSeen;
    firstSeen[0] = -1;
    long long pref = 0;
    int bestLen = 0;
    for (int i = 0; i < static_cast<int>(deltas.size()); ++i) {
        pref += deltas[i];
        auto it = firstSeen.find(pref);
        if (it != firstSeen.end()) {
            bestLen = std::max(bestLen, i - it->second);
        } else {
            firstSeen[pref] = i;
        }
    }
    return bestLen;
}

int main() {
    auto p = buildPrefix({10, 20, 30, 40});
    assert(rangeSum(p, 1, 3) == 90);
    assert(longestZeroSumPlateau({3, -2, -1, 4, -4, 2}) == 5); // [-2,-1,4,-4] wait: indices 0..4 sum=0 -> len 5!
    std::cout << "D03 passed all prefix-sum problem-solving tests.\n";
    return 0;
}
