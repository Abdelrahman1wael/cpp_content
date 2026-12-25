// G7. Bit Counting - Active Settings Count
// CerebraCare Context: Count enabled bits using Brian Kernighan's n &= (n - 1) loop.
// Concepts: Set bit counting
// Target Complexity: O(number of set bits)

#include <iostream>
#include <cstdint>

int countBits(uint8_t n) {
    int c = 0;
    while (n) {
        n &= (n - 1);
        ++c;
    }
    return c;
}

int main() {
    uint8_t mask = 0b10110;
    std::cout << "Enabled settings: " << countBits(mask) << "\n";
    return 0;
}
