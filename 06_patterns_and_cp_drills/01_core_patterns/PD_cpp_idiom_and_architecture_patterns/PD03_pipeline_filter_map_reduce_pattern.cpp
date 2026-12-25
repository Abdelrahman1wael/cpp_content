// PATTERN PD03: Functional Data Pipeline (Filter -> Transform -> Reduce)
// When to Use: Cleanly process clinical telemetry arrays without manual index
//   loops using <algorithm> and <numeric>.
// Complexity: O(N) time, O(N) space for intermediate filtered view.

#include <algorithm>
#include <iostream>
#include <iterator>
#include <numeric>
#include <vector>

int main() {
    std::vector<int> rawScores = {45, 72, 81, 58, 90, 76};

    // 1. Filter: keep scores >= 70
    std::vector<int> passed;
    std::copy_if(rawScores.begin(), rawScores.end(), std::back_inserter(passed),
                 [](int s) { return s >= 70; });

    // 2. Transform: apply +2 calibration bonus (capped at 100)
    std::transform(passed.begin(), passed.end(), passed.begin(),
                   [](int s) { return std::min(100, s + 2); });

    // 3. Reduce: compute total / average
    double avg = passed.empty()
                     ? 0.0
                     : std::accumulate(passed.begin(), passed.end(), 0.0) /
                           static_cast<double>(passed.size());

    std::cout << "Filtered cohort avg (after +2 calibration): " << avg << "\n";
    return 0;
}
