// PATTERN PB03: DFS & Choose-Explore-Unchoose Backtracking
// When to Use:
//   - DFS: Connected components, reachability, tree depth/aggregation.
//   - Backtracking: Generating valid exercise subsets, permutations, or schedules.
// Complexity: DFS O(V + E), Backtracking O(branching^depth).

#include <iostream>
#include <vector>

// Pattern A: Choose-Explore-Unchoose Backtracking Skeleton
void generateSubsets(const std::vector<int>& items, size_t idx,
                     std::vector<int>& current,
                     std::vector<std::vector<int>>& allSubsets) {
    if (idx == items.size()) {
        allSubsets.push_back(current);
        return;
    }
    // 1. Choose items[idx]
    current.push_back(items[idx]);
    generateSubsets(items, idx + 1, current, allSubsets);
    // 2. Unchoose
    current.pop_back();
    // 3. Explore without items[idx]
    generateSubsets(items, idx + 1, current, allSubsets);
}

int main() {
    std::vector<int> exercises = {10, 20, 30};
    std::vector<int> cur;
    std::vector<std::vector<int>> subsets;
    generateSubsets(exercises, 0, cur, subsets);
    std::cout << "Generated " << subsets.size() << " exercise subsets.\n";
    return 0;
}
