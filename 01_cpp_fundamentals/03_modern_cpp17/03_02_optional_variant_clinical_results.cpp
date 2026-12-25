// 03_02. std::optional, std::variant & Clinical Lookup Services
// CerebraCare Context: Safely query nullable patient assessments
// (std::optional),
//   classify risk tiers, and dispatch typed telemetry payloads (std::variant).
// Concepts: <optional>, <variant>, std::visit, value_or, lookup service
// Target Complexity: O(1) lookup and dispatch

#include <iostream>
#include <optional>
#include <string>
#include <unordered_map>
#include <variant>

using SensorPayload = std::variant<int, double, std::string>;

// --- New Clinical Services ---

class AssessmentLookupService {
private:
  std::unordered_map<int, int> gmfcsByPatient = {{101, 2}, {102, 4}, {103, 1}};

public:
  std::optional<int> findGmfcs(int patientId) const {
    auto it = gmfcsByPatient.find(patientId);
    if (it == gmfcsByPatient.end())
      return std::nullopt;
    return it->second;
  }

  std::string riskTier(int patientId) const {
    auto lvl = findGmfcs(patientId);
    if (!lvl.has_value())
      return "Unassessed";
    if (*lvl >= 4)
      return "High-Support";
    if (*lvl >= 2)
      return "Moderate-Support";
    return "Low-Support";
  }
};

std::string formatTelemetryService(const SensorPayload &payload) {
  return std::visit(
      [](const auto &val) -> std::string {
        using T = std::decay_t<decltype(val)>;
        if constexpr (std::is_same_v<T, std::string>)
          return "Note: " + val;
        else
          return "Metric: " + std::to_string(val);
      },
      payload);
}

int main() {
  AssessmentLookupService lookup;
  std::cout << "Patient 101 Tier: " << lookup.riskTier(101) << "\n";
  std::cout << "Patient 999 Tier: " << lookup.riskTier(999) << "\n";
  std::cout << formatTelemetryService(84) << "\n";
  std::cout << formatTelemetryService(std::string("AFO-Calibrated")) << "\n";
  return 0;
}
