// Q03. Longest Increasing Subsequence (LIS) - Progress Milestone Streak
// CerebraCare Context: Find the longest strictly improving subsequence of
//   weekly motor-assessment scores despite occasional fatigue dips.
// Concepts: Patience sorting / binary search O(N log N) LIS
// Target Complexity: O(N log N) time, O(N) space

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> weeklyScores = {65, 70, 68, 74, 72, 79, 85, 81, 90};
    std::vector<int> tails;

    for (int s : weeklyScores) {
        auto it = std::lower_bound(tails.begin(), tails.end(), s);
        if (it == tails.end()) tails.push_back(s);
        else *it = s;
    }

    std::cout << "Longest improving motor-score streak: " << tails.size() << " weeks\n";
    return 0;
}
