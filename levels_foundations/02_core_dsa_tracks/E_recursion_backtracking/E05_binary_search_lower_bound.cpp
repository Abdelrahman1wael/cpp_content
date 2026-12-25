// ============================================================================
// E05. Binary Search — Lower/Upper Bound, LIS (O(N log N)), Jobs & Max-Min
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> E Recursion & Backtracking
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Lower/Upper Bound, Floor/Ceil & STL Equal Range
//     Phase 1: firstAtLeast (>= T), firstGreater (> T), lastAtMost & Range Count
//     Phase 2: STL std::lower_bound / upper_bound / equal_range on Structs
//
//   LEVEL 2 — Classic Lower-Bound Algorithms
//     Phase 3: Longest Increasing Subsequence (LIS) in O(N log N) via Tails
//     Phase 4: Weighted Interval Scheduling (DP + Binary Search, O(N log N))
//     Phase 5: Aggressive Placement (Max-Min Distance) & K-th Missing Positive
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Bound queries / K-th missing : O(log N)
//   - LIS / Weighted Job Scheduling: O(N log N)
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: BOUNDARY SEARCHES (SIMPLE -> MEDIUM)
// ============================================================================

// [SIMPLE-1] First index `i` with `arr[i] >= target` (or -1 if all < target).
int firstAtLeast(const std::vector<int>& arr, int target) {
    int l = 0;
    int r = static_cast<int>(arr.size()) - 1;
    int ans = -1;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (arr[static_cast<size_t>(mid)] >= target) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return ans;
}

// [SIMPLE-2] First index `i` with `arr[i] > target` (or -1 if all <= target).
int firstGreater(const std::vector<int>& arr, int target) {
    int l = 0;
    int r = static_cast<int>(arr.size()) - 1;
    int ans = -1;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (arr[static_cast<size_t>(mid)] > target) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return ans;
}

// [SIMPLE-3] Last index `i` with `arr[i] <= target` (floor index, or -1).
int lastAtMost(const std::vector<int>& arr, int target) {
    int l = 0;
    int r = static_cast<int>(arr.size()) - 1;
    int ans = -1;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (arr[static_cast<size_t>(mid)] <= target) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    return ans;
}

// [MEDIUM-1] Count elements in `[lo .. hi]` in O(log N) using STL bounds.
size_t countInSortedRange(const std::vector<int>& sorted, int lo, int hi) {
    if (lo > hi) return 0;
    auto itLo = std::lower_bound(sorted.begin(), sorted.end(), lo);
    auto itHi = std::upper_bound(sorted.begin(), sorted.end(), hi);
    return static_cast<size_t>(itHi - itLo);
}

// ============================================================================
// LEVEL 1 — PHASE 2: STL BOUNDS ON CUSTOM STRUCTS
// ============================================================================

struct TimedEvent {
    int timestamp;
    int id;
};

// Find index of first event with `timestamp >= targetTs` using `std::lower_bound`
// with a heterogeneous `(const TimedEvent&, int)` comparator!
int firstEventAtOrAfter(const std::vector<TimedEvent>& sortedEvents,
                        int targetTs) {
    auto it = std::lower_bound(
        sortedEvents.begin(), sortedEvents.end(), targetTs,
        [](const TimedEvent& ev, int ts) { return ev.timestamp < ts; });
    if (it == sortedEvents.end()) return -1;
    return static_cast<int>(it - sortedEvents.begin());
}

// ============================================================================
// LEVEL 2 — PHASE 3: LONGEST INCREASING SUBSEQUENCE (O(N LOG N))
// ============================================================================
// Patience-Sorting `tails` technique:
//   `tails[len - 1]` stores the SMALLEST possible ending value of any strictly
//   increasing subsequence of length `len` seen so far.
//   For each `x`:
//     - Find `it = std::lower_bound(tails.begin(), tails.end(), x)`
//       (use `upper_bound` instead if non-decreasing `<=` is allowed!).
//     - If `it == tails.end()`: `x` extends the longest subsequence -> push_back.
//     - Else: `*it = x` (makes that length end in a smaller value -> better!).
//   Answer = `tails.size()`. Complexity: O(N log N) time, O(N) space.

size_t longestIncreasingSubsequenceLen(const std::vector<int>& nums) {
    std::vector<int> tails;
    tails.reserve(nums.size());
    for (int x : nums) {
        auto it = std::lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) {
            tails.push_back(x);
        } else {
            *it = x;
        }
    }
    return tails.size();
}

// ============================================================================
// LEVEL 2 — PHASE 4: WEIGHTED JOB SCHEDULING (DP + BINARY SEARCH)
// ============================================================================
// Given jobs `[start, end, profit]`, pick non-overlapping jobs to maximize
// total profit (LeetCode 1235) in O(N log N) time:
//   1. Sort jobs by `end` ascending.
//   2. `dp[i]` = max profit using a subset of the first `i` jobs (`dp[0] = 0`).
//   3. For job `i - 1`: find the count `prevCount` of jobs whose `end <= start`
//      using `std::upper_bound` on `endTimes`!
//   4. `dp[i] = max(dp[i - 1], profit + dp[prevCount])`.

struct WeightedJob {
    int start;
    int end;
    int profit;
};

long long maxJobSchedulingProfit(std::vector<WeightedJob> jobs) {
    if (jobs.empty()) return 0;
    std::sort(jobs.begin(), jobs.end(),
              [](const WeightedJob& a, const WeightedJob& b) {
                  return a.end < b.end;
              });

    const size_t n = jobs.size();
    std::vector<int> endTimes(n);
    for (size_t i = 0; i < n; ++i) endTimes[i] = jobs[i].end;

    std::vector<long long> dp(n + 1, 0);
    for (size_t i = 1; i <= n; ++i) {
        const auto& job = jobs[i - 1];
        size_t prevCount = static_cast<size_t>(
            std::upper_bound(endTimes.begin(),
                             endTimes.begin() + static_cast<std::ptrdiff_t>(i - 1),
                             job.start) -
            endTimes.begin());
        dp[i] = std::max(dp[i - 1], job.profit + dp[prevCount]);
    }
    return dp[n];
}

// ============================================================================
// LEVEL 2 — PHASE 5: AGGRESSIVE PLACEMENT & K-TH MISSING POSITIVE
// ============================================================================

// [HARD-1] Maximize Minimum Distance Between `k` Placed Items ("Aggressive Cows"):
// Given sorted `stalls` and `k >= 2`, place `k` items at stall positions so the
// minimum pairwise distance is as large as possible.
int maxMinPlacementDistance(std::vector<int> stalls, int k) {
    assert(k >= 2 && static_cast<int>(stalls.size()) >= k);
    std::sort(stalls.begin(), stalls.end());

    auto canPlace = [&](int minDist) {
        int placed = 1;
        int lastPos = stalls[0];
        for (size_t i = 1; i < stalls.size(); ++i) {
            if (stalls[i] - lastPos >= minDist) {
                ++placed;
                lastPos = stalls[i];
                if (placed == k) return true;
            }
        }
        return false;
    };

    int lo = 1;
    int hi = stalls.back() - stalls.front();
    int best = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (canPlace(mid)) {
            best = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return best;
}

// [HARD-2] K-th Missing Positive Integer in a Strictly Increasing Array (O(log N)):
// At index `i`, how many positive integers are missing BEFORE `arr[i]`?
// Exactly `missing(i) = arr[i] - (i + 1)`!
// Binary search the first index `lo` where `missing(lo) >= k`; answer = `lo + k`.
int findKthMissingPositive(const std::vector<int>& arr, int k) {
    int lo = 0;
    int hi = static_cast<int>(arr.size());
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        int missing = arr[static_cast<size_t>(mid)] - (mid + 1);
        if (missing < k) lo = mid + 1;
        else hi = mid;
    }
    return lo + k;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `longestIncreasingSubsequenceLen` ===\n";
    // Input: {10, 9, 2, 5, 3, 7, 101, 18}
    //   10  -> tails=[10]
    //   9   -> tails=[9]
    //   2   -> tails=[2]
    //   5   -> tails=[2, 5]
    //   3   -> tails=[2, 3]
    //   7   -> tails=[2, 3, 7]
    //   101 -> tails=[2, 3, 7, 101]
    //   18  -> tails=[2, 3, 7, 18]  => LIS length = 4!
    std::cout << "  LIS length = "
              << longestIncreasingSubsequenceLen({10, 9, 2, 5, 3, 7, 101, 18})
              << "\n";

    std::cout << "\n=== Phase 6B: Traced `findKthMissingPositive({2,3,4,7,11}, k=5)` ===\n";
    // missing counts: [1, 1, 1, 3, 6]
    //   first index with missing >= 5 is lo=4 (arr[4]=11, missing=6)
    //   answer = 4 + 5 = 9! (missing: 1, 5, 6, 8, 9)
    std::cout << "  5th missing positive = "
              << findKthMissingPositive({2, 3, 4, 7, 11}, 5) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    std::vector<int> s = {40, 55, 70, 70, 85};
    assert(firstAtLeast(s, 70) == 2);
    assert(firstGreater(s, 70) == 4);
    assert(lastAtMost(s, 70) == 3);
    assert(lastAtMost(s, 30) == -1);
    assert(countInSortedRange(s, 55, 70) == 3);

    std::vector<TimedEvent> evs = {{10, 1}, {25, 2}, {25, 3}, {40, 4}};
    assert(firstEventAtOrAfter(evs, 25) == 1);
    assert(firstEventAtOrAfter(evs, 50) == -1);

    // Phase 3 tests: LIS
    assert(longestIncreasingSubsequenceLen({10, 9, 2, 5, 3, 7, 101, 18}) == 4);
    assert(longestIncreasingSubsequenceLen({7, 7, 7}) == 1);

    // Phase 4 tests: Weighted Job Scheduling
    assert(maxJobSchedulingProfit({{1, 2, 50}, {3, 5, 20}, {6, 19, 100}, {2, 100, 200}}) == 250);

    // Phase 5 tests: Aggressive Placement & K-th Missing
    assert(maxMinPlacementDistance({1, 2, 8, 4, 9}, 3) == 3); // 1, 4, 8 (or 9)
    assert(findKthMissingPositive({2, 3, 4, 7, 11}, 5) == 9);
    assert(findKthMissingPositive({1, 2, 3, 4}, 2) == 6);

    std::cout << "\n[PASS] All E05 lower/upper-bound assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
