// G5. Bitwise NOT ~ - Disable Preference
// CerebraCare Context: Clear a specific accessibility flag using mask &= ~flag.
// Concepts: Bitwise NOT + AND clear
// Target Complexity: O(1)

#include <iostream>
#include <cstdint>

int main() {
    uint8_t mask = (1 << 0) | (1 << 1) | (1 << 2);
    mask &= ~(1 << 1);
    std::cout << "Mask after disabling bit 1: " << int(mask) << "\n";
    return 0;
}
