// F1. Two-Pointer - Two-Sum on Sorted Scores
// CerebraCare Context: Find two exercise scores in a sorted array that sum to target T.
// Concepts: Converging left/right pointers
// Target Complexity: O(N) time, O(1) space

#include <iostream>
#include <vector>

int main() {
    std::vector<int> scores = {3, 5, 6, 8, 11};
    int target = 14, l = 0, r = static_cast<int>(scores.size()) - 1;
    while (l < r) {
        int s = scores[l] + scores[r];
        if (s == target) {
            std::cout << "Pair: " << scores[l] << " + " << scores[r] << "\n";
            break;
        }
        if (s < target) ++l;
        else --r;
    }
    return 0;
}
