// F1. Two Pointers - Target Combined Score & Closest Pair (Simple -> Medium -> Hard)
// CerebraCare Context: Pair morning + afternoon Cerebral Palsy therapy blocks
//   to hit an exact target score, or find the closest pair without exceeding a fatigue cap.
// Concepts: Opposite-direction two pointers on sorted arrays
// Target Complexity: O(N) on sorted input, O(1) extra space

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <utility>
#include <vector>

// [SIMPLE] Find any pair summing to exact target
bool hasExactPair(const std::vector<int>& sorted, int target, std::pair<int, int>& out) {
    int l = 0, r = static_cast<int>(sorted.size()) - 1;
    while (l < r) {
        int s = sorted[l] + sorted[r];
        if (s == target) { out = {sorted[l], sorted[r]}; return true; }
        if (s < target) ++l;
        else --r;
    }
    return false;
}

// [MEDIUM] Count all pairs whose sum is <= maxFatigue
int countPairsWithinBudget(const std::vector<int>& sorted, int maxFatigue) {
    int l = 0, r = static_cast<int>(sorted.size()) - 1, count = 0;
    while (l < r) {
        if (sorted[l] + sorted[r] <= maxFatigue) {
            count += (r - l);
            ++l;
        } else {
            --r;
        }
    }
    return count;
}

// [HARD] Find pair with sum closest to target
std::pair<int, int> closestPairToTarget(const std::vector<int>& sorted, int target) {
    int l = 0, r = static_cast<int>(sorted.size()) - 1;
    int bestDiff = 1e9;
    std::pair<int, int> bestPair = {sorted[l], sorted[r]};
    while (l < r) {
        int sum = sorted[l] + sorted[r];
        int diff = std::abs(sum - target);
        if (diff < bestDiff) {
            bestDiff = diff;
            bestPair = {sorted[l], sorted[r]};
        }
        if (sum < target) ++l;
        else --r;
    }
    return bestPair;
}

int main() {
    std::vector<int> scores = {12, 18, 25, 30, 42};
    std::pair<int, int> exact;
    if (hasExactPair(scores, 48, exact)) {
        std::cout << "Exact 48 pair: " << exact.first << " + " << exact.second << "\n";
    }
    std::cout << "Pairs <= 50 fatigue: " << countPairsWithinBudget(scores, 50) << "\n";
    auto closest = closestPairToTarget(scores, 53);
    std::cout << "Closest to 53: " << closest.first << " + " << closest.second << "\n";
    return 0;
}
