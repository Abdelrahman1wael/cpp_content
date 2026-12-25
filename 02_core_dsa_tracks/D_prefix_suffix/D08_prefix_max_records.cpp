// D8. Prefix Maximum - Personal Best Counter
// CerebraCare Context: Count how many times a patient broke their personal-best score.
// Concepts: Running prefix max
// Target Complexity: O(N) time, O(1) space

#include <iostream>
#include <vector>

int main() {
    std::vector<int> scores = {5, 8, 6, 9, 9, 10};
    int best = scores[0], breaks = 0;
    for (size_t i = 1; i < scores.size(); ++i) {
        if (scores[i] > best) {
            best = scores[i];
            ++breaks;
        }
    }
    std::cout << "Personal bests broken: " << breaks << "\n";
    return 0;
}
