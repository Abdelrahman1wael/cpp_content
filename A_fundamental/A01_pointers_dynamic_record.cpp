// A1. Pointers - Dynamic Record Allocation
// CerebraCare Context: Dynamically allocate a Patient record on the heap, update motorScore via ->, and free memory.
// Concepts: Pointers, heap allocation, -> operator, delete
// Target Complexity: O(1) time, O(1) space

#include <iostream>
#include <string>

struct Patient {
    int id;
    std::string name;
    int motorScore;
};

int main() {
    Patient* p = new Patient{101, "Maya", 78};
    p->motorScore += 5;
    std::cout << "Patient " << p->id << " (" << p->name
              << ") updated motorScore: " << p->motorScore << "\n";
    delete p;
    p = nullptr;
    return 0;
}
