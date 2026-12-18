// F3. Two-Pointer - Count Smaller Elements
// CerebraCare Context: For each score in sorted A, count how many scores in sorted B are strictly smaller.
// Concepts: Monotonic pointer sweep
// Target Complexity: O(N + M) time

#include <iostream>
#include <vector>

int main() {
    std::vector<int> A = {4, 7, 10}, B = {2, 4, 6, 8};
    size_t j = 0;
    for (int x : A) {
        while (j < B.size() && B[j] < x) ++j;
        std::cout << "Smaller than " << x << ": " << j << "\n";
    }
    return 0;
}
