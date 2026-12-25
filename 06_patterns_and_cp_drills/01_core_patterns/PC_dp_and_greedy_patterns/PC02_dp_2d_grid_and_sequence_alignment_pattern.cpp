// PATTERN PC02: 2D Grid DP & Two-Sequence DP (LCS / Edit Distance)
// When to Use: Path counting/min-cost on 2D grids, or comparing two sequences
//   (e.g., observed vs ideal Cerebral Palsy gait-phase sequences).
// Complexity: O(N * M) time, O(N * M) space.

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// Pattern A: Two-Sequence DP (Longest Common Subsequence length)
int lcsLength(const std::string& a, const std::string& b) {
    size_t n = a.size(), m = b.size();
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));
    for (size_t i = 1; i <= n; ++i) {
        for (size_t j = 1; j <= m; ++j) {
            if (a[i - 1] == b[j - 1]) dp[i][j] = dp[i - 1][j - 1] + 1;
            else dp[i][j] = std::max(dp[i - 1][j], dp[i][j - 1]);
        }
    }
    return dp[n][m];
}

int main() {
    std::cout << "Gait phase LCS ('HFMT' vs 'HFT'): " << lcsLength("HFMT", "HFT") << "\n";
    return 0;
}
