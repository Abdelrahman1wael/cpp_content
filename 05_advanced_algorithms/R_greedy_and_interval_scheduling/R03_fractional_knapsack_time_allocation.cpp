// R03. Greedy Fractional Knapsack - Flexible Home-Exercise Time Allocation
// CerebraCare Context: Allocate a 45-minute daily home-therapy budget across
//   divisible exercises (stretching, balance, grip) sorted by gain-per-minute.
// Concepts: Greedy ratio sorting, fractional allocation
// Target Complexity: O(N log N) time, O(1) extra space

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

struct DivisibleExercise {
    std::string name;
    double maxMinutes;
    double totalGain;
};

int main() {
    double budget = 45.0;
    std::vector<DivisibleExercise> exercises = {
        {"Ankle Stretch", 20.0, 30.0},
        {"Balance Hold",  25.0, 45.0},
        {"Grip Squeeze",  15.0, 27.0}
    };

    std::sort(exercises.begin(), exercises.end(), [](const auto& a, const auto& b) {
        return (a.totalGain / a.maxMinutes) > (b.totalGain / b.maxMinutes);
    });

    double earnedGain = 0.0;
    std::cout << std::fixed << std::setprecision(1);
    for (const auto& ex : exercises) {
        if (budget <= 0.0) break;
        double take = std::min(budget, ex.maxMinutes);
        earnedGain += take * (ex.totalGain / ex.maxMinutes);
        budget -= take;
        std::cout << "Allocated " << take << " min to " << ex.name << "\n";
    }
    std::cout << "Total expected motor gain: " << earnedGain << "\n";
    return 0;
}
