// K04. STL Algorithms Clinical Pipeline
// CerebraCare Context: Process patient motor-score cohorts declaratively using
//   <algorithm> & <numeric>: copy_if, transform, accumulate, partition, nth_element.
// Concepts: STL algorithm composition, lambda predicates, O(N) selection
// Target Complexity: O(N) for transform/accumulate/partition/nth_element

#include <algorithm>
#include <iostream>
#include <iterator>
#include <numeric>
#include <vector>

int main() {
    std::vector<int> scores = {64, 82, 71, 90, 58, 77, 85};

    // 1. Filter patients meeting the >= 75 functional threshold
    std::vector<int> targetMet;
    std::copy_if(scores.begin(), scores.end(), std::back_inserter(targetMet),
                 [](int s) { return s >= 75; });

    // 2. Apply a +5 post-therapy calibration adjustment
    std::transform(targetMet.begin(), targetMet.end(), targetMet.begin(),
                   [](int s) { return std::min(100, s + 5); });

    int total = std::accumulate(targetMet.begin(), targetMet.end(), 0);
    std::cout << "Qualified cohort size: " << targetMet.size()
              << ", adjusted sum: " << total << "\n";

    // 3. Find median in O(N) average time using std::nth_element
    size_t mid = scores.size() / 2;
    std::nth_element(scores.begin(), scores.begin() + mid, scores.end());
    std::cout << "Cohort median motor score: " << scores[mid] << "\n";
    return 0;
}
