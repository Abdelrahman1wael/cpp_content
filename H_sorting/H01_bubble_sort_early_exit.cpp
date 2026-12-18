// H1. Bubble Sort - Early Exit Optimization
// CerebraCare Context: Sort daily scores using Bubble Sort with a swapped flag for O(N) best case.
// Concepts: Bubble sort, early termination
// Target Complexity: O(N^2) worst, O(N) best

#include <iostream>
#include <vector>
#include <utility>

int main() {
    std::vector<int> a = {7, 5, 9, 6, 8};
    for (size_t i = 0; i + 1 < a.size(); ++i) {
        bool swapped = false;
        for (size_t j = 0; j + 1 < a.size() - i; ++j) {
            if (a[j] > a[j + 1]) { std::swap(a[j], a[j + 1]); swapped = true; }
        }
        if (!swapped) break;
    }
    for (int x : a) std::cout << x << " ";
    std::cout << "\n";
    return 0;
}
