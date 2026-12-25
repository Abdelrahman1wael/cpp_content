// Y04. Strategy Pattern - Swappable Clinical Scoring Models
// CerebraCare Context: Swap between different Cerebral Palsy evaluation strategies
//   (Gait Endurance vs Fine-Motor Dexterity) at runtime without changing caller code.
// Concepts: Strategy interface, dependency injection, std::unique_ptr
// Complexity: O(N) per evaluation over N raw metrics.

#include <iostream>
#include <memory>
#include <numeric>
#include <vector>

class ScoringStrategy {
public:
    virtual ~ScoringStrategy() = default;
    virtual double evaluate(const std::vector<int>& metrics) const = 0;
};

class MeanEnduranceStrategy : public ScoringStrategy {
public:
    double evaluate(const std::vector<int>& metrics) const override {
        if (metrics.empty()) return 0.0;
        double sum = std::accumulate(metrics.begin(), metrics.end(), 0.0);
        return sum / static_cast<double>(metrics.size());
    }
};

class PeakBurstStrategy : public ScoringStrategy {
public:
    double evaluate(const std::vector<int>& metrics) const override {
        if (metrics.empty()) return 0.0;
        int best = metrics[0];
        for (int m : metrics) if (m > best) best = m;
        return static_cast<double>(best);
    }
};

int main() {
    std::vector<int> trialScores = {72, 78, 85, 81};
    std::unique_ptr<ScoringStrategy> strat = std::make_unique<MeanEnduranceStrategy>();
    std::cout << "Endurance Mean Score: " << strat->evaluate(trialScores) << "\n";

    strat = std::make_unique<PeakBurstStrategy>();
    std::cout << "Peak Burst Score    : " << strat->evaluate(trialScores) << "\n";
    return 0;
}
