// D9. Difference Array - Bulk Bonus Adjustments
// CerebraCare Context: Apply O(1) range bonus updates [L, R] and reconstruct final scores.
// Concepts: Difference array + prefix sum
// Target Complexity: O(N + Q) time

#include <iostream>
#include <vector>

int main() {
    std::vector<int> base = {10, 10, 10, 10, 10};
    int n = static_cast<int>(base.size());
    std::vector<int> diff(n + 1, 0);

    // Add +5 to sessions [1..3]
    diff[1] += 5;
    diff[4] -= 5;

    int acc = 0;
    for (int i = 0; i < n; ++i) {
        acc += diff[i];
        std::cout << (base[i] + acc) << " ";
    }
    std::cout << "\n";
    return 0;
}
