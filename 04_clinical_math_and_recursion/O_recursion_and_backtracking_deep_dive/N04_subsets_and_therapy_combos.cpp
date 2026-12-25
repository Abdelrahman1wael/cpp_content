// N04. Recursive Subsets - Therapy Exercise Combinations
// CerebraCare Context: Enumerate all subsets of Cerebral Palsy exercises whose
//   durations sum to an exact target session length (e.g., 45 minutes).
// Concepts: Include/exclude backtracking, pruning when sum exceeds target
// Target Complexity: O(2^N) worst case, improved by pruning

#include <iostream>
#include <string>
#include <vector>

struct Exercise {
    std::string name;
    int minutes;
};

void findCombos(const std::vector<Exercise>& pool, size_t idx, int remaining,
                std::vector<std::string>& current) {
    if (remaining == 0) {
        std::cout << "  Plan: ";
        for (const auto& s : current) std::cout << "[" << s << "] ";
        std::cout << "\n";
        return;
    }
    if (idx == pool.size() || remaining < 0) return;

    // Include pool[idx]
    current.push_back(pool[idx].name);
    findCombos(pool, idx + 1, remaining - pool[idx].minutes, current);
    current.pop_back();

    // Exclude pool[idx]
    findCombos(pool, idx + 1, remaining, current);
}

int main() {
    std::vector<Exercise> pool = {
        {"Warmup", 10}, {"GaitWalk", 20}, {"BalanceBoard", 15}, {"FineMotorOT", 25}
    };
    std::vector<std::string> current;
    std::cout << "=== 45-Minute Therapy Combinations ===\n";
    findCombos(pool, 0, 45, current);
    return 0;
}
