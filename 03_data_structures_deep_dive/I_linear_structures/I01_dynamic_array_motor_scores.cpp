// I01. Dynamic Arrays & Vector Operations
// CerebraCare Context: Manipulate daily motor-score arrays (subarray slicing,
//   reversing trend order, element-wise bilateral limb score addition, and swapping).
// Concepts: std::vector, iterators, std::reverse, std::swap, bounds validation
// Target Complexity: O(N) for traversal/addition/reverse, O(1) amortized push_back

#include <algorithm>
#include <iostream>
#include <vector>

template <typename T>
void printSubarray(const std::vector<T>& v, size_t start, size_t end) {
    if (v.empty() || start > end || end >= v.size()) {
        std::cout << "Invalid subarray range.\n";
        return;
    }
    std::cout << "Session Window [" << start << ".." << end << "]: ";
    for (size_t i = start; i <= end; ++i) {
        std::cout << v[i] << (i < end ? " " : "\n");
    }
}

std::vector<int> combineLimbScores(const std::vector<int>& leftSide,
                                   const std::vector<int>& rightSide) {
    if (leftSide.size() != rightSide.size()) return {};
    std::vector<int> total(leftSide.size());
    for (size_t i = 0; i < leftSide.size(); ++i) {
        total[i] = leftSide[i] + rightSide[i];
    }
    return total;
}

int main() {
    std::vector<int> leftArmScores  = {34, 38, 41, 44, 47};
    std::vector<int> rightArmScores = {40, 42, 43, 45, 48};

    printSubarray(leftArmScores, 1, 3);

    auto combined = combineLimbScores(leftArmScores, rightArmScores);
    std::cout << "Combined Bilateral Upper-Limb Scores: ";
    for (int s : combined) std::cout << s << " ";
    std::cout << "\n";

    std::reverse(combined.begin(), combined.end());
    std::cout << "Most-recent-first order: ";
    for (int s : combined) std::cout << s << " ";
    std::cout << "\n";

    std::swap(leftArmScores, rightArmScores);
    std::cout << "Swapped first left/right baseline: "
              << leftArmScores.front() << " / " << rightArmScores.front() << "\n";
    return 0;
}
