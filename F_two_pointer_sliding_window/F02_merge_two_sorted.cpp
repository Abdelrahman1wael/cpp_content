// F2. Two-Pointer - Merge Two Sorted Records
// CerebraCare Context: Merge two sorted weekly score arrays into one sorted vector.
// Concepts: Parallel two-pointer merge
// Target Complexity: O(N + M) time

#include <iostream>
#include <vector>

int main() {
    std::vector<int> a = {2, 5, 8}, b = {3, 6, 9, 10}, merged;
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i] <= b[j]) merged.push_back(a[i++]);
        else merged.push_back(b[j++]);
    }
    while (i < a.size()) merged.push_back(a[i++]);
    while (j < b.size()) merged.push_back(b[j++]);
    for (int x : merged) std::cout << x << " ";
    std::cout << "\n";
    return 0;
}
