// ZB01. AAC Eye-Gaze Dwell Selector (Simple -> Medium -> Hard)
// CerebraCare Context: Support Augmentative & Alternative Communication (AAC)
//   for non-verbal Cerebral Palsy users: detect eye-gaze dwell selections, rank
//   predictive phrases, and adapt dwell time for involuntary head/eye tremors.
// Concepts: Dwell threshold, frequency ranking, adaptive tremor-aware dwell tuning
// Complexity: O(N log N) phrase ranking, O(1) dwell adaptation

#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

// [SIMPLE] Check if gaze remained on target tile long enough to trigger click
bool isDwellTriggered(int gazeDurationMs, int requiredDwellMs) {
    return gazeDurationMs >= requiredDwellMs;
}

// [MEDIUM] Return top-K predicted AAC phrases sorted by usage frequency
std::vector<std::string> topPredictedPhrases(std::vector<std::pair<std::string, int>> dict, size_t k) {
    std::sort(dict.begin(), dict.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });
    std::vector<std::string> top;
    for (size_t i = 0; i < dict.size() && i < k; ++i) top.push_back(dict[i].first);
    return top;
}

// [HARD] Adapt dwell time (ms) based on recent false-activation rate (tremor compensation)
int adaptDwellTimeMs(int currentDwellMs, int falseActivationsLastMin) {
    int adjusted = currentDwellMs;
    if (falseActivationsLastMin >= 3) adjusted += 150;
    else if (falseActivationsLastMin == 0) adjusted -= 50;
    return std::clamp(adjusted, 300, 1500);
}

int main() {
    std::cout << "Dwell 650ms >= 600ms? " << (isDwellTriggered(650, 600) ? "Selected" : "Hold") << "\n";
    auto top2 = topPredictedPhrases({{"Water", 18}, {"Break", 25}, {"Pain", 12}}, 2);
    std::cout << "Top AAC predictions: " << top2[0] << ", " << top2[1] << "\n";
    std::cout << "Adapted dwell (4 false clicks): " << adaptDwellTimeMs(600, 4) << " ms\n";
    return 0;
}
