// E6. Backtracking - Subset Sum for Target Score
// CerebraCare Context: Determine if a subset of exercises sums to target score T.
// Concepts: Include/exclude backtracking
// Target Complexity: O(2^N) worst case

#include <iostream>
#include <vector>

bool hasSubsetSum(const std::vector<int>& pts, size_t idx, int target) {
    if (target == 0) return true;
    if (idx == pts.size() || target < 0) return false;
    return hasSubsetSum(pts, idx + 1, target - pts[idx]) ||
           hasSubsetSum(pts, idx + 1, target);
}

int main() {
    std::vector<int> pts = {3, 5, 8, 12};
    std::cout << "Can reach 13? " << hasSubsetSum(pts, 0, 13) << "\n";
    return 0;
}
