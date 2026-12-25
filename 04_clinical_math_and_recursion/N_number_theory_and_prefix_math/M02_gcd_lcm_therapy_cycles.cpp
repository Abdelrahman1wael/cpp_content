// J06. GCD & LCM of N Numbers - Synchronizing Therapy Cycles
// CerebraCare Context: Find when multiple recurring therapy schedules (e.g.,
//   PT every 4 days, OT every 6 days, Speech every 8 days) align on the same day.
// Concepts: Euclidean GCD, overflow-safe LCM `(a / gcd(a, b)) * b`, std::gcd
// Target Complexity: O(N log(maxValue))

#include <iostream>
#include <numeric>
#include <vector>

long long lcmSafe(long long a, long long b) {
    if (a == 0 || b == 0) return 0;
    return (a / std::gcd(a, b)) * b;
}

int main() {
    std::vector<long long> therapyIntervalsDays = {4, 6, 8};

    long long overallGcd = therapyIntervalsDays[0];
    long long overallLcm = therapyIntervalsDays[0];
    for (size_t i = 1; i < therapyIntervalsDays.size(); ++i) {
        overallGcd = std::gcd(overallGcd, therapyIntervalsDays[i]);
        overallLcm = lcmSafe(overallLcm, therapyIntervalsDays[i]);
    }

    std::cout << "=== CerebraCare Schedule Synchronization ===\n";
    std::cout << "Common check-in cadence (GCD): every " << overallGcd << " days\n";
    std::cout << "All therapies align on (LCM) : day " << overallLcm << "\n";
    return 0;
}
