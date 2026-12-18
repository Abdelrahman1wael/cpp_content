// E1. Recursion - Base Case and Stack Safety
// CerebraCare Context: Recursively sum session scores with a proper base case to avoid stack overflow.
// Concepts: Base case vs recursive case
// Target Complexity: O(N) time, O(N) stack

#include <iostream>
#include <vector>

int sumScores(const std::vector<int>& scores, size_t idx) {
    if (idx == scores.size()) return 0; // base case prevents stack overflow
    return scores[idx] + sumScores(scores, idx + 1);
}

int main() {
    std::vector<int> scores = {5, 8, 6, 9};
    std::cout << "Recursive sum: " << sumScores(scores, 0) << "\n";
    return 0;
}
