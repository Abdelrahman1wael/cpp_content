// T03. [CF ~1400] Binary Search on Answer - Maximize Minimum Rest Gap
// CerebraCare Problem: Given N available clinic time slots (in hours) and K
//   high-intensity PT sessions to schedule, maximize the minimum rest gap between sessions.
// Approach: Sort slots, binary search on gap D with greedy placement check.
// Complexity: O(N log(maxCoord)) time, O(1) extra space.

#include <algorithm>
#include <iostream>
#include <vector>

bool canPlace(const std::vector<int>& slots, int k, int minGap) {
    int count = 1, last = slots[0];
    for (size_t i = 1; i < slots.size(); ++i) {
        if (slots[i] - last >= minGap) {
            ++count;
            last = slots[i];
            if (count >= k) return true;
        }
    }
    return false;
}

int maxMinRestGap(std::vector<int> slots, int k) {
    std::sort(slots.begin(), slots.end());
    int lo = 1, hi = slots.back() - slots.front(), ans = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (canPlace(slots, k, mid)) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return ans;
}

int main() {
    std::vector<int> availableHours = {1, 2, 4, 8, 9};
    std::cout << "Max minimum rest gap for 3 PT sessions: "
              << maxMinRestGap(availableHours, 3) << " hr\n";
    return 0;
}
