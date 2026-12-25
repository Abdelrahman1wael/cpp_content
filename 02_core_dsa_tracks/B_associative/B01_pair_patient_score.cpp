// B1. Pair - Patient ID, Score & Multi-Criteria Ranking (Simple -> Medium -> Hard)
// CerebraCare Context: Rank Cerebral Palsy patients by motor score, compute
//   top-K improvements, and pair baseline vs follow-up scores for progress delta.
// Concepts: std::pair, custom comparator lambdas, structured bindings
// Target Complexity: O(N log N) sorting, O(N) delta analysis

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

// [SIMPLE] Sort (patientID, score) descending by score, tie-break ascending by ID
void sortLeaderboard(std::vector<std::pair<int, int>>& records) {
    std::sort(records.begin(), records.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });
}

// [MEDIUM] Compute progress delta between (baseline, followUp) pairs
std::vector<std::pair<int, int>> computeProgressDeltas(
    const std::vector<std::pair<int, int>>& baseline,
    const std::vector<std::pair<int, int>>& followUp) {
    std::vector<std::pair<int, int>> deltas;
    for (size_t i = 0; i < baseline.size() && i < followUp.size(); ++i) {
        if (baseline[i].first == followUp[i].first) {
            deltas.emplace_back(baseline[i].first, followUp[i].second - baseline[i].second);
        }
    }
    return deltas;
}

// [HARD] Return top-K patients whose gain >= minGain
std::vector<std::pair<int, int>> topImprovedPatients(
    const std::vector<std::pair<int, int>>& deltas, int minGain, size_t k) {
    std::vector<std::pair<int, int>> filtered;
    for (const auto& p : deltas) {
        if (p.second >= minGain) filtered.push_back(p);
    }
    sortLeaderboard(filtered);
    if (filtered.size() > k) filtered.resize(k);
    return filtered;
}

int main() {
    std::vector<std::pair<int, int>> baseline = {{101, 74}, {102, 68}, {103, 81}};
    std::vector<std::pair<int, int>> followUp = {{101, 86}, {102, 72}, {103, 90}};

    auto deltas = computeProgressDeltas(baseline, followUp);
    auto top2 = topImprovedPatients(deltas, 5, 2);

    std::cout << "Top Improved Patients (>= +5 gain):\n";
    for (const auto& [id, gain] : top2) {
        std::cout << "  Patient " << id << ": +" << gain << " pts\n";
    }
    return 0;
}
