// J05. Prefix & Suffix Sums - Cumulative & Remaining Therapy Effort
// CerebraCare Context: Compute cumulative therapy minutes completed up to day i
//   (prefix sum) and remaining minutes from day i onward (suffix sum).
// Concepts: Prefix sum, suffix sum, O(N) precomputation
// Target Complexity: O(N) build, O(1) per day lookup

#include <iostream>
#include <vector>

int main() {
    std::vector<int> dailyMinutes = {30, 45, 40, 50, 35};
    int n = static_cast<int>(dailyMinutes.size());

    std::vector<int> prefix(n), suffix(n);
    prefix[0] = dailyMinutes[0];
    for (int i = 1; i < n; ++i) prefix[i] = prefix[i - 1] + dailyMinutes[i];

    suffix[n - 1] = dailyMinutes[n - 1];
    for (int i = n - 2; i >= 0; --i) suffix[i] = suffix[i + 1] + dailyMinutes[i];

    std::cout << "Cumulative minutes by day: ";
    for (int x : prefix) std::cout << x << " ";
    std::cout << "\nRemaining minutes from day: ";
    for (int x : suffix) std::cout << x << " ";
    std::cout << "\n";
    return 0;
}
