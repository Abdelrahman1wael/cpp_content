// T04. [CF ~1500] K-th Smallest Pairwise Gait-Cadence Difference
// CerebraCare Problem: Given N gait-cadence measurements, find the K-th smallest
//   absolute difference |c[i] - c[j]| (i < j) to inspect cohort variability.
// Approach: Sort cadences, binary search on difference D, count pairs <= D via two pointers.
// Complexity: O(N log N + N log(maxDiff)) time, O(1) extra space.

#include <algorithm>
#include <iostream>
#include <vector>

long long countPairsWithDiffAtMost(const std::vector<int>& a, int diff) {
    long long cnt = 0;
    size_t l = 0;
    for (size_t r = 0; r < a.size(); ++r) {
        while (a[r] - a[l] > diff) ++l;
        cnt += static_cast<long long>(r - l);
    }
    return cnt;
}

int kthSmallestCadenceDiff(std::vector<int> a, long long k) {
    std::sort(a.begin(), a.end());
    int lo = 0, hi = a.back() - a.front(), ans = hi;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (countPairsWithDiffAtMost(a, mid) >= k) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return ans;
}

int main() {
    std::vector<int> cadences = {70, 74, 80, 88};
    std::cout << "3rd smallest cadence difference: " << kthSmallestCadenceDiff(cadences, 3) << "\n";
    return 0;
}
