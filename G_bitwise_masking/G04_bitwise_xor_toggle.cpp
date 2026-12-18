// G4. Bitwise XOR ^ - Toggle Preference
// CerebraCare Context: Toggle an accessibility option on/off using ^=.
// Concepts: Bitwise XOR toggle
// Target Complexity: O(1)

#include <iostream>
#include <cstdint>

int main() {
    uint8_t mask = 1 << 1;
    mask ^= (1 << 1); // off
    std::cout << "After 1st toggle: " << int(mask) << "\n";
    mask ^= (1 << 1); // on
    std::cout << "After 2nd toggle: " << int(mask) << "\n";
    return 0;
}
