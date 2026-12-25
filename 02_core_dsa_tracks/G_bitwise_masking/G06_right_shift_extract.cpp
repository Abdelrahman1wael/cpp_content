// G6. Right Shift >> - Extract Day Completion
// CerebraCare Context: Extract whether day k (0..6) in a 7-day therapy mask is completed.
// Concepts: (mask >> k) & 1
// Target Complexity: O(1)

#include <iostream>
#include <cstdint>

int main() {
    uint8_t weekMask = 0b0101011; // Days 0,1,3,5 completed
    for (int d = 0; d < 7; ++d) {
        std::cout << "Day " << d << ": " << ((weekMask >> d) & 1) << "\n";
    }
    return 0;
}
