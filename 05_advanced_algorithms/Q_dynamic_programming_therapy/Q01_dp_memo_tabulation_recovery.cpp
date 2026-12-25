// Q01. Dynamic Programming - Memoization vs Tabulation (Recovery Steps)
// CerebraCare Context: Count distinct ways a patient can reach step N on a
//   rehab staircase taking 1-step or 2-step progressions, avoiding O(2^N) recomputation.
// Concepts: Overlapping subproblems, top-down memoization, bottom-up tabulation
// Target Complexity: O(N) time, O(N) space (or O(1) space-optimized)

#include <iostream>
#include <vector>

long long climbMemo(int n, std::vector<long long>& memo) {
    if (n <= 1) return 1;
    if (memo[n] != -1) return memo[n];
    return memo[n] = climbMemo(n - 1, memo) + climbMemo(n - 2, memo);
}

long long climbTabulation(int n) {
    if (n <= 1) return 1;
    std::vector<long long> dp(n + 1, 0);
    dp[0] = dp[1] = 1;
    for (int i = 2; i <= n; ++i) dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}

int main() {
    int targetSteps = 10;
    std::vector<long long> memo(targetSteps + 1, -1);
    std::cout << "Step progressions (Memoization): " << climbMemo(targetSteps, memo) << "\n";
    std::cout << "Step progressions (Tabulation) : " << climbTabulation(targetSteps) << "\n";
    return 0;
}
