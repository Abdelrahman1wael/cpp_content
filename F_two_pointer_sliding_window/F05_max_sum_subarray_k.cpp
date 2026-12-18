// F5. Sliding Window (Fixed) - Max Sum of Size K
// CerebraCare Context: Find the K consecutive sessions with the highest total score.
// Concepts: Fixed-size sliding window
// Target Complexity: O(N) time, O(1) space

#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::vector<int> scores = {5, 8, 6, 9, 7, 4};
    int K = 3, win = 0;
    for (int i = 0; i < K; ++i) win += scores[i];
    int best = win;
    for (size_t i = K; i < scores.size(); ++i) {
        win += scores[i] - scores[i - K];
        best = std::max(best, win);
    }
    std::cout << "Best 3-session sum: " << best << "\n";
    return 0;
}
