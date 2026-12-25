// E6. Subset Sum - Target Motor Score & Partition Problem Solving (Simple -> Medium -> Hard)
// Problem Solving: Determine if a subset of exercise gains hits an exact target,
//   and check if exercises can be partitioned into two equal-score halves.
// Complexity: O(N * T) DP time, O(T) space.

#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

// [SIMPLE/MEDIUM] Check if subset sums to exact target
bool canReachTarget(const std::vector<int>& gains, int target) {
    if (target < 0) return false;
    std::vector<bool> dp(target + 1, false);
    dp[0] = true;
    for (int g : gains) {
        for (int s = target; s >= g; --s) {
            if (dp[s - g]) dp[s] = true;
        }
    }
    return dp[target];
}

// [HARD] Equal-Sum Partition: can exercises be split into two equal-gain groups?
bool canPartitionEqual(const std::vector<int>& gains) {
    int total = std::accumulate(gains.begin(), gains.end(), 0);
    if (total % 2 != 0) return false;
    return canReachTarget(gains, total / 2);
}

int main() {
    assert(canReachTarget({5, 10, 12, 8}, 22) == true);
    assert(canPartitionEqual({5, 11, 5, 1}) == true);
    assert(canPartitionEqual({5, 10, 2}) == false);
    std::cout << "E06 passed all subset-sum & partition tests.\n";
    return 0;
}
