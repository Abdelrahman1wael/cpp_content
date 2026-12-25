// I10. STL Ordered Set & Multiset - Therapy Registry & Score Pools
// CerebraCare Context: Use std::set for unique sorted patient IDs (with
//   lower_bound/upper_bound range queries) and std::multiset for repeated scores.
// Concepts: std::set, std::multiset, insert, erase, lower_bound, upper_bound, count
// Target Complexity: O(log N) per insert/erase/find/bound query

#include <iostream>
#include <set>

int main() {
    // 1. std::set: Unique sorted active patient IDs
    std::set<int> activeIds = {104, 101, 108, 102, 101}; // duplicate 101 ignored
    activeIds.insert(105);

    std::cout << "Active unique IDs: ";
    for (int id : activeIds) std::cout << id << " ";
    std::cout << "\n";

    auto lb = activeIds.lower_bound(103);
    if (lb != activeIds.end()) {
        std::cout << "First ID >= 103: " << *lb << "\n";
    }

    // 2. std::multiset: Repeated daily motor scores (preserves duplicates)
    std::multiset<int> scores = {75, 80, 75, 85, 90, 75};
    std::cout << "Count of score 75: " << scores.count(75) << "\n";

    // Erase a single occurrence of 75 using iterator, not value!
    auto it = scores.find(75);
    if (it != scores.end()) scores.erase(it);
    std::cout << "Count of score 75 after single erase: " << scores.count(75) << "\n";
    return 0;
}
