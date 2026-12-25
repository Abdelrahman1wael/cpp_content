// B9. Unordered Multimap - Activity History Grouping
// CerebraCare Context: Group completed activity logs by patientID in std::unordered_multimap.
// Concepts: std::unordered_multimap, count, equal_range
// Target Complexity: O(1) avg + O(K)

#include <iostream>
#include <unordered_map>
#include <string>

int main() {
    std::unordered_multimap<int, std::string> logs;
    logs.emplace(101, "TicTacToe");
    logs.emplace(101, "Maze");
    logs.emplace(102, "PatternMatch");
    std::cout << "Patient 101 completed: " << logs.count(101) << " activities\n";
    return 0;
}
