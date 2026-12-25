// T02. [CF ~1300] Binary Search on Answer - Split Exercises Across D Days
// CerebraCare Problem: Partition N ordered therapy exercises with fatigue weights
//   into at most D consecutive days so the maximum single-day fatigue is minimized.
// Approach: Binary search on maxDailyFatigue in [max(w), sum(w)].
// Complexity: O(N log(sum W)) time, O(1) extra space.

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

bool canSplit(const std::vector<int>& w, int maxDays, long long limit) {
    int days = 1;
    long long cur = 0;
    for (int x : w) {
        if (cur + x > limit) {
            ++days;
            cur = x;
        } else {
            cur += x;
        }
    }
    return days <= maxDays;
}

long long minPeakDayFatigue(const std::vector<int>& w, int maxDays) {
    long long lo = *std::max_element(w.begin(), w.end());
    long long hi = std::accumulate(w.begin(), w.end(), 0LL);
    long long ans = hi;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (canSplit(w, maxDays, mid)) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return ans;
}

int main() {
    std::vector<int> fatigue = {15, 25, 20, 30, 10, 25};
    std::cout << "Minimized peak day fatigue (3 days): "
              << minPeakDayFatigue(fatigue, 3) << "\n";
    return 0;
}
