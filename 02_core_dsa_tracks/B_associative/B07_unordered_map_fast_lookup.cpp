// B7. Unordered Map - Fast Dashboard Lookup
// CerebraCare Context: Retrieve patient names in O(1) average time without accidentally inserting missing keys.
// Concepts: std::unordered_map, find() vs operator[]
// Target Complexity: O(1) average

#include <iostream>
#include <unordered_map>
#include <string>

int main() {
    std::unordered_map<int, std::string> patients = {{101, "Maya"}, {102, "Tariq"}};
    for (int query : {101, 999}) {
        auto it = patients.find(query);
        if (it != patients.end()) std::cout << query << " -> " << it->second << "\n";
        else std::cout << query << " -> Not found\n";
    }
    return 0;
}
