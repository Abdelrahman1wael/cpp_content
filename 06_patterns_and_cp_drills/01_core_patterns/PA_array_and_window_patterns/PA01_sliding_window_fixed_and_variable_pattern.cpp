// PATTERN PA01: Sliding Window (Fixed-Size & Variable Shrinking Window)
// When to Use: Contiguous subarray/stream analytics (rolling gait cadence, max K-day steps,
//   shortest/longest therapy streak meeting a fatigue or step threshold).
// Complexity: O(N) time, O(1) extra space.

#include <algorithm>
#include <iostream>
#include <vector>

// Pattern A: Fixed-Size Sliding Window (size K)
double maxFixedWindowAverage(const std::vector<int>& data, size_t k) {
    if (k == 0 || data.size() < k) return 0.0;
    long long windowSum = 0;
    for (size_t i = 0; i < k; ++i) windowSum += data[i];
    long long bestSum = windowSum;

    for (size_t r = k; r < data.size(); ++r) {
        windowSum += data[r] - data[r - k];
        bestSum = std::max(bestSum, windowSum);
    }
    return static_cast<double>(bestSum) / static_cast<double>(k);
}

// Pattern B: Variable-Size Shrinking Window (expand right, shrink left while valid/invalid)
size_t longestWindowUnderBudget(const std::vector<int>& fatigue, int maxBudget) {
    size_t l = 0, bestLen = 0;
    long long currentSum = 0;
    for (size_t r = 0; r < fatigue.size(); ++r) {
        currentSum += fatigue[r];
        while (currentSum > maxBudget && l <= r) {
            currentSum -= fatigue[l++];
        }
        bestLen = std::max(bestLen, r - l + 1);
    }
    return bestLen;
}

int main() {
    std::vector<int> dailySteps = {420, 510, 530, 490, 560};
    std::vector<int> fatigue    = {15, 20, 25, 10, 15, 30};
    std::cout << "Best 3-day step avg: " << maxFixedWindowAverage(dailySteps, 3) << "\n";
    std::cout << "Longest streak <= 50 fatigue: " << longestWindowUnderBudget(fatigue, 50) << " days\n";
    return 0;
}
