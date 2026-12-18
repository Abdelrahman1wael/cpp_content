// F8. Sliding Window (Variable) - Shortest Streak >= S
// CerebraCare Context: Find the minimum consecutive sessions needed to reach total score >= S.
// Concepts: Shrink while valid
// Target Complexity: O(N) time, O(1) space

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

int main() {
    std::vector<int> scores = {2, 3, 1, 2, 4, 3};
    int S = 7, l = 0, sum = 0, best = INT_MAX;
    for (int r = 0; r < static_cast<int>(scores.size()); ++r) {
        sum += scores[r];
        while (sum >= S) {
            best = std::min(best, r - l + 1);
            sum -= scores[l++];
        }
    }
    std::cout << "Min sessions >= 7: " << (best == INT_MAX ? 0 : best) << "\n";
    return 0;
}
