// O02. Java Built-ins to C++17 STL & Clinical Validation Services
// CerebraCare Context: Translate Java String/Regex/Math idioms into reusable
//   C++17 clinical services (String.join, batch ID regex validation, summary stats).
// Concepts: ostringstream, regex_match, String.join, IntSummaryStatistics
// Target Complexity: O(N) for join, validation, and summary

#include <algorithm>
#include <iostream>
#include <numeric>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

// --- New Clinical Services (Java-to-C++17 Idioms) ---

std::string javaJoinCsvService(const std::vector<std::string>& domains) {
    std::ostringstream oss;
    for (size_t i = 0; i < domains.size(); ++i) {
        if (i > 0) oss << ",";
        oss << domains[i];
    }
    return oss.str();
}

int javaCountValidIdsService(const std::vector<std::string>& ids) {
    const std::regex pattern("CP-[0-9]{4}");
    int valid = 0;
    for (const auto& id : ids) {
        if (std::regex_match(id, pattern)) ++valid;
    }
    return valid;
}

struct ClinicalSummaryStats {
    int count = 0;
    int minVal = 0;
    int maxVal = 0;
    double avg = 0.0;
};

ClinicalSummaryStats javaSummaryStatsService(const std::vector<int>& scores) {
    if (scores.empty()) return {};
    int sum = std::accumulate(scores.begin(), scores.end(), 0);
    int mn = *std::min_element(scores.begin(), scores.end());
    int mx = *std::max_element(scores.begin(), scores.end());
    return {static_cast<int>(scores.size()), mn, mx,
            static_cast<double>(sum) / static_cast<double>(scores.size())};
}

int main() {
    std::cout << "Joined domains: " << javaJoinCsvService({"Gait", "Balance", "OT"}) << "\n";
    std::cout << "Valid CP IDs  : " << javaCountValidIdsService({"CP-1042", "BAD-99", "CP-2001"}) << "\n";
    auto stats = javaSummaryStatsService({74, 82, 68, 91});
    std::cout << "Summary Stats -> Min: " << stats.minVal << ", Max: " << stats.maxVal
              << ", Avg: " << stats.avg << "\n";
    return 0;
}
