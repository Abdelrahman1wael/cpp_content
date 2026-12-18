// D6. Prefix + Suffix - Balanced Split Day
// CerebraCare Context: Find a session index where total score before i equals total score after i.
// Concepts: Total sum - prefix sum trick
// Target Complexity: O(N) time, O(1) space

#include <iostream>
#include <vector>
#include <numeric>

int main() {
    std::vector<int> scores = {4, 6, 10, 3, 7};
    int total = std::accumulate(scores.begin(), scores.end(), 0);
    int leftSum = 0;
    for (size_t i = 0; i < scores.size(); ++i) {
        int rightSum = total - leftSum - scores[i];
        if (leftSum == rightSum) {
            std::cout << "Balanced split at session index: " << i << "\n";
        }
        leftSum += scores[i];
    }
    return 0;
}
