// Q04. Edit Distance (Levenshtein) - Gait Phase Sequence Alignment
// CerebraCare Context: Measure how many insertions, deletions, or substitutions
//   separate an observed gait-phase sequence from the ideal target pattern
//   (e.g., H=HeelStrike, F=FootFlat, M=MidStance, T=ToeOff).
// Concepts: 2D string DP, edit distance table
// Target Complexity: O(N * M) time, O(N * M) space

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int editDistance(const std::string& observed, const std::string& target) {
    size_t n = observed.size(), m = target.size();
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));
    for (size_t i = 0; i <= n; ++i) dp[i][0] = static_cast<int>(i);
    for (size_t j = 0; j <= m; ++j) dp[0][j] = static_cast<int>(j);

    for (size_t i = 1; i <= n; ++i) {
        for (size_t j = 1; j <= m; ++j) {
            if (observed[i - 1] == target[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                dp[i][j] = 1 + std::min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
            }
        }
    }
    return dp[n][m];
}

int main() {
    std::string idealGait    = "HFMT"; // Heel-Strike, Foot-Flat, Mid-Stance, Toe-Off
    std::string observedGait = "FMT";  // Missing Heel-Strike (equinus gait pattern)

    std::cout << "Gait sequence edit distance ('" << observedGait << "' vs '"
              << idealGait << "'): " << editDistance(observedGait, idealGait) << "\n";
    return 0;
}
