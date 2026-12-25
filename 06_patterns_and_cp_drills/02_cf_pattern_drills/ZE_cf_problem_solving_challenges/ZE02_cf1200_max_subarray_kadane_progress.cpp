// ZE02. [CF ~1200] Kadane & Circular Kadane - Best Motor-Gain Window (Problem Solving)
// Problem: Given N daily motor-score deltas (can be negative on fatigue/spasm days),
//   find the maximum contiguous gain (linear) AND maximum cyclic weekly gain.
// Constraints: 1 <= N <= 10^5, -10^4 <= d[i] <= 10^4.
// Edge Case: If all elements are negative, circular Kadane must return max(d).
// Complexity: O(N) time, O(1) extra space.

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// [MEDIUM] Standard Kadane's algorithm
long long maxSubarrayGain(const std::vector<int>& d) {
    long long cur = d[0], best = d[0];
    for (size_t i = 1; i < d.size(); ++i) {
        cur = std::max<long long>(d[i], cur + d[i]);
        best = std::max(best, cur);
    }
    return best;
}

// [HARD] Circular Kadane: max(normalKadane, totalSum - minSubarray)
long long maxCircularGain(const std::vector<int>& d) {
    long long total = 0;
    long long curMax = d[0], bestMax = d[0];
    long long curMin = d[0], bestMin = d[0];
    for (size_t i = 0; i < d.size(); ++i) {
        total += d[i];
        if (i > 0) {
            curMax = std::max<long long>(d[i], curMax + d[i]);
            bestMax = std::max(bestMax, curMax);
            curMin = std::min<long long>(d[i], curMin + d[i]);
            bestMin = std::min(bestMin, curMin);
        }
    }
    if (bestMax < 0) return bestMax; // All negative edge case
    return std::max(bestMax, total - bestMin);
}

int main() {
    assert(maxSubarrayGain({-2, 4, -1, 5, -3}) == 8);
    assert(maxCircularGain({5, -3, 5}) == 10);
    assert(maxCircularGain({-4, -2, -7}) == -2);
    std::cout << "ZE02 passed all Kadane problem-solving tests.\n";
    return 0;
}
