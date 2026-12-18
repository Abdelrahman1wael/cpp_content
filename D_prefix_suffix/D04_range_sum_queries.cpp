// D4. Range Sum Queries - Period Evaluation
// CerebraCare Context: Answer range sum queries [L, R] in O(1) using 1-based prefix sums.
// Concepts: 1-based prefix sum, O(1) range query
// Target Complexity: O(N + Q) time

#include <iostream>
#include <vector>

int main() {
    std::vector<int> scores = {5, 8, 6, 9, 7};
    std::vector<int> pref(scores.size() + 1, 0);
    for (size_t i = 0; i < scores.size(); ++i) pref[i + 1] = pref[i] + scores[i];

    int L = 2, R = 4; // 1-based: sessions 2..4 -> 8 + 6 + 9 = 23
    std::cout << "Sum[" << L << ".." << R << "] = " << (pref[R] - pref[L - 1]) << "\n";
    return 0;
}
