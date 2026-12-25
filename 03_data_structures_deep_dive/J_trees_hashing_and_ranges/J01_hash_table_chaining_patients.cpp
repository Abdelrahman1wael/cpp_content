// I07. Hash Table (Separate Chaining) - Patient Profile Lookup
// CerebraCare Context: Map patient IDs (e.g. "CP-101") to their active
//   rehabilitation protocol in O(1) average time using separate chaining.
// Concepts: Bucket array, std::list chaining, std::hash, insert/update/search/delete
// Target Complexity: O(1) average lookup/insert/delete, O(N) worst case

#include <functional>
#include <iostream>
#include <list>
#include <string>
#include <utility>
#include <vector>

class PatientHashTable {
private:
    static constexpr size_t kBuckets = 11;
    std::vector<std::list<std::pair<std::string, std::string>>> table;

    size_t bucketIndex(const std::string& key) const {
        return std::hash<std::string>{}(key) % kBuckets;
    }

public:
    PatientHashTable() : table(kBuckets) {}

    void upsert(const std::string& patientId, const std::string& protocol) {
        size_t idx = bucketIndex(patientId);
        for (auto& entry : table[idx]) {
            if (entry.first == patientId) {
                entry.second = protocol;
                return;
            }
        }
        table[idx].emplace_back(patientId, protocol);
    }

    std::string find(const std::string& patientId) const {
        size_t idx = bucketIndex(patientId);
        for (const auto& entry : table[idx]) {
            if (entry.first == patientId) return entry.second;
        }
        return "Not Found";
    }

    bool remove(const std::string& patientId) {
        size_t idx = bucketIndex(patientId);
        for (auto it = table[idx].begin(); it != table[idx].end(); ++it) {
            if (it->first == patientId) {
                table[idx].erase(it);
                return true;
            }
        }
        return false;
    }
};

int main() {
    PatientHashTable registry;
    registry.upsert("CP-101", "GMFCS-II Gait & Balance");
    registry.upsert("CP-102", "GMFCS-III Walker Endurance");
    registry.upsert("CP-103", "GMFCS-I Running & Agility");

    std::cout << "CP-102 -> " << registry.find("CP-102") << "\n";
    registry.upsert("CP-102", "GMFCS-III Walker + AFO");
    std::cout << "CP-102 (updated) -> " << registry.find("CP-102") << "\n";

    registry.remove("CP-103");
    std::cout << "CP-103 (after delete) -> " << registry.find("CP-103") << "\n";
    return 0;
}
