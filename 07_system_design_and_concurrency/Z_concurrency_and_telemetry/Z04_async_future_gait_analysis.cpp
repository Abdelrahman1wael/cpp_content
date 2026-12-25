// Z04. Parallel Gait Analysis (std::async & std::future)
// CerebraCare Context: Compute left-limb and right-limb gait metrics in parallel
//   and combine their results using std::async and std::future.
// Concepts: <future>, std::async(std::launch::async), future::get()
// Complexity: O(N) work split across 2 concurrent tasks.

#include <future>
#include <iostream>
#include <numeric>
#include <vector>

double computeAverage(const std::vector<int>& v) {
    if (v.empty()) return 0.0;
    return std::accumulate(v.begin(), v.end(), 0.0) / static_cast<double>(v.size());
}

int main() {
    std::vector<int> leftCadence  = {76, 78, 80, 82};
    std::vector<int> rightCadence = {80, 82, 84, 86};

    auto futLeft  = std::async(std::launch::async, computeAverage, std::cref(leftCadence));
    auto futRight = std::async(std::launch::async, computeAverage, std::cref(rightCadence));

    std::cout << "Left Avg Cadence : " << futLeft.get() << " spm\n";
    std::cout << "Right Avg Cadence: " << futRight.get() << " spm\n";
    return 0;
}
