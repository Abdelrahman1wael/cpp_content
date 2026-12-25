// I11. STL Ordered Map & Multimap - Patient Records & Multi-Session Logs
// CerebraCare Context: Store unique PatientID -> MotorScore mappings in std::map
//   and 1-to-many PatientID -> TherapyActivity logs in std::multimap.
// Concepts: std::map, std::multimap, equal_range, structured bindings
// Target Complexity: O(log N) per lookup/insert

#include <iostream>
#include <map>
#include <string>

int main() {
    // 1. std::map: Unique PatientID -> latest motor score
    std::map<int, int> latestScores;
    latestScores[101] = 78;
    latestScores[103] = 84;
    latestScores[102] = 71;

    std::cout << "=== Ordered Patient Motor Scores ===\n";
    for (const auto& [id, score] : latestScores) {
        std::cout << "Patient " << id << " -> Score " << score << "\n";
    }

    // 2. std::multimap: One patient can have multiple therapy sessions
    std::multimap<int, std::string> sessionLogs;
    sessionLogs.emplace(101, "Gait Training");
    sessionLogs.emplace(101, "Fine Motor OT");
    sessionLogs.emplace(102, "Aquatic Therapy");

    std::cout << "\nSessions for Patient 101:\n";
    auto range = sessionLogs.equal_range(101);
    for (auto it = range.first; it != range.second; ++it) {
        std::cout << "  - " << it->second << "\n";
    }
    return 0;
}
