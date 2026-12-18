// H3. Insertion Sort - Online Score Insertion
// CerebraCare Context: Insert a newly completed score into an already-sorted score vector.
// Concepts: Insertion shift step
// Target Complexity: O(N) per insert

#include <iostream>
#include <vector>

int main() {
    std::vector<int> sorted = {50, 65, 80, 95};
    int newScore = 72;
    sorted.push_back(newScore);
    int i = static_cast<int>(sorted.size()) - 2;
    while (i >= 0 && sorted[i] > newScore) {
        sorted[i + 1] = sorted[i];
        --i;
    }
    sorted[i + 1] = newScore;
    for (int x : sorted) std::cout << x << " ";
    std::cout << "\n";
    return 0;
}
