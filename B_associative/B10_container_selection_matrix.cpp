// B10. Associative Container Selection Matrix
// CerebraCare Context: Demonstrate size(), empty(), clear(), count(), find(), erase() across STL containers.
// Concepts: Ordered vs Unordered STL methods
// Target Complexity: Mixed O(log N) / O(1)

#include <iostream>
#include <set>
#include <map>

int main() {
    std::set<int> activeIDs = {1, 2, 3};
    std::map<int, int> latestScore = {{1, 88}, {2, 95}, {3, 76}};
    if (!activeIDs.empty() && activeIDs.count(2)) {
        std::cout << "ID 2 score: " << latestScore.find(2)->second << "\n";
        activeIDs.erase(2);
    }
    std::cout << "Remaining active: " << activeIDs.size() << "\n";
    activeIDs.clear();
    return 0;
}
