// ============================================================================
// D07. Prefix Minimum — Monotonic Extremes, Max-Width Ramp & O(1) Sparse Table
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> D Prefix & Suffix
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <functional>, <iostream>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Prefix Min/Max Construction & Single-Pass Gain
//     Phase 1: Prefix Min/Max Arrays & Record-Breaking Lows
//     Phase 2: Maximum Forward Gain `a[j] - a[i]` (i < j) in O(N), O(1) Space
//
//   LEVEL 2 — Monotonic Binary Search, Sightseeing Pair & O(1) Sparse Table
//     Phase 3: Binary Search on Monotonic `prefMin` & Max-Width Ramp (O(N))
//     Phase 4: Best Sightseeing Pair `(v[i] + i) + (v[j] - j)` via Prefix Max
//     Phase 5: Sparse Table for True O(1) Static Range Minimum Queries (RMQ)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Prefix Min / Max-Gain / Ramp / Sightseeing : O(N) time
//   - Sparse Table RMQ                           : O(N log N) build, O(1) query
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <limits>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: PREFIX MIN/MAX & FORWARD GAIN (SIMPLE -> MEDIUM)
// ============================================================================

// [SIMPLE-1] Build `prefMin[i] = min(a[0 .. i])`.
// Property: `prefMin` is ALWAYS monotonically non-increasing!
std::vector<int> buildPrefixMin(const std::vector<int>& a) {
    if (a.empty()) return {};
    std::vector<int> prefMin(a.size());
    prefMin[0] = a[0];
    for (size_t i = 1; i < a.size(); ++i) {
        prefMin[i] = std::min(prefMin[i - 1], a[i]);
    }
    return prefMin;
}

// [SIMPLE-2] Count how many elements strictly break the previous running minimum
// (excluding index 0).
int countNewRecordLows(const std::vector<int>& a) {
    if (a.size() < 2) return 0;
    int curMin = a[0];
    int breaks = 0;
    for (size_t i = 1; i < a.size(); ++i) {
        if (a[i] < curMin) {
            curMin = a[i];
            ++breaks;
        }
    }
    return breaks;
}

// [MEDIUM-1] Maximum Forward Gain `a[j] - a[i]` with `i < j` (or -1 if none > 0):
// Maintains running `prefMin` in O(1) space.
int maxForwardGain(const std::vector<int>& a) {
    if (a.size() < 2) return -1;
    int minSoFar = a[0];
    int bestDiff = -1;
    for (size_t j = 1; j < a.size(); ++j) {
        if (a[j] > minSoFar) {
            bestDiff = std::max(bestDiff, a[j] - minSoFar);
        } else {
            minSoFar = a[j];
        }
    }
    return bestDiff;
}

// ============================================================================
// LEVEL 2 — PHASE 3: BINARY SEARCH ON PREFMIN & MAX-WIDTH RAMP
// ============================================================================

// [MEDIUM-2] Earliest index `i` where `min(a[0..i]) <= target` in O(log N):
// Since `prefMin` is non-increasing, `std::lower_bound` with `std::greater<int>`
// finds the first position `<= target`!
int firstIndexAtMost(const std::vector<int>& prefMin, int target) {
    auto it = std::lower_bound(prefMin.begin(), prefMin.end(), target,
                               std::greater<int>{});
    if (it == prefMin.end()) return -1;
    return static_cast<int>(it - prefMin.begin());
}

// [HARD-1] Maximum Width Ramp (LeetCode 962) in O(N) time:
// Find maximum `j - i` (`i < j`) such that `a[i] <= a[j]`.
// Technique:
//   1. Collect strictly decreasing candidate start indices `i` (if `a[i] >= a[last]`,
//      `last` is strictly earlier AND smaller, so `i` can never be optimal!).
//   2. Scan `j` from `N - 1` down to `0`; while `!st.empty() && a[st.back()] <= a[j]`,
//      update `best = max(best, j - st.back())` and pop `st`!
size_t maxWidthRamp(const std::vector<int>& a) {
    if (a.size() < 2) return 0;
    std::vector<size_t> decStack;
    for (size_t i = 0; i < a.size(); ++i) {
        if (decStack.empty() || a[i] < a[decStack.back()]) {
            decStack.push_back(i);
        }
    }

    size_t best = 0;
    for (size_t j = a.size(); j > 0; --j) {
        size_t r = j - 1;
        while (!decStack.empty() && a[decStack.back()] <= a[r]) {
            best = std::max(best, r - decStack.back());
            decStack.pop_back();
        }
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 4: BEST SIGHTSEEING PAIR VIA PREFIX MAX
// ============================================================================
// Maximize `(values[i] + i) + (values[j] - j)` over all `0 <= i < j < N`:
// Because the `i`-term and `j`-term decouple completely, track
// `bestLeft = max_{i < j}(values[i] + i)` in O(1) space! (LeetCode 1014.)

int maxSightseeingPairScore(const std::vector<int>& values) {
    assert(values.size() >= 2);
    int bestLeft = values[0] + 0;
    int bestPair = std::numeric_limits<int>::min();

    for (size_t j = 1; j < values.size(); ++j) {
        int jj = static_cast<int>(j);
        bestPair = std::max(bestPair, bestLeft + values[j] - jj);
        bestLeft = std::max(bestLeft, values[j] + jj);
    }
    return bestPair;
}

// ============================================================================
// LEVEL 2 — PHASE 5: SPARSE TABLE FOR TRUE O(1) STATIC RANGE MIN (RMQ)
// ============================================================================
// Prefix min only answers `[0 .. i]`. To answer ARBITRARY `[L .. R]` in O(1)
// on a static array, build a Sparse Table:
//   - `st[k][i] = min` of subarray starting at `i` of length `2^k`.
//   - Query `[L .. R]` of length `len = R - L + 1`:
//     Let `k = floor(log2(len))`. Then `[L .. L + 2^k - 1]` and
//     `[R - 2^k + 1 .. R]` overlap and cover `[L .. R]` completely!
//     Because `min(x, x) == x` (idempotent), taking the min of those two
//     precomputed blocks gives the exact answer in O(1)!

class SparseTableMin {
public:
    explicit SparseTableMin(const std::vector<int>& a) : n_(a.size()) {
        if (n_ == 0) return;
        lg_.assign(n_ + 1, 0);
        for (size_t i = 2; i <= n_; ++i) {
            lg_[i] = lg_[i / 2] + 1;
        }
        const size_t K = static_cast<size_t>(lg_[n_]) + 1;
        st_.assign(K, std::vector<int>(n_));
        st_[0] = a;

        for (size_t k = 1; k < K; ++k) {
            size_t half = size_t{1} << (k - 1);
            size_t span = size_t{1} << k;
            for (size_t i = 0; i + span <= n_; ++i) {
                st_[k][i] = std::min(st_[k - 1][i], st_[k - 1][i + half]);
            }
        }
    }

    int queryMin(size_t l, size_t r) const {
        assert(l <= r && r < n_);
        size_t len = r - l + 1;
        size_t k = static_cast<size_t>(lg_[len]);
        return std::min(st_[k][l], st_[k][r + 1 - (size_t{1} << k)]);
    }

private:
    size_t n_ = 0;
    std::vector<int> lg_;
    std::vector<std::vector<int>> st_;
};

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced Prefix Min & Record Lows ===\n";
    // Input: {8, 6, 9, 4, 7}
    //   prefMin = {8, 6, 6, 4, 4} (strict drops at 6 and 4 -> 2 record lows)
    auto pm = buildPrefixMin({8, 6, 9, 4, 7});
    std::cout << "  prefMin: ";
    for (int x : pm) std::cout << x << " ";
    std::cout << "| record lows=" << countNewRecordLows({8, 6, 9, 4, 7}) << "\n";

    std::cout << "\n=== Phase 6B: Traced SparseTableMin ===\n";
    // Array: {9, 4, 7, 2, 8, 5}
    // Query [1..4] (values {4, 7, 2, 8}, len=4, k=2):
    //   min(st[2][1], st[2][1]) = 2!
    // Query [0..2] (values {9, 4, 7}, len=3, k=1):
    //   min(st[1][0], st[1][1]) = min(min(9,4), min(4,7)) = min(4, 4) = 4!
    SparseTableMin rmq({9, 4, 7, 2, 8, 5});
    std::cout << "  RMQ[1..4]=" << rmq.queryMin(1, 4)
              << ", RMQ[0..2]=" << rmq.queryMin(0, 2) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    auto pm = buildPrefixMin({8, 6, 9, 4, 7});
    assert((pm == std::vector<int>{8, 6, 6, 4, 4}));
    assert(countNewRecordLows({8, 6, 9, 4, 7}) == 2);
    assert(maxForwardGain({7, 1, 5, 4}) == 4);
    assert(maxForwardGain({9, 4, 3, 2}) == -1);

    // Phase 3 tests: Binary search on prefMin & Max-Width Ramp
    assert(firstIndexAtMost(pm, 6) == 1);
    assert(firstIndexAtMost(pm, 5) == 3);
    assert(firstIndexAtMost(pm, 2) == -1);
    assert(maxWidthRamp({6, 0, 8, 2, 1, 5}) == 4); // (1..5): 0 <= 5 -> width 4
    assert(maxWidthRamp({9, 8, 1, 0, 1, 9, 4, 0, 4, 1}) == 7);

    // Phase 4 tests: Sightseeing pair
    assert(maxSightseeingPairScore({8, 1, 5, 2, 6}) == 11); // 8+0 + 5-2 = 11

    // Phase 5 tests: SparseTableMin
    SparseTableMin rmq({9, 4, 7, 2, 8, 5});
    assert(rmq.queryMin(0, 5) == 2);
    assert(rmq.queryMin(0, 2) == 4);
    assert(rmq.queryMin(4, 5) == 5);
    assert(rmq.queryMin(3, 3) == 2);

    std::cout << "\n[PASS] All D07 prefix-min & RMQ assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
