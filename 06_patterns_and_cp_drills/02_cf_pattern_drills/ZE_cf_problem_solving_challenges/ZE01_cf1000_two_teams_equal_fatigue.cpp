// ZE01. [CF ~1000] Equal-Fatigue Prefix/Suffix Split (Problem Solving)
// Problem: Given N therapy exercises with fatigue costs f[0..N-1], find how
//   many split indices i (0 <= i < N-1) divide the day into Morning [0..i] and
//   Afternoon [i+1..N-1] with equal total fatigue, and find the minimum |M - A|.
// Constraints: 2 <= N <= 10^5, 0 <= f[i] <= 10^4 (use long long for sums).
// Complexity: O(N) time, O(1) extra space.

#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <vector>

// [SIMPLE] Count exact equal-fatigue splits
int countEqualSplits(const std::vector<int>& f) {
    long long total = std::accumulate(f.begin(), f.end(), 0LL);
    long long pref = 0;
    int ways = 0;
    for (size_t i = 0; i + 1 < f.size(); ++i) {
        pref += f[i];
        if (pref * 2 == total) ++ways;
    }
    return ways;
}

// [MEDIUM] Minimum possible |Morning - Afternoon| fatigue difference
long long minSplitImbalance(const std::vector<int>& f) {
    long long total = std::accumulate(f.begin(), f.end(), 0LL);
    long long pref = 0, bestDiff = total;
    for (size_t i = 0; i + 1 < f.size(); ++i) {
        pref += f[i];
        long long suf = total - pref;
        bestDiff = std::min(bestDiff, std::llabs(pref - suf));
    }
    return bestDiff;
}

int main() {
    assert(countEqualSplits({10, 20, 15, 15}) == 1);
    assert(minSplitImbalance({10, 25, 15, 10}) == 10);
    std::cout << "ZE01 passed all problem-solving tests.\n";
    return 0;
}
