// G9. Bitmask Iteration - Print Active Settings
// CerebraCare Context: Loop over bits 0..4 and print human-readable names of active settings.
// Concepts: Bitmask decoding loop
// Target Complexity: O(B) where B=5

#include <iostream>
#include <cstdint>

int main() {
    const char* names[5] = {"LargeButtons", "AudioGuide", "ReducedAnim", "AltInput", "AutoDiff"};
    uint8_t mask = (1 << 0) | (1 << 2) | (1 << 4);
    for (int i = 0; i < 5; ++i) {
        if (mask & (1 << i)) std::cout << names[i] << "\n";
    }
    return 0;
}
