// 03_01. Lambdas, std::function & Multi-Rule Clinical Alert Service
// CerebraCare Context: Register multiple clinical alert rules (spasticity
// spike,
//   hypotonic drop, sustained elevation) using lambdas and std::function.
// Concepts: Lambda capture, std::function, rule-engine service
// Target Complexity: O(N * R) for N samples and R alert rules

#include <functional>
#include <iostream>
#include <string>
#include <vector>

class ClinicalAlertRuleService {
private:
  struct Rule {
    std::string name;
    std::function<bool(int)> predicate;
  };
  std::vector<Rule> rules;

public:
  void registerRule(std::string name, std::function<bool(int)> pred) {
    rules.push_back({std::move(name), std::move(pred)});
  }

  int evaluateStream(const std::vector<int> &samples) const {
    int alerts = 0;
    for (int val : samples) {
      for (const auto &r : rules) {
        if (r.predicate(val)) {
          ++alerts;
          std::cout << "[" << r.name << "] Triggered at " << val << " uV\n";
        }
      }
    }
    return alerts;
  }
};

int main() {
  ClinicalAlertRuleService alertSvc;
  int highEmg = 175;
  int lowEmg = 40;

  alertSvc.registerRule("Spasticity-Spike",
                        [highEmg](int v) { return v >= highEmg; });
  alertSvc.registerRule("Sensor-Dropoff",
                        [lowEmg](int v) { return v <= lowEmg; });

  std::vector<int> emgSamples = {95, 30, 185, 120, 210};
  int total = alertSvc.evaluateStream(emgSamples);
  std::cout << "Total alerts dispatched: " << total << "\n";
  return 0;
}
