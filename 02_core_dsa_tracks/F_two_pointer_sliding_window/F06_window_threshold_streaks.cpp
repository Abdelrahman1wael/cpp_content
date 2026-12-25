// F6. Sliding Window (Fixed) - Threshold Streak Count
// CerebraCare Context: Count how many K-session windows have average score >= target.
// Concepts: Integer sum comparison (win >= target * K)
// Target Complexity: O(N) time

#include <iostream>
#include <vector>

int main() {
    std::vector<int> scores = {6, 8, 9, 5, 8, 9};
    int K = 3, targetAvg = 7, win = 0, count = 0;
    for (int i = 0; i < K; ++i) win += scores[i];
    if (win >= targetAvg * K) ++count;
    for (size_t i = K; i < scores.size(); ++i) {
        win += scores[i] - scores[i - K];
        if (win >= targetAvg * K) ++count;
    }
    std::cout << "Qualifying streaks: " << count << "\n";
    return 0;
}
