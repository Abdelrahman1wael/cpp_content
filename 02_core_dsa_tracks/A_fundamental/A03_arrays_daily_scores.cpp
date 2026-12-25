// A3. Arrays - Fixed Daily Score Tracker
// CerebraCare Context: Store 7 daily activity scores in a fixed array and compute average, min, and max.
// Concepts: Fixed C-style array, single-pass aggregation
// Target Complexity: O(N) time, O(1) space

#include <iostream>

int main() {
    int scores[7] = {6, 8, 7, 9, 5, 8, 10};
    int sum = 0, mn = scores[0], mx = scores[0];
    for (int i = 0; i < 7; ++i) {
        sum += scores[i];
        if (scores[i] < mn) mn = scores[i];
        if (scores[i] > mx) mx = scores[i];
    }
    std::cout << "Avg: " << (sum / 7.0) << ", Min: " << mn << ", Max: " << mx << "\n";
    return 0;
}
