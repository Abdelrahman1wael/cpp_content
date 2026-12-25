// B6. Unordered Set - O(1) Duplicate Check-In
// CerebraCare Context: Detect duplicate patient check-ins in O(1) average time using std::unordered_set.
// Concepts: std::unordered_set, insert().second
// Target Complexity: O(1) average

#include <iostream>
#include <unordered_set>

int main() {
    std::unordered_set<int> checkedIn;
    for (int id : {201, 202, 201, 203}) {
        if (!checkedIn.insert(id).second) {
            std::cout << "Duplicate check-in: " << id << "\n";
        }
    }
    return 0;
}
