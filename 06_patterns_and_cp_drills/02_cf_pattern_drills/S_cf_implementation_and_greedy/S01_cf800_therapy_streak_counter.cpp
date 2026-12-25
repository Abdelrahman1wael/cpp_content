// S01. [CF ~800] Longest Daily Gait-Step Streak
// CerebraCare Problem: Given N daily gait-step counts and a target threshold T,
//   find the maximum number of consecutive days the patient met or exceeded T.
// Approach: Single linear pass tracking current and best streak.
// Complexity: O(N) time, O(1) extra space.

#include <algorithm>
#include <iostream>
#include <vector>

int maxGaitStreak(const std::vector<int>& steps, int target) {
    int cur = 0, best = 0;
    for (int s : steps) {
        if (s >= target) {
            ++cur;
            best = std::max(best, cur);
        } else {
            cur = 0;
        }
    }
    return best;
}

int main() {
    std::vector<int> dailySteps = {420, 510, 530, 490, 550, 600, 580, 410};
    int target = 500;
    std::cout << "Longest gait streak (>= " << target << " steps): "
              << maxGaitStreak(dailySteps, target) << " days\n";
    return 0;
}
