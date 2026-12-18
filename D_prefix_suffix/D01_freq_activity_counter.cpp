// D1. Frequency Array - Activity Type Counter
// CerebraCare Context: Count completed exercises for activity IDs in [0..10] and find the most practiced.
// Concepts: Frequency array, direct indexing
// Target Complexity: O(N + K) time

#include <iostream>
#include <vector>

int main() {
    std::vector<int> completed = {1, 3, 1, 5, 3, 1, 2};
    int freq[11] = {0};
    for (int id : completed) freq[id]++;
    int bestId = 0;
    for (int i = 1; i <= 10; ++i) {
        if (freq[i] > freq[bestId]) bestId = i;
    }
    std::cout << "Most practiced activity ID: " << bestId << " (" << freq[bestId] << "x)\n";
    return 0;
}
