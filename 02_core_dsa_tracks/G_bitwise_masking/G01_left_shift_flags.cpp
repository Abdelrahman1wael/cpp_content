// G1. Bitwise Flags - Accessibility & Assistive Profile Manager (Simple -> Medium -> Hard)
// CerebraCare Context: Represent Cerebral Palsy accessibility & device flags
//   in a compact 8-bit mask with enable, check, toggle, and compatibility scoring.
// Concepts: Bit flags (1 << k), |, &, ^, ~, __builtin_popcount / Kernighan
// Target Complexity: O(1) per flag operation

#include <cstdint>
#include <iostream>
#include <string>

constexpr uint8_t LARGE_BUTTONS   = 1 << 0;
constexpr uint8_t AUDIO_GUIDE     = 1 << 1;
constexpr uint8_t REDUCED_ANIM    = 1 << 2;
constexpr uint8_t ALT_INPUT       = 1 << 3;
constexpr uint8_t AUTO_DIFFICULTY = 1 << 4;

// [SIMPLE] Enable or check a preference flag
uint8_t enableFlag(uint8_t mask, uint8_t flag) { return mask | flag; }
bool hasFlag(uint8_t mask, uint8_t flag) { return (mask & flag) != 0; }

// [MEDIUM] Toggle or clear a flag safely
uint8_t toggleFlag(uint8_t mask, uint8_t flag) { return mask ^ flag; }
uint8_t clearFlag(uint8_t mask, uint8_t flag) { return mask & static_cast<uint8_t>(~flag); }

// [HARD] Compute shared accessibility overlap count between patient & clinic tablet
int sharedAccessibilityCount(uint8_t patientPrefs, uint8_t deviceCaps) {
    uint8_t overlap = patientPrefs & deviceCaps;
    int count = 0;
    while (overlap) {
        overlap &= static_cast<uint8_t>(overlap - 1);
        ++count;
    }
    return count;
}

int main() {
    uint8_t mayaPrefs = 0;
    mayaPrefs = enableFlag(mayaPrefs, LARGE_BUTTONS | AUDIO_GUIDE | ALT_INPUT);
    mayaPrefs = toggleFlag(mayaPrefs, REDUCED_ANIM);

    uint8_t tabletCaps = LARGE_BUTTONS | AUDIO_GUIDE | REDUCED_ANIM | AUTO_DIFFICULTY;
    std::cout << "Maya has AUDIO_GUIDE? " << (hasFlag(mayaPrefs, AUDIO_GUIDE) ? "Yes" : "No") << "\n";
    std::cout << "Shared accessibility features: " << sharedAccessibilityCount(mayaPrefs, tabletCaps) << "\n";
    return 0;
}
