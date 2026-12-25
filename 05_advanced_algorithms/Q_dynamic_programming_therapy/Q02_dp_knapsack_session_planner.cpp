// Q02. 0/1 Knapsack DP - Optimal Therapy Session Planner
// CerebraCare Context: Select exercises to maximize total motor-score gain
//   without exceeding the patient's 60-minute fatigue budget.
// Concepts: 1D space-optimized 0/1 Knapsack DP
// Target Complexity: O(N * W) time, O(W) space

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    const int budgetMin = 60;
    std::vector<int> duration = {15, 25, 30, 20};
    std::vector<int> motorGain = {12, 22, 28, 16};

    std::vector<int> dp(budgetMin + 1, 0);
    for (size_t i = 0; i < duration.size(); ++i) {
        for (int w = budgetMin; w >= duration[i]; --w) {
            dp[w] = std::max(dp[w], dp[w - duration[i]] + motorGain[i]);
        }
    }

    std::cout << "Max motor gain within " << budgetMin << " min: " << dp[budgetMin] << "\n";
    return 0;
}
