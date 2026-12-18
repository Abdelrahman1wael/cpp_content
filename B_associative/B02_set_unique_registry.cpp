// B2. Set - Unique Patient Registry
// CerebraCare Context: Register, find, erase, and display sorted unique patient IDs using std::set.
// Concepts: std::set, insert, find, erase
// Target Complexity: O(log N) per operation

#include <iostream>
#include <set>

int main() {
    std::set<int> ids;
    ids.insert(105);
    ids.insert(101);
    ids.insert(105); // ignored duplicate
    ids.insert(103);

    std::cout << "Has 101? " << (ids.find(101) != ids.end()) << "\n";
    ids.erase(103);
    for (int id : ids) std::cout << id << " ";
    std::cout << "\n";
    return 0;
}
