// ZA02. Stride Cycle Segmentation & Gait Symmetry (Simple -> Medium -> Hard)
// CerebraCare Context: Segment IMU vertical-acceleration peaks into individual
//   steps, compute cadence (steps/min), and evaluate hemiplegic gait symmetry.
// Concepts: Threshold peak crossing, cadence rate, bilateral stance-time symmetry
// Complexity: O(N) time, O(1) extra space

#include <cmath>
#include <iostream>
#include <vector>

// [SIMPLE] Count rising-edge heel-strike crossings above acceleration threshold
int countStepCrossings(const std::vector<double>& accelZ, double threshold) {
    int steps = 0;
    for (size_t i = 1; i < accelZ.size(); ++i) {
        if (accelZ[i - 1] < threshold && accelZ[i] >= threshold) ++steps;
    }
    return steps;
}

// [MEDIUM] Compute gait cadence in steps per minute given duration in seconds
double computeCadenceSpm(int steps, double durationSeconds) {
    return (durationSeconds > 0.0) ? (static_cast<double>(steps) / durationSeconds) * 60.0 : 0.0;
}

// [HARD] Evaluate bilateral stance-time symmetry ratio (1.0 = ideal symmetry)
double stanceSymmetryRatio(const std::vector<double>& leftStanceMs,
                           const std::vector<double>& rightStanceMs) {
    if (leftStanceMs.empty() || leftStanceMs.size() != rightStanceMs.size()) return 0.0;
    double sumRatio = 0.0;
    for (size_t i = 0; i < leftStanceMs.size(); ++i) {
        double lo = std::min(leftStanceMs[i], rightStanceMs[i]);
        double hi = std::max(leftStanceMs[i], rightStanceMs[i]);
        sumRatio += (hi > 0.0) ? (lo / hi) : 0.0;
    }
    return sumRatio / static_cast<double>(leftStanceMs.size());
}

int main() {
    std::vector<double> imuZ = {0.8, 1.4, 0.9, 1.5, 0.7, 1.6, 0.9};
    int steps = countStepCrossings(imuZ, 1.2);
    std::cout << "Detected steps: " << steps
              << " | Cadence (over 3s): " << computeCadenceSpm(steps, 3.0) << " spm\n";
    std::cout << "Stance Symmetry Ratio: "
              << stanceSymmetryRatio({580, 600, 590}, {620, 630, 610}) << "\n";
    return 0;
}
