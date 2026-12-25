// 00_03. Input Parsing & Clinical Stream Aggregation Services
// CerebraCare Context: Parse multi-record clinical telemetry streams, validate
//   entries, aggregate scores per therapy type, and filter high-performing
//   sessions.
// Concepts: std::istringstream, std::getline, validation, map aggregation
// Target Complexity: O(N log K) for K therapy categories

#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

struct ClinicalEntry {
  int patientId;
  std::string therapyType;
  int score;
};

// --- New Clinical Services ---

bool validateClinicalEntry(const ClinicalEntry &e) {
  return e.patientId > 0 && !e.therapyType.empty() && e.score >= 0 &&
         e.score <= 100;
}

std::vector<ClinicalEntry> parseCsvStreamService(const std::string &csvData) {
  std::istringstream csvStream(csvData);
  std::vector<ClinicalEntry> entries;
  std::string line;
  while (std::getline(csvStream, line)) {
    if (line.empty())
      continue;
    std::istringstream lineSs(line);
    std::string idStr, therapy, scoreStr;
    if (std::getline(lineSs, idStr, ',') &&
        std::getline(lineSs, therapy, ',') &&
        std::getline(lineSs, scoreStr, ',')) {
      ClinicalEntry e{std::stoi(idStr), therapy, std::stoi(scoreStr)};
      if (validateClinicalEntry(e))
        entries.push_back(e);
    }
  }
  return entries;
}

std::map<std::string, double>
averageScoreByTherapyService(const std::vector<ClinicalEntry> &entries) {
  std::map<std::string, std::pair<int, int>> acc; // therapy -> (sum, count)
  for (const auto &e : entries) {
    acc[e.therapyType].first += e.score;
    acc[e.therapyType].second += 1;
  }
  std::map<std::string, double> avgs;
  for (const auto &[therapy, sc] : acc) {
    avgs[therapy] = static_cast<double>(sc.first) / sc.second;
  }
  return avgs;
}

std::vector<ClinicalEntry>
filterAboveThresholdService(const std::vector<ClinicalEntry> &entries,
                            int minScore) {
  std::vector<ClinicalEntry> out;
  for (const auto &e : entries) {
    if (e.score >= minScore)
      out.push_back(e);
  }
  return out;
}

int main() {
  std::string rawCsv = "101,Gait,84\n102,Speech,79\n103,Gait,90\n104,FineMotor,"
                       "88\n-1,Invalid,150\n";
  auto entries = parseCsvStreamService(rawCsv);
  std::cout << "Valid parsed records: " << entries.size() << "\n";

  std::cout << "Average score by therapy:\n";
  for (const auto &[therapy, avg] : averageScoreByTherapyService(entries)) {
    std::cout << "  " << therapy << ": " << avg << "\n";
  }

  auto highPerformers = filterAboveThresholdService(entries, 85);
  std::cout << "Sessions >= 85: " << highPerformers.size() << "\n";
  return 0;
}
