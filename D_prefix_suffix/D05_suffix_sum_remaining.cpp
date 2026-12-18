// D5. Suffix Sum - Remaining Target Points
// CerebraCare Context: Compute suffix sums to report remaining points from session i to the end.
// Concepts: Right-to-left suffix sum
// Target Complexity: O(N) time

#include <iostream>
#include <vector>

int main() {
    std::vector<int> scores = {5, 8, 6, 9, 7};
    int n = static_cast<int>(scores.size());
    std::vector<int> suf(n);
    suf[n - 1] = scores[n - 1];
    for (int i = n - 2; i >= 0; --i) suf[i] = scores[i] + suf[i + 1];
    for (int x : suf) std::cout << x << " ";
    std::cout << "\n";
    return 0;
}
