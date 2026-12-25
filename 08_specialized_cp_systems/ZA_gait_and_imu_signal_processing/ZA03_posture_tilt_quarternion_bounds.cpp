// ZA03. Trunk Posture Tilt Bounds & Alert Hysteresis (Simple -> Medium -> Hard)
// CerebraCare Context: Monitor wheelchair/standing trunk-tilt angles for GMFCS IV-V
//   patients, tracking consecutive lean streaks and preventing noisy alert flicker.
// Concepts: Angle clamping, streak counting, Schmitt-trigger hysteresis state machine
// Complexity: O(N) time, O(1) extra space

#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

// [SIMPLE] Clamp tilt angle within physical sensor bounds [-90, +90] degrees
double clampTiltDeg(double deg) {
    return std::clamp(deg, -90.0, 90.0);
}

// [MEDIUM] Longest consecutive samples exceeding safe lean threshold
int maxUnsafeLeanStreak(const std::vector<double>& tilts, double safeMaxDeg) {
    int cur = 0, best = 0;
    for (double t : tilts) {
        if (std::abs(t) > safeMaxDeg) {
            ++cur;
            best = std::max(best, cur);
        } else {
            cur = 0;
        }
    }
    return best;
}

// [HARD] Count posture-alert triggers using hysteresis (trigger >= highDeg, clear <= lowDeg)
int countHysteresisAlerts(const std::vector<double>& tilts, double highDeg, double lowDeg) {
    bool alertActive = false;
    int triggers = 0;
    for (double t : tilts) {
        double mag = std::abs(clampTiltDeg(t));
        if (!alertActive && mag >= highDeg) {
            alertActive = true;
            ++triggers;
        } else if (alertActive && mag <= lowDeg) {
            alertActive = false;
        }
    }
    return triggers;
}

int main() {
    std::vector<double> trunkTilts = {5.0, 14.0, 18.0, 15.0, 9.0, 19.0, 21.0, 8.0};
    std::cout << "Longest lean >12 deg: " << maxUnsafeLeanStreak(trunkTilts, 12.0) << " frames\n";
    std::cout << "Hysteresis alerts (on>=16, off<=10): "
              << countHysteresisAlerts(trunkTilts, 16.0, 10.0) << "\n";
    return 0;
}
