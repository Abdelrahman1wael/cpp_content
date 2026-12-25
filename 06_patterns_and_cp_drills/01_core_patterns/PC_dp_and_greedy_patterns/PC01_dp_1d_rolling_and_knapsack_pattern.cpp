// PATTERN PC01: 1D Rolling DP & 0/1 Knapsack Pattern
// When to Use:
//   - 1D Rolling DP: State depends only on i-1 and i-2 (Fibonacci, non-adjacent gains).
//   - 0/1 Knapsack: Choose items with cost & value under capacity W (reverse loop!).
// Complexity: Rolling O(N) time O(1) space; Knapsack O(N * W) time O(W) space.

#include <algorithm>
#include <iostream>
#include <vector>

// Pattern A: O(1)-Space Rolling State DP (max non-adjacent sum)
int rollingNonAdjacentMax(const std::vector<int>& values) {
    int prev2 = 0, prev1 = 0;
    for (int v : values) {
        int cur = std::max(prev1, prev2 + v);
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

// Pattern B: 1D Space-Optimized 0/1 Knapsack (iterate capacity W -> cost[i] descending)
int knapsack01(int capacity, const std::vector<int>& cost, const std::vector<int>& value) {
    std::vector<int> dp(capacity + 1, 0);
    for (size_t i = 0; i < cost.size(); ++i) {
        for (int w = capacity; w >= cost[i]; --w) {
            dp[w] = std::max(dp[w], dp[w - cost[i]] + value[i]);
        }
    }
    return dp[capacity];
}

int main() {
    std::cout << "Rolling max gain: " << rollingNonAdjacentMax({10, 25, 15, 30}) << "\n";
    std::cout << "0/1 Knapsack max: " << knapsack01(45, {15, 25, 30}, {12, 22, 28}) << "\n";
    return 0;
}
