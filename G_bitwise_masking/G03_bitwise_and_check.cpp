// G3. Bitwise AND & - Check Preference Status
// CerebraCare Context: Check whether a specific accessibility option is enabled.
// Concepts: (mask & flag) != 0
// Target Complexity: O(1)

#include <iostream>
#include <cstdint>

bool isEnabled(uint8_t mask, uint8_t flag) { return (mask & flag) != 0; }

int main() {
    uint8_t mask = (1 << 0) | (1 << 1);
    std::cout << "Audio enabled? " << isEnabled(mask, 1 << 1) << "\n";
    std::cout << "Alt input? " << isEnabled(mask, 1 << 3) << "\n";
    return 0;
}
