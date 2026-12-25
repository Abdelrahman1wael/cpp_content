// H4. Insertion Sort - Nearly-Sorted Advantage
// CerebraCare Context: Compare comparison counts of Insertion Sort vs Bubble Sort on nearly-sorted scores.
// Concepts: Adaptive sorting comparison
// Target Complexity: O(N) on nearly sorted

#include <iostream>
#include <vector>
#include <utility>

int insertionComps(std::vector<int> a) {
    int comps = 0;
    for (size_t i = 1; i < a.size(); ++i) {
        int key = a[i], j = static_cast<int>(i) - 1;
        while (j >= 0 && (++comps, a[j] > key)) { a[j + 1] = a[j]; --j; }
        a[j + 1] = key;
    }
    return comps;
}

int main() {
    std::vector<int> nearly = {1, 2, 4, 3, 5, 6, 7, 9, 8, 10};
    std::cout << "Insertion comparisons: " << insertionComps(nearly) << "\n";
    return 0;
}
