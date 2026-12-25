// ZE05. [CF ~1800] Meet-in-the-Middle - Optimal 40-Exercise Subset (Problem Solving)
// Problem: Given N <= 40 therapy exercises with durations d[i] and a target
//   budget T, find the maximum achievable total duration <= T.
// Why Meet-in-the-Middle? 2^40 is too slow, but 2^20 (~10^6) per half + binary search works!
// Complexity: O(N * 2^(N/2)) time, O(2^(N/2)) space.

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

std::vector<long long> subsetSums(const std::vector<int>& a, size_t l, size_t r) {
    std::vector<long long> sums = {0};
    for (size_t i = l; i < r; ++i) {
        size_t curSize = sums.size();
        for (size_t j = 0; j < curSize; ++j) {
            sums.push_back(sums[j] + a[i]);
        }
    }
    return sums;
}

long long bestDurationUnderBudget(const std::vector<int>& d, long long budget) {
    size_t mid = d.size() / 2;
    auto leftSums = subsetSums(d, 0, mid);
    auto rightSums = subsetSums(d, mid, d.size());
    std::sort(rightSums.begin(), rightSums.end());

    long long best = 0;
    for (long long ls : leftSums) {
        if (ls > budget) continue;
        long long rem = budget - ls;
        auto it = std::upper_bound(rightSums.begin(), rightSums.end(), rem);
        if (it != rightSums.begin()) {
            best = std::max(best, ls + *std::prev(it));
        }
    }
    return best;
}

int main() {
    std::vector<int> durations = {12, 17, 23, 8, 19, 14};
    assert(bestDurationUnderBudget(durations, 45) == 45); // 12 + 19 + 14 = 45
    assert(bestDurationUnderBudget(durations, 10) == 8);
    std::cout << "ZE05 passed Meet-in-the-Middle tests.\n";
    return 0;
}
