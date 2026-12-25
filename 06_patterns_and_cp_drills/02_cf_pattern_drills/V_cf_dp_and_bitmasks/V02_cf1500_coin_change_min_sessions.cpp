// V02. [CF ~1500] Minimum Therapy Blocks DP (Coin Change Pattern)
// CerebraCare Problem: Given standard therapy block durations (e.g., 10, 15, 25 min),
//   find the minimum number of blocks needed to reach an exact T-minute prescription.
// Approach: Bottom-up unbounded DP over target minutes [0 .. T].
// Complexity: O(T * K) time, O(T) space.

#include <algorithm>
#include <iostream>
#include <vector>

int minTherapyBlocks(const std::vector<int>& blocks, int targetMin) {
    const int inf = targetMin + 1;
    std::vector<int> dp(targetMin + 1, inf);
    dp[0] = 0;
    for (int t = 1; t <= targetMin; ++t) {
        for (int b : blocks) {
            if (b <= t) dp[t] = std::min(dp[t], dp[t - b] + 1);
        }
    }
    return (dp[targetMin] > targetMin) ? -1 : dp[targetMin];
}

int main() {
    std::vector<int> blocks = {10, 15, 25};
    std::cout << "Min blocks for 55 min: " << minTherapyBlocks(blocks, 55) << "\n";
    return 0;
}
