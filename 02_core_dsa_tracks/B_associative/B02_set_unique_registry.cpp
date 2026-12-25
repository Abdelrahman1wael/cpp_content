// B2. Set - Unique Patient Registry & Cohort Set Operations (Simple -> Medium -> Hard)
// Problem Solving: Deduplicate checked-in patient IDs, find patients in BOTH
//   morning & afternoon cohorts (set intersection), and find missing follow-ups.
// Complexity: O(N log N) for set construction & set operations.

#include <cassert>
#include <iostream>
#include <set>
#include <vector>

// [SIMPLE] Count unique patients from raw check-in log
int countUniquePatients(const std::vector<int>& checkins) {
    return static_cast<int>(std::set<int>(checkins.begin(), checkins.end()).size());
}

// [MEDIUM] Set intersection: patients who attended BOTH PT and OT cohorts
std::vector<int> attendedBoth(const std::set<int>& pt, const std::set<int>& ot) {
    std::vector<int> common;
    for (int id : pt) {
        if (ot.count(id)) common.push_back(id);
    }
    return common;
}

// [HARD] First missing positive patient ID >= startId (mex-like gap finder)
int firstMissingIdFrom(const std::set<int>& activeIds, int startId) {
    int expected = startId;
    for (auto it = activeIds.lower_bound(startId); it != activeIds.end(); ++it) {
        if (*it != expected) return expected;
        ++expected;
    }
    return expected;
}

int main() {
    assert(countUniquePatients({101, 102, 101, 104}) == 3);
    assert((attendedBoth({101, 102, 103}, {102, 103, 105}) == std::vector<int>{102, 103}));
    assert(firstMissingIdFrom({101, 102, 104, 105}, 101) == 103);
    std::cout << "B02 passed all set problem-solving tests.\n";
    return 0;
}
