// B1. Pair - Patient ID and Score Binding
// CerebraCare Context: Store (patientID, score) pairs and sort descending by score, tie-breaking by ID.
// Concepts: std::pair, std::sort with custom lambda
// Target Complexity: O(N log N) time

#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>

int main() {
    std::vector<std::pair<int, int>> records = {{103, 85}, {101, 92}, {102, 85}};
    std::sort(records.begin(), records.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });
    for (const auto& [id, score] : records) {
        std::cout << "ID " << id << ": " << score << "\n";
    }
    return 0;
}
