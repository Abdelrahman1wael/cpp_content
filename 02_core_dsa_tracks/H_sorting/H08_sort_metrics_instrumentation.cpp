// H8. Instrumentation - Comparison & Swap Counter
// CerebraCare Context: Track exact comparison and swap counts for Bubble Sort.
// Concepts: Metrics struct instrumentation
// Target Complexity: O(N^2)

#include <iostream>
#include <vector>
#include <utility>

struct Metrics { long long comps = 0, swaps = 0; };

Metrics bubbleSortMetrics(std::vector<int> a) {
    Metrics m;
    for (size_t i = 0; i + 1 < a.size(); ++i) {
        for (size_t j = 0; j + 1 < a.size() - i; ++j) {
            ++m.comps;
            if (a[j] > a[j + 1]) { std::swap(a[j], a[j + 1]); ++m.swaps; }
        }
    }
    return m;
}

int main() {
    Metrics m = bubbleSortMetrics({5, 4, 3, 2, 1});
    std::cout << "Comparisons: " << m.comps << ", Swaps: " << m.swaps << "\n";
    return 0;
}
