// V01. [CF ~1400] Non-Adjacent Max Gain DP (House Robber Pattern)
// CerebraCare Problem: Given N days of potential high-intensity PT motor gains,
//   maximize total gain without scheduling high-intensity PT on two adjacent days.
// Approach: O(1)-space rolling DP: dp[i] = max(dp[i-1], dp[i-2] + gain[i]).
// Complexity: O(N) time, O(1) extra space.

#include <algorithm>
#include <iostream>
#include <vector>

int maxNonAdjacentGain(const std::vector<int>& gain) {
    int prev2 = 0, prev1 = 0;
    for (int g : gain) {
        int cur = std::max(prev1, prev2 + g);
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

int main() {
    std::vector<int> dailyGain = {12, 20, 15, 25, 10, 18};
    std::cout << "Max motor gain (with rest days): " << maxNonAdjacentGain(dailyGain) << "\n";
    return 0;
}
