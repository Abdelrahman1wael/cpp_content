// S04. [CF ~1100] EMG Spasticity Spike Peaks & Valleys
// CerebraCare Problem: Given an EMG microvolt time series, count strict local
//   spasticity peaks (e[i] > e[i-1] && e[i] > e[i+1]) and relaxation valleys.
// Approach: Linear scan over interior indices [1 .. N-2].
// Complexity: O(N) time, O(1) extra space.

#include <iostream>
#include <vector>

int main() {
    std::vector<int> emg = {100, 145, 120, 180, 130, 110, 160, 140};
    int peaks = 0, valleys = 0;
    for (size_t i = 1; i + 1 < emg.size(); ++i) {
        if (emg[i] > emg[i - 1] && emg[i] > emg[i + 1]) ++peaks;
        if (emg[i] < emg[i - 1] && emg[i] < emg[i + 1]) ++valleys;
    }
    std::cout << "Spasticity Peaks: " << peaks << ", Relaxation Valleys: " << valleys << "\n";
    return 0;
}
