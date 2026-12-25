// S03. [CF ~1000] Greedy AFO Brace Size Matching
// CerebraCare Problem: N Cerebral Palsy patients need Ankle-Foot Orthoses (AFOs)
//   of desired size a[i], and M braces of sizes b[j] are in stock. A brace fits
//   if |a[i] - b[j]| <= K. Maximize the number of matched patients.
// Approach: Sort both arrays and match greedily with two pointers.
// Complexity: O(N log N + M log M) time, O(1) extra space.

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

int matchAfoBraces(std::vector<int> desired, std::vector<int> stock, int tol) {
    std::sort(desired.begin(), desired.end());
    std::sort(stock.begin(), stock.end());
    size_t i = 0, j = 0;
    int matched = 0;
    while (i < desired.size() && j < stock.size()) {
        if (std::abs(desired[i] - stock[j]) <= tol) {
            ++matched;
            ++i;
            ++j;
        } else if (stock[j] < desired[i] - tol) {
            ++j;
        } else {
            ++i;
        }
    }
    return matched;
}

int main() {
    std::vector<int> patients = {24, 28, 30, 35};
    std::vector<int> braces   = {25, 29, 38};
    std::cout << "Matched AFO braces (tol=1): " << matchAfoBraces(patients, braces, 1) << "\n";
    return 0;
}
