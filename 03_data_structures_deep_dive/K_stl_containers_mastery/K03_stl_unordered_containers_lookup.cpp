// I12. STL Unordered Containers - O(1) Average Clinical Lookups
// CerebraCare Context: Compare unordered_set, unordered_multiset, unordered_map,
//   and unordered_multimap for fast check-ins, frequency counting, and event logs.
// Concepts: Hash-backed containers, bucket_count, load_factor, O(1) average lookup
// Target Complexity: O(1) average insert/find/count, O(N) worst case

#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>

int main() {
    // 1. unordered_set: Fast duplicate check-in detection
    std::unordered_set<int> checkedIn = {101, 104, 109};
    std::cout << "Patient 104 checked in? " << (checkedIn.count(104) ? "Yes" : "No") << "\n";

    // 2. unordered_multiset: Frequency of Ashworth spasticity grades
    std::unordered_multiset<int> ashworthGrades = {1, 2, 1, 3, 2, 1};
    std::cout << "Grade 1 occurrences: " << ashworthGrades.count(1) << "\n";

    // 3. unordered_map: Fast PatientName -> GMFCS Level lookup
    std::unordered_map<std::string, int> gmfcsMap = {
        {"Maya", 2}, {"Omar", 3}, {"Nour", 1}
    };
    std::cout << "Omar GMFCS Level: " << gmfcsMap["Omar"] << "\n";
    std::cout << "Hash table buckets: " << gmfcsMap.bucket_count()
              << ", load factor: " << gmfcsMap.load_factor() << "\n";

    // 4. unordered_multimap: Fast multi-event clinical alerts
    std::unordered_multimap<std::string, std::string> alerts;
    alerts.emplace("Maya", "AFO Strap Check");
    alerts.emplace("Maya", "Hydration Break");
    std::cout << "Alerts for Maya: " << alerts.count("Maya") << "\n";
    return 0;
}
