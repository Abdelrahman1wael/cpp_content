// G8. Bitwise Comparison - Compare Two Profiles
// CerebraCare Context: Find shared settings (&) and differing settings (^) between two patients.
// Concepts: Bitmask intersection & symmetric difference
// Target Complexity: O(1)

#include <iostream>
#include <cstdint>

int main() {
    uint8_t a = 0b1011, b = 0b1101;
    std::cout << "Shared mask: " << int(a & b) << ", Differing mask: " << int(a ^ b) << "\n";
    return 0;
}
