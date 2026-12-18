// G10. Bitmask Subset Enumeration - Exercise Combos
// CerebraCare Context: Enumerate all subsets of N exercises fitting within a session duration limit.
// Concepts: Bitmask power-set iteration
// Target Complexity: O(N * 2^N)

#include <iostream>
#include <vector>

int main() {
    std::vector<int> dur = {5, 10, 15};
    int limit = 15, n = static_cast<int>(dur.size()), valid = 0;
    for (int mask = 1; mask < (1 << n); ++mask) {
        int sum = 0;
        for (int i = 0; i < n; ++i) if (mask & (1 << i)) sum += dur[i];
        if (sum <= limit) ++valid;
    }
    std::cout << "Valid non-empty exercise subsets <= 15m: " << valid << "\n";
    return 0;
}
