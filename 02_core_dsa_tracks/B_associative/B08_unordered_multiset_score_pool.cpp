// B8. Unordered Multiset - Score Frequency Pool
// CerebraCare Context: Store repeated performance scores in std::unordered_multiset and query frequencies.
// Concepts: std::unordered_multiset, count, size, clear
// Target Complexity: O(1) average

#include <iostream>
#include <unordered_set>

int main() {
    std::unordered_multiset<int> pool = {10, 8, 10, 9, 10, 7};
    std::cout << "Total scores: " << pool.size() << "\n";
    std::cout << "Score 10 count: " << pool.count(10) << "\n";
    pool.clear();
    std::cout << "Empty after clear: " << pool.empty() << "\n";
    return 0;
}
