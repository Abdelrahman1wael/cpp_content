// G1. Left Shift << - Define Accessibility Flags
// CerebraCare Context: Define bitmask constants for CerebraCare accessibility preferences.
// Concepts: 1 << k bit flags
// Target Complexity: O(1)

#include <iostream>
#include <cstdint>

constexpr uint8_t LARGE_BUTTONS   = 1 << 0;
constexpr uint8_t AUDIO_GUIDE     = 1 << 1;
constexpr uint8_t REDUCED_ANIM    = 1 << 2;
constexpr uint8_t ALT_INPUT       = 1 << 3;
constexpr uint8_t AUTO_DIFFICULTY = 1 << 4;

int main() {
    std::cout << "Flags: " << int(LARGE_BUTTONS) << ", " << int(AUDIO_GUIDE)
              << ", " << int(REDUCED_ANIM) << ", " << int(ALT_INPUT)
              << ", " << int(AUTO_DIFFICULTY) << "\n";
    return 0;
}
