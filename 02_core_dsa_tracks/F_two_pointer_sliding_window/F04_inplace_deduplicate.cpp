// F4. Two-Pointer - In-Place Deduplication
// CerebraCare Context: Remove consecutive duplicate activity IDs in a sorted log in-place.
// Concepts: Slow/fast pointers
// Target Complexity: O(N) time, O(1) space

#include <iostream>
#include <vector>

int main() {
    std::vector<int> log = {1, 1, 2, 3, 3, 3, 5};
    size_t write = 1;
    for (size_t read = 1; read < log.size(); ++read) {
        if (log[read] != log[write - 1]) log[write++] = log[read];
    }
    for (size_t i = 0; i < write; ++i) std::cout << log[i] << " ";
    std::cout << "\n";
    return 0;
}
