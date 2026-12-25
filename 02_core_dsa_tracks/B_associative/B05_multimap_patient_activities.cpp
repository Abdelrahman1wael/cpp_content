// B5. Multimap - Patient to Multiple Activities
// CerebraCare Context: Associate one patient ID with multiple rehabilitation activities via std::multimap.
// Concepts: std::multimap, equal_range
// Target Complexity: O(log N + K)

#include <iostream>
#include <map>
#include <string>

int main() {
    std::multimap<int, std::string> plan;
    plan.emplace(101, "Maze Solver");
    plan.emplace(101, "Memory Match");
    plan.emplace(102, "Connect 4");

    auto [beginIt, endIt] = plan.equal_range(101);
    std::cout << "Patient 101 activities:\n";
    for (auto it = beginIt; it != endIt; ++it) {
        std::cout << " - " << it->second << "\n";
    }
    return 0;
}
