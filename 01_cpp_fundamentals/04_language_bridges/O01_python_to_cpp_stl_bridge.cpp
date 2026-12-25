// O01. Python Built-ins to C++17 STL & Clinical Cohort Services
// CerebraCare Context: Translate Python clinical analytics idioms (sum, any/all,
//   zip, list comprehension, collections.Counter) into reusable C++17 services.
// Concepts: accumulate, any_of/all_of, zip service, Counter frequency map
// Target Complexity: O(N) for linear scans and Counter

#include <algorithm>
#include <iostream>
#include <numeric>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// --- New Clinical Services (Pythonic C++17 Idioms) ---

std::vector<std::pair<std::string, int>> pythonZipRosterService(
    const std::vector<std::string>& patients, const std::vector<int>& scores) {
    std::vector<std::pair<std::string, int>> zipped;
    for (size_t i = 0; i < patients.size() && i < scores.size(); ++i) {
        zipped.emplace_back(patients[i], scores[i]);
    }
    return zipped;
}

std::vector<int> pythonFilterAboveService(const std::vector<int>& scores, int minScore) {
    std::vector<int> out;
    std::copy_if(scores.begin(), scores.end(), std::back_inserter(out),
                 [minScore](int s) { return s >= minScore; });
    return out;
}

std::unordered_map<int, int> pythonCounterGmfcsService(const std::vector<int>& levels) {
    std::unordered_map<int, int> counts;
    for (int lvl : levels) counts[lvl]++;
    return counts;
}

int main() {
    std::vector<std::string> patients = {"Maya", "Omar", "Nour", "Kareem"};
    std::vector<int> motorScores = {72, 78, 85, 69};

    auto roster = pythonZipRosterService(patients, motorScores);
    auto passed = pythonFilterAboveService(motorScores, 75);
    auto gmfcsCounts = pythonCounterGmfcsService({2, 3, 1, 2, 4, 2});

    std::cout << "Zipped roster size: " << roster.size()
              << " | Passing (>=75): " << passed.size()
              << " | GMFCS-II count: " << gmfcsCounts[2] << "\n";
    return 0;
}
