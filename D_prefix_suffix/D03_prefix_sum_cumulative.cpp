// D3. Prefix Sum - Cumulative Progress
// CerebraCare Context: Compute prefix sums for daily scores [5, 8, 6, 9, 7] -> [5, 13, 19, 28, 35].
// Concepts: Prefix sum array
// Target Complexity: O(N) time, O(N) space

#include <iostream>
#include <vector>

int main() {
    std::vector<int> scores = {5, 8, 6, 9, 7};
    std::vector<int> pref(scores.size());
    pref[0] = scores[0];
    for (size_t i = 1; i < scores.size(); ++i) pref[i] = pref[i - 1] + scores[i];
    for (int x : pref) std::cout << x << " ";
    std::cout << "\n";
    return 0;
}
