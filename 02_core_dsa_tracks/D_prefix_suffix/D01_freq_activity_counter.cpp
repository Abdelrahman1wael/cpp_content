// D1. Frequency Array - Activity Adherence & Deficit Analyzer (Simple -> Medium -> Hard)
// CerebraCare Context: Count completed Cerebral Palsy therapy activities in [0..10],
//   identify the most practiced domain, and flag under-practiced activities.
// Concepts: Frequency array, direct indexing, threshold filtering, mode tie-breaking
// Target Complexity: O(N + K) time, O(K) space

#include <iostream>
#include <vector>

// [SIMPLE] Build frequency histogram for activity IDs in [0..maxId]
std::vector<int> buildActivityFreq(const std::vector<int>& completed, int maxId) {
    std::vector<int> freq(maxId + 1, 0);
    for (int id : completed) {
        if (id >= 0 && id <= maxId) freq[id]++;
    }
    return freq;
}

// [MEDIUM] Find most practiced activity ID
int mostPracticedId(const std::vector<int>& freq) {
    int bestId = 0;
    for (size_t i = 1; i < freq.size(); ++i) {
        if (freq[i] > freq[bestId]) bestId = static_cast<int>(i);
    }
    return bestId;
}

// [HARD] Find all prescribed activities practiced fewer than `minTarget` times
std::vector<int> findDeficitActivities(const std::vector<int>& freq,
                                       const std::vector<int>& prescribedIds,
                                       int minTarget) {
    std::vector<int> deficits;
    for (int id : prescribedIds) {
        if (id >= 0 && id < static_cast<int>(freq.size()) && freq[id] < minTarget) {
            deficits.push_back(id);
        }
    }
    return deficits;
}

int main() {
    std::vector<int> completed = {1, 3, 1, 5, 3, 1, 2, 4};
    std::vector<int> prescribed = {1, 2, 3, 4, 5, 6};

    auto freq = buildActivityFreq(completed, 10);
    int topId = mostPracticedId(freq);
    std::cout << "Most practiced activity ID: " << topId << " (" << freq[topId] << "x)\n";

    auto deficits = findDeficitActivities(freq, prescribed, 2);
    std::cout << "Under-practiced prescribed IDs (<2x): ";
    for (int id : deficits) std::cout << id << " ";
    std::cout << "\n";
    return 0;
}
