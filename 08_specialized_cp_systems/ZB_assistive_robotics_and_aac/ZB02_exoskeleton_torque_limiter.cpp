// ZB02. Pediatric Exoskeleton Torque Limiter (Simple -> Medium -> Hard)
// CerebraCare Context: Enforce safe motor-torque limits on a pediatric gait
//   exoskeleton, smooth sudden torque jumps, and cut power on spastic resistance.
// Concepts: Safety clamping, slew-rate limiting, spasticity-triggered cutoff
// Complexity: O(N) over control loop frames

#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

// [SIMPLE] Hard-clamp motor torque to safe pediatric limit [0, maxNm]
double clampTorqueNm(double requestedNm, double maxNm) {
    return std::clamp(requestedNm, 0.0, maxNm);
}

// [MEDIUM] Slew-rate limiter: restrict torque change per control tick to maxDeltaNm
double slewLimitTorque(double prevNm, double targetNm, double maxDeltaNm) {
    double diff = targetNm - prevNm;
    if (std::abs(diff) <= maxDeltaNm) return targetNm;
    return prevNm + (diff > 0 ? maxDeltaNm : -maxDeltaNm);
}

// [HARD] Run safety control loop: cut torque to 0 if spastic EMG spike is detected
std::vector<double> runSafeTorqueLoop(const std::vector<double>& requestedNm,
                                      const std::vector<int>& emgUv,
                                      double maxNm, double maxDeltaNm, int spasticCutoffUv) {
    std::vector<double> applied;
    double prev = 0.0;
    for (size_t i = 0; i < requestedNm.size() && i < emgUv.size(); ++i) {
        if (emgUv[i] >= spasticCutoffUv) {
            prev = 0.0; // Immediate safety release on spastic resistance
        } else {
            double clamped = clampTorqueNm(requestedNm[i], maxNm);
            prev = slewLimitTorque(prev, clamped, maxDeltaNm);
        }
        applied.push_back(prev);
    }
    return applied;
}

int main() {
    auto out = runSafeTorqueLoop({8.0, 14.0, 16.0, 12.0}, {100, 115, 210, 105}, 15.0, 4.0, 180);
    std::cout << "Applied safe exoskeleton torque (Nm): ";
    for (double t : out) std::cout << t << " ";
    std::cout << "\n";
    return 0;
}
