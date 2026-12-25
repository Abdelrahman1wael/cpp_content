// F5. Fixed Sliding Window - Max Sum & Min Average Subarray (Simple -> Medium -> Hard)
// Problem Solving: Find the K-day window with maximum total gait steps and the
//   K-day window with minimum average fatigue (with O(1) slide updates).
// Complexity: O(N) time, O(1) extra space.

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// [SIMPLE/MEDIUM] Max sum of any contiguous subarray of length k
long long maxSumWindowK(const std::vector<int>& a, size_t k) {
    if (k == 0 || a.size() < k) return 0;
    long long win = 0;
    for (size_t i = 0; i < k; ++i) win += a[i];
    long long best = win;
    for (size_t i = k; i < a.size(); ++i) {
        win += a[i] - a[i - k];
        best = std::max(best, win);
    }
    return best;
}

// [HARD] Minimum average of any contiguous subarray of length k
double minAvgWindowK(const std::vector<int>& a, size_t k) {
    if (k == 0 || a.size() < k) return 0.0;
    long long win = 0;
    for (size_t i = 0; i < k; ++i) win += a[i];
    long long bestMin = win;
    for (size_t i = k; i < a.size(); ++i) {
        win += a[i] - a[i - k];
        bestMin = std::min(bestMin, win);
    }
    return static_cast<double>(bestMin) / static_cast<double>(k);
}

int main() {
    std::vector<int> steps = {400, 520, 480, 610, 590, 430};
    assert(maxSumWindowK(steps, 3) == 1680); // 480+610+590
    assert(minAvgWindowK(steps, 2) == 460.0); // (400+520)/2
    std::cout << "F05 passed all fixed sliding-window tests.\n";
    return 0;
}
