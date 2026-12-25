// H9. Benchmarking - Input Size Scaling with Chrono
// CerebraCare Context: Measure runtime of Insertion Sort across N = 100, 1000, 2000 reverse-sorted scores.
// Concepts: std::chrono::high_resolution_clock
// Target Complexity: Empirical O(N^2) scaling

#include <iostream>
#include <vector>
#include <chrono>

void insertionSort(std::vector<int>& a) {
    for (size_t i = 1; i < a.size(); ++i) {
        int key = a[i], j = static_cast<int>(i) - 1;
        while (j >= 0 && a[j] > key) { a[j + 1] = a[j]; --j; }
        a[j + 1] = key;
    }
}

int main() {
    for (int n : {100, 1000, 2000}) {
        std::vector<int> v(n);
        for (int i = 0; i < n; ++i) v[i] = n - i;
        auto t0 = std::chrono::high_resolution_clock::now();
        insertionSort(v);
        auto t1 = std::chrono::high_resolution_clock::now();
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();
        std::cout << "N=" << n << " -> " << us << " us\n";
    }
    return 0;
}
