// T01. [CF ~1200] Binary Search on Answer - Minimum Walker Speed
// CerebraCare Problem: A patient has N rehab track segments of lengths L[i] meters
//   and H total hours to complete them (each segment takes ceil(L[i] / speed) hours).
//   Find the minimum integer speed (m/hr) to finish within H hours.
// Approach: Monotonic predicate check(speed) + binary search on [1, max(L)].
// Complexity: O(N log(max L)) time, O(1) extra space.

#include <algorithm>
#include <iostream>
#include <vector>

bool canFinish(const std::vector<int>& segments, long long speed, long long maxHours) {
    long long hours = 0;
    for (int len : segments) {
        hours += (len + speed - 1) / speed; // integer ceil
    }
    return hours <= maxHours;
}

int minWalkerSpeed(const std::vector<int>& segments, long long maxHours) {
    long long lo = 1;
    long long hi = *std::max_element(segments.begin(), segments.end());
    long long ans = hi;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (canFinish(segments, mid, maxHours)) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return static_cast<int>(ans);
}

int main() {
    std::vector<int> laps = {30, 60, 70, 110};
    long long maxHours = 8;
    std::cout << "Minimum walker speed: " << minWalkerSpeed(laps, maxHours) << " m/hr\n";
    return 0;
}
