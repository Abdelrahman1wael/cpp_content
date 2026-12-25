// D7. Prefix Minimum - Lowest Score Up to Day i
// CerebraCare Context: Track the lowest score recorded up to each session index i.
// Concepts: Prefix minimum array
// Target Complexity: O(N) time

#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::vector<int> scores = {8, 6, 9, 4, 7};
    std::vector<int> prefMin(scores.size());
    prefMin[0] = scores[0];
    for (size_t i = 1; i < scores.size(); ++i) {
        prefMin[i] = std::min(prefMin[i - 1], scores[i]);
    }
    for (int x : prefMin) std::cout << x << " ";
    std::cout << "\n";
    return 0;
}
