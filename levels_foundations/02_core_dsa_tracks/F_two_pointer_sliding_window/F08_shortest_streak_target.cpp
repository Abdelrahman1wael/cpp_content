// ============================================================================
// F08. Shrink-While-Valid Windows — Min Sum >= S, Min Window Substring & More
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> F Two Pointer & Sliding Window
// Standard: C++17 (<algorithm>, <array>, <cassert>, <cstddef>, <iostream>, <string>, <unordered_map>, <unordered_set>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Numeric Shrink-While-Valid & Prefix + Binary Search Bridge
//     Phase 1: Shortest Subarray Sum >= S (O(N), Returning Exact Bounds)
//     Phase 2: O(N log N) Prefix Sum + std::lower_bound Alternative
//
//   LEVEL 2 — Classic "Shrink-While-Valid" Minimum-Window Problems
//     Phase 3: Minimum Window Substring (LeetCode 76, O(|S| + |T|))
//     Phase 4: Smallest Window Containing Every Distinct Element (O(N))
//     Phase 5: Balanced String Replacement (Outside-Window Constraint, O(N))
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - All shrink-while-valid sliding windows : O(N) time
// ============================================================================

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: SHORTEST SUBARRAY >= S (SLIDING VS BINARY SEARCH)
// ============================================================================
// Pattern ("Expand until valid, then SHRINK WHILE VALID"):
//   for (r = 0 .. N-1):
//       add a[r] to window
//       while (windowIsValid()):
//           best = min(best, r - l + 1)
//           remove a[l++] from window

struct WindowSpan {
    size_t length = 0; // 0 if no valid window exists
    size_t start = 0;
    size_t end = 0;
};

// [SIMPLE-1] Shortest subarray of non-negative ints with `sum >= target`.
WindowSpan minSubarrayAtLeast(const std::vector<int>& nums, long long target) {
    size_t l = 0;
    long long sum = 0;
    size_t bestLen = nums.size() + 1;
    size_t bestL = 0;
    size_t bestR = 0;

    for (size_t r = 0; r < nums.size(); ++r) {
        assert(nums[r] >= 0);
        sum += nums[r];
        while (sum >= target && l <= r) {
            if (r - l + 1 < bestLen) {
                bestLen = r - l + 1;
                bestL = l;
                bestR = r;
            }
            sum -= nums[l++];
        }
    }
    if (bestLen > nums.size()) return {0, 0, 0};
    return {bestLen, bestL, bestR};
}

// [MEDIUM-1] O(N log N) Prefix Sum + Binary Search Alternative:
// Since `nums >= 0`, `pref` is monotonically non-decreasing. For each start `i`,
// binary search the smallest `j > i` with `pref[j] >= pref[i] + target`!
size_t minSubarrayAtLeastBinarySearch(const std::vector<int>& nums,
                                      long long target) {
    const size_t n = nums.size();
    std::vector<long long> pref(n + 1, 0);
    for (size_t i = 0; i < n; ++i) pref[i + 1] = pref[i] + nums[i];

    size_t best = n + 1;
    for (size_t i = 0; i < n; ++i) {
        auto it = std::lower_bound(pref.begin() + static_cast<std::ptrdiff_t>(i + 1),
                                   pref.end(), pref[i] + target);
        if (it != pref.end()) {
            size_t j = static_cast<size_t>(it - pref.begin());
            best = std::min(best, j - i);
        }
    }
    return (best <= n) ? best : 0;
}

// ============================================================================
// LEVEL 2 — PHASE 3: MINIMUM WINDOW SUBSTRING (LEETCODE 76, HARD)
// ============================================================================
// Find the shortest substring of `s` containing every character of `t`
// (including multiplicities) in O(|S| + |T|) time:
//   - `need[c]` = required count of ASCII char `c` in `t`.
//   - `requiredDistinct` = number of distinct chars with `need[c] > 0`.
//   - `have[c]` = count in current window `[l .. r]`.
//   - `formed` = how many distinct chars currently satisfy `have[c] == need[c]`.
//   - While `formed == requiredDistinct`: record best, shrink `l`!

std::string minWindowSubstring(const std::string& s, const std::string& t) {
    if (t.empty() || s.size() < t.size()) return "";

    std::array<int, 128> need{};
    int requiredDistinct = 0;
    for (unsigned char ch : t) {
        if (need[ch]++ == 0) ++requiredDistinct;
    }

    std::array<int, 128> have{};
    int formed = 0;
    size_t l = 0;
    size_t bestLen = s.size() + 1;
    size_t bestStart = 0;

    for (size_t r = 0; r < s.size(); ++r) {
        unsigned char rc = static_cast<unsigned char>(s[r]);
        if (++have[rc] == need[rc]) {
            ++formed;
        }
        while (formed == requiredDistinct && l <= r) {
            if (r - l + 1 < bestLen) {
                bestLen = r - l + 1;
                bestStart = l;
            }
            unsigned char lc = static_cast<unsigned char>(s[l++]);
            if (have[lc]-- == need[lc]) {
                --formed;
            }
        }
    }
    return (bestLen <= s.size()) ? s.substr(bestStart, bestLen) : "";
}

// ============================================================================
// LEVEL 2 — PHASE 4: SMALLEST WINDOW CONTAINING ALL DISTINCT ELEMENTS
// ============================================================================
// Given `nums`, find the length of the shortest subarray containing EVERY
// distinct value that appears anywhere in `nums`!

size_t smallestWindowAllDistinct(const std::vector<int>& nums) {
    if (nums.empty()) return 0;
    std::unordered_set<int> all(nums.begin(), nums.end());
    const size_t totalDistinct = all.size();

    std::unordered_map<int, int> freq;
    size_t l = 0;
    size_t best = nums.size() + 1;

    for (size_t r = 0; r < nums.size(); ++r) {
        ++freq[nums[r]];
        while (freq.size() == totalDistinct) {
            best = std::min(best, r - l + 1);
            int out = nums[l++];
            if (--freq[out] == 0) freq.erase(out);
        }
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 5: BALANCED STRING REPLACEMENT (OUTSIDE-WINDOW CONSTRAINT)
// ============================================================================
// Classic Inversion (LeetCode 1234):
//   Given a string of `'Q','W','E','R'` of length `N` (multiple of 4), find
//   the shortest substring `[l .. r]` to replace so each of the 4 characters
//   appears `N / 4` times!
//   Condition: A window `[l .. r]` can be replaced to balance the string iff
//   every character's count OUTSIDE `[l .. r]` is `<= N / 4`!

size_t minBalancedReplacement(const std::string& s) {
    const int n = static_cast<int>(s.size());
    assert(n % 4 == 0);
    const int limit = n / 4;

    auto idxOf = [](char c) -> size_t {
        if (c == 'Q') return 0;
        if (c == 'W') return 1;
        if (c == 'E') return 2;
        return 3;
    };

    std::array<int, 4> outside{};
    for (char c : s) ++outside[idxOf(c)];
    if (outside[0] <= limit && outside[1] <= limit &&
        outside[2] <= limit && outside[3] <= limit) {
        return 0; // Already balanced!
    }

    size_t l = 0;
    size_t best = static_cast<size_t>(n);
    for (size_t r = 0; r < s.size(); ++r) {
        --outside[idxOf(s[r])];
        while (l < s.size() && outside[0] <= limit && outside[1] <= limit &&
               outside[2] <= limit && outside[3] <= limit) {
            best = std::min(best, r - l + 1);
            ++outside[idxOf(s[l++])];
        }
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `minSubarrayAtLeast({2,3,1,2,4,3}, S=7)` ===\n";
    //   r=0..3 ([2,3,1,2]): sum=8 >= 7 -> len=4, shrink l=1 (sum=6)
    //   r=4 (4): sum=10 >= 7 -> len=4, shrink l=2 (sum=7 -> len=3), l=3 (sum=6)
    //   r=5 (3): sum=9  >= 7 -> len=3, shrink l=4 (sum=7 -> len=2 [4,3]), l=5 (sum=3)
    // Best span: length=2 at [4..5]
    auto span = minSubarrayAtLeast({2, 3, 1, 2, 4, 3}, 7);
    std::cout << "  Shortest len=" << span.length
              << " at [" << span.start << ".." << span.end << "]\n";

    std::cout << "\n=== Phase 6B: Traced `minWindowSubstring(\"ADOBECODEBANC\", \"ABC\")` ===\n";
    //   1st valid: "ADOBEC" (len 6)
    //   2nd valid: "CODEBA" (len 6)
    //   3rd valid: "BANC"   (len 4) <-- MIN!
    std::cout << "  Min window = \""
              << minWindowSubstring("ADOBECODEBANC", "ABC") << "\"\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    auto sp = minSubarrayAtLeast({2, 3, 1, 2, 4, 3}, 7);
    assert(sp.length == 2 && sp.start == 4 && sp.end == 5);
    assert(minSubarrayAtLeastBinarySearch({2, 3, 1, 2, 4, 3}, 7) == 2);
    assert(minSubarrayAtLeast({1, 1, 1}, 10).length == 0);

    // Phase 3 tests: Min Window Substring
    assert(minWindowSubstring("ADOBECODEBANC", "ABC") == "BANC");
    assert(minWindowSubstring("a", "aa") == "");
    assert(minWindowSubstring("a", "a") == "a");

    // Phase 4 tests: Smallest window with all distinct
    assert(smallestWindowAllDistinct({1, 2, 2, 3, 1, 3}) == 3); // [2, 3, 1] or [3, 1, 3]? wait: {1,2,3} len=3!
    assert(smallestWindowAllDistinct({7, 3, 7, 3, 1, 3, 4, 1}) == 5); // [7,3,1,3,4] -> wait {7,3,1,3,4} has 7,3,1,4 (len 5)

    // Phase 5 tests: Balanced string replacement
    assert(minBalancedReplacement("QWER") == 0);
    assert(minBalancedReplacement("QQWE") == 1);
    assert(minBalancedReplacement("QQQW") == 2);

    std::cout << "\n[PASS] All F08 shrink-while-valid assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
