// A5. Vector - Dynamic Patient Roster
// CerebraCare Context: Manage a dynamic std::vector<Patient>, observe capacity(), and search by name.
// Concepts: std::vector, reserve, push_back, linear search
// Target Complexity: Amortized O(1) insert, O(N) search

#include <iostream>
#include <vector>
#include <string>

struct Patient {
    int id;
    std::string name;
};

int findByName(const std::vector<Patient>& roster, const std::string& target) {
    for (size_t i = 0; i < roster.size(); ++i) {
        if (roster[i].name == target) return static_cast<int>(i);
    }
    return -1;
}

int main() {
    std::vector<Patient> roster;
    roster.reserve(4);
    roster.push_back({1, "Ali"});
    roster.push_back({2, "Sara"});
    roster.push_back({3, "Omar"});
    std::cout << "Size: " << roster.size() << ", Capacity: " << roster.capacity() << "\n";
    std::cout << "Index of Sara: " << findByName(roster, "Sara") << "\n";
    return 0;
}
