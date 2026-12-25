// ZA01. EMG Signal Filtering & Spasticity Spike Detection (Simple -> Medium -> Hard)
// CerebraCare Context: Process wearable surface-EMG microvolt streams for
//   spastic Cerebral Palsy: smooth noise and detect abnormal muscle-tone bursts.
// Concepts: Moving average, Exponential Moving Average (EMA), Z-score spike detection
// Complexity: O(N) time, O(N) space

#include <cmath>
#include <iostream>
#include <numeric>
#include <vector>

// [SIMPLE] Compute fixed-window simple moving average
std::vector<double> simpleMovingAverage(const std::vector<double>& emg, size_t window) {
    std::vector<double> out;
    if (window == 0 || emg.size() < window) return out;
    double sum = 0.0;
    for (size_t i = 0; i < emg.size(); ++i) {
        sum += emg[i];
        if (i >= window) sum -= emg[i - window];
        if (i + 1 >= window) out.push_back(sum / static_cast<double>(window));
    }
    return out;
}

// [MEDIUM] Exponential Moving Average (EMA) for real-time wearable smoothing
std::vector<double> exponentialMovingAverage(const std::vector<double>& emg, double alpha) {
    std::vector<double> out;
    if (emg.empty()) return out;
    out.push_back(emg[0]);
    for (size_t i = 1; i < emg.size(); ++i) {
        out.push_back(alpha * emg[i] + (1.0 - alpha) * out.back());
    }
    return out;
}

// [HARD] Detect spasticity burst indices where sample exceeds mean + k * stdDev
std::vector<size_t> detectSpasticitySpikes(const std::vector<double>& emg, double zThreshold) {
    std::vector<size_t> spikes;
    if (emg.size() < 2) return spikes;
    double mean = std::accumulate(emg.begin(), emg.end(), 0.0) / static_cast<double>(emg.size());
    double var = 0.0;
    for (double x : emg) var += (x - mean) * (x - mean);
    double sd = std::sqrt(var / static_cast<double>(emg.size()));
    if (sd <= 1e-9) return spikes;

    for (size_t i = 0; i < emg.size(); ++i) {
        if ((emg[i] - mean) / sd >= zThreshold) spikes.push_back(i);
    }
    return spikes;
}

int main() {
    std::vector<double> emg = {95, 102, 98, 220, 104, 99, 245, 101};
    auto sma = simpleMovingAverage(emg, 3);
    auto ema = exponentialMovingAverage(emg, 0.3);
    auto spikes = detectSpasticitySpikes(emg, 1.5);

    std::cout << "SMA points: " << sma.size() << ", EMA last: " << ema.back() << "\n";
    std::cout << "Spasticity spike indices (Z >= 1.5): ";
    for (size_t idx : spikes) std::cout << idx << " ";
    std::cout << "\n";
    return 0;
}
