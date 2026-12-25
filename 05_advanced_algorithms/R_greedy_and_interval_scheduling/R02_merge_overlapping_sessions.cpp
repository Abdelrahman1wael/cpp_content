// R02. Merge Overlapping Intervals - Wearable Monitoring Windows
// CerebraCare Context: Consolidate overlapping IMU/EMG sensor recording
//   intervals into unified active-therapy time blocks.
// Concepts: Sort by start time, linear interval sweep & merge
// Target Complexity: O(N log N) time, O(N) space

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::vector<std::pair<int, int>> windows = {{10, 30}, {25, 45}, {60, 75}, {70, 90}};
    std::sort(windows.begin(), windows.end());

    std::vector<std::pair<int, int>> merged;
    for (const auto& w : windows) {
        if (merged.empty() || merged.back().second < w.first) {
            merged.push_back(w);
        } else {
            merged.back().second = std::max(merged.back().second, w.second);
        }
    }

    std::cout << "Merged active monitoring blocks (minutes):\n";
    for (const auto& m : merged) {
        std::cout << "  [" << m.first << " .. " << m.second << "]\n";
    }
    return 0;
}
