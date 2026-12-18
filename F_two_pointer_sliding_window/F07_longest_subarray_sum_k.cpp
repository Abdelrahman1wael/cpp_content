// F7. Sliding Window (Variable) - Longest Subarray Sum K
// CerebraCare Context: Find the longest contiguous sequence of non-negative scores summing to K.
// Concepts: Variable window expand/shrink
// Target Complexity: O(N) time, O(1) space

#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::vector<int> scores = {2, 3, 1, 2, 4, 3};
    int K = 7, l = 0, sum = 0, bestLen = 0;
    for (int r = 0; r < static_cast<int>(scores.size()); ++r) {
        sum += scores[r];
        while (sum > K) sum -= scores[l++];
        if (sum == K) bestLen = std::max(bestLen, r - l + 1);
    }
    std::cout << "Longest subarray with sum 7: " << bestLen << "\n";
    return 0;
}
