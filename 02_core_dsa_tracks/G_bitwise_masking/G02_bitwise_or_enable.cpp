// G2. Bitwise OR | - Enable Preferences
// CerebraCare Context: Enable one or more accessibility flags using |=.
// Concepts: Bitwise OR assignment
// Target Complexity: O(1)

#include <iostream>
#include <cstdint>

int main() {
    uint8_t mask = 0;
    mask |= (1 << 0) | (1 << 2);
    std::cout << "Mask value: " << int(mask) << "\n";
    return 0;
}
