// E7. Recursion + DP - 0-1 Knapsack Session Plan
// CerebraCare Context: Maximize therapeutic value within a limited session duration W.
// Concepts: 0-1 Knapsack memoization
// Target Complexity: O(N * W) time

#include <iostream>
#include <vector>
#include <algorithm>

int knap(int idx, int remW, const std::vector<int>& dur, const std::vector<int>& val,
         std::vector<std::vector<int>>& dp) {
    if (idx == static_cast<int>(dur.size()) || remW == 0) return 0;
    if (dp[idx][remW] != -1) return dp[idx][remW];
    int skip = knap(idx + 1, remW, dur, val, dp);
    int take = (dur[idx] <= remW) ? val[idx] + knap(idx + 1, remW - dur[idx], dur, val, dp) : 0;
    return dp[idx][remW] = std::max(skip, take);
}

int main() {
    std::vector<int> dur = {10, 20, 30}, val = {60, 100, 120};
    int W = 30;
    std::vector<std::vector<int>> dp(3, std::vector<int>(W + 1, -1));
    std::cout << "Max value in 30m: " << knap(0, W, dur, val, dp) << "\n";
    return 0;
}
