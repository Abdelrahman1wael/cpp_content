// S02. [CF ~900] Balanced Morning/Afternoon Fatigue Pairing
// CerebraCare Problem: Given 2N therapy exercises with fatigue costs, pair them
//   into N days (one morning, one afternoon) to minimize the maximum daily fatigue.
// Approach: Sort fatigue values and pair smallest with largest (two pointers).
// Complexity: O(N log N) time, O(1) extra space.

#include <algorithm>
#include <iostream>
#include <vector>

int minMaxDailyFatigue(std::vector<int> fatigue) {
    std::sort(fatigue.begin(), fatigue.end());
    int n = static_cast<int>(fatigue.size());
    int worstDay = 0;
    for (int i = 0; i < n / 2; ++i) {
        worstDay = std::max(worstDay, fatigue[i] + fatigue[n - 1 - i]);
    }
    return worstDay;
}

int main() {
    std::vector<int> fatigue = {10, 35, 20, 40, 15, 30};
    std::cout << "Minimized peak daily fatigue: " << minMaxDailyFatigue(fatigue) << "\n";
    return 0;
}
