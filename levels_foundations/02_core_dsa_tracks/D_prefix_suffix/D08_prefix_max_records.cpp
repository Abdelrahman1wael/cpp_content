// ============================================================================
// D08. Prefix Maximum — Record Highs, Stock Span, Max Chunks & Jump Reach
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> D Prefix & Suffix
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <stack>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Running Prefix Max, Record Breaks & Stock Span
//     Phase 1: Prefix Max Array & Strict Record-High Counting
//     Phase 2: Online Stock Span (Monotonic Decreasing Stack, O(1) Amortized)
//
//   LEVEL 2 — Prefix-Max Chunking, Greedy Reach & 2D Skyline Projection
//     Phase 3: Max Chunks To Make Sorted (Permuted O(1) Space & General O(N))
//     Phase 4: Jump Game Reachability & Minimum Jumps (Prefix-Max Reach)
//     Phase 5: 2D Grid Row/Col Max Projection (Keep Skyline Growth)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Record Highs / Stock Span / Chunks / Jump Game : O(N) time
//   - 2D Skyline Projection                          : O(R * C) time
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <stack>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: RECORD HIGHS & ONLINE STOCK SPAN
// ============================================================================

// [SIMPLE-1] Build `prefMax[i] = max(a[0 .. i])`.
std::vector<int> buildPrefixMax(const std::vector<int>& a) {
    if (a.empty()) return {};
    std::vector<int> pm(a.size());
    pm[0] = a[0];
    for (size_t i = 1; i < a.size(); ++i) {
        pm[i] = std::max(pm[i - 1], a[i]);
    }
    return pm;
}

// [SIMPLE-2] Count how many times a new strict personal-best high occurs.
int countRecordHighs(const std::vector<int>& scores) {
    if (scores.size() < 2) return 0;
    int best = scores[0];
    int breaks = 0;
    for (size_t i = 1; i < scores.size(); ++i) {
        if (scores[i] > best) {
            best = scores[i];
            ++breaks;
        }
    }
    return breaks;
}

// [MEDIUM-1] Online Stock Span (LeetCode 901):
// `next(price)` returns the number of consecutive days ending today where
// `price <= today's price`.
// Compresses dominated days into `(price, accumulatedSpan)` on a monotonic
// decreasing stack -> O(1) amortized per call!
class StockSpanner {
public:
    int next(int price) {
        int span = 1;
        while (!st_.empty() && st_.top().first <= price) {
            span += st_.top().second;
            st_.pop();
        }
        st_.emplace(price, span);
        return span;
    }

private:
    std::stack<std::pair<int, int>> st_; // (price, span)
};

// ============================================================================
// LEVEL 2 — PHASE 3: MAX CHUNKS TO MAKE SORTED (I & II)
// ============================================================================

// [MEDIUM-2] Max Chunks To Make Sorted I (LeetCode 769):
// Given a permutation of `[0 .. N - 1]`, split it into the maximum number of
// contiguous chunks such that sorting each chunk sorts the whole array!
// Insight: Chunk `[0 .. i]` can be closed iff `max(a[0 .. i]) == i`
//          (meaning it contains all values `0 .. i` and nothing larger!).
// Complexity: O(N) time, O(1) space.
int maxChunksPermuted(const std::vector<int>& perm) {
    int prefMax = 0;
    int chunks = 0;
    for (int i = 0; i < static_cast<int>(perm.size()); ++i) {
        prefMax = std::max(prefMax, perm[static_cast<size_t>(i)]);
        if (prefMax == i) {
            ++chunks;
        }
    }
    return chunks;
}

// [HARD-1] Max Chunks To Make Sorted II (LeetCode 768 — arbitrary duplicates):
// A cut between `i` and `i + 1` is valid iff `max(a[0..i]) <= min(a[i+1..n-1])`!
// Complexity: O(N) time, O(N) space.
int maxChunksGeneral(const std::vector<int>& a) {
    const size_t n = a.size();
    if (n == 0) return 0;

    std::vector<int> sufMin(n);
    sufMin[n - 1] = a[n - 1];
    for (size_t i = n - 1; i > 0; --i) {
        sufMin[i - 1] = std::min(a[i - 1], sufMin[i]);
    }

    int prefMax = a[0];
    int chunks = 1; // Whole array is always at least 1 chunk
    for (size_t i = 0; i + 1 < n; ++i) {
        prefMax = std::max(prefMax, a[i]);
        if (prefMax <= sufMin[i + 1]) {
            ++chunks;
        }
    }
    return chunks;
}

// ============================================================================
// LEVEL 2 — PHASE 4: JUMP GAME REACHABILITY & MIN JUMPS (PREFIX-MAX REACH)
// ============================================================================

// [MEDIUM-3] Jump Game I (LeetCode 55):
// `nums[i]` is max jump length from `i`. Track `maxReach = max(maxReach, i + nums[i])`.
// If `i > maxReach` at any point, index `i` is unreachable -> return false!
bool canReachEnd(const std::vector<int>& nums) {
    size_t maxReach = 0;
    for (size_t i = 0; i < nums.size(); ++i) {
        if (i > maxReach) return false;
        maxReach = std::max(maxReach, i + static_cast<size_t>(nums[i]));
        if (maxReach + 1 >= nums.size()) return true;
    }
    return true;
}

// [HARD-2] Jump Game II (LeetCode 45) — Minimum Jumps in O(N) Time, O(1) Space:
// Treated as BFS levels without a queue:
//   - `curEnd` is the boundary of the current jump level.
//   - `farthest` is the running prefix max of `i + nums[i]` within that level.
//   - When `i == curEnd` (before `n - 1`), take 1 jump and set `curEnd = farthest`!
int minJumpsToEnd(const std::vector<int>& nums) {
    if (nums.size() <= 1) return 0;
    int jumps = 0;
    size_t curEnd = 0;
    size_t farthest = 0;

    for (size_t i = 0; i + 1 < nums.size(); ++i) {
        farthest = std::max(farthest, i + static_cast<size_t>(nums[i]));
        if (i == curEnd) {
            ++jumps;
            curEnd = farthest;
            if (curEnd + 1 >= nums.size()) break;
        }
    }
    return jumps;
}

// ============================================================================
// LEVEL 2 — PHASE 5: 2D SKYLINE MAX PROJECTION (LEETCODE 807)
// ============================================================================
// Each cell `grid[r][c]` can be raised up to `min(rowMax[r], colMax[c])`
// without altering the maximum silhouette viewed from North/South/East/West!

long long maxIncreaseKeepingSkyline(const std::vector<std::vector<int>>& grid) {
    if (grid.empty() || grid[0].empty()) return 0;
    const size_t R = grid.size();
    const size_t C = grid[0].size();

    std::vector<int> rowMax(R, 0);
    std::vector<int> colMax(C, 0);
    for (size_t r = 0; r < R; ++r) {
        for (size_t c = 0; c < C; ++c) {
            rowMax[r] = std::max(rowMax[r], grid[r][c]);
            colMax[c] = std::max(colMax[c], grid[r][c]);
        }
    }

    long long added = 0;
    for (size_t r = 0; r < R; ++r) {
        for (size_t c = 0; c < C; ++c) {
            added += std::min(rowMax[r], colMax[c]) - grid[r][c];
        }
    }
    return added;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `maxChunksPermuted({1, 0, 2, 3, 4})` ===\n";
    //   i=0 (1): prefMax=1 != 0
    //   i=1 (0): prefMax=1 == 1 -> chunk #1 ([1, 0])
    //   i=2 (2): prefMax=2 == 2 -> chunk #2 ([2])
    //   i=3 (3): prefMax=3 == 3 -> chunk #3 ([3])
    //   i=4 (4): prefMax=4 == 4 -> chunk #4 ([4])
    // Total chunks = 4!
    std::cout << "  Max chunks = " << maxChunksPermuted({1, 0, 2, 3, 4}) << "\n";

    std::cout << "\n=== Phase 6B: Traced `minJumpsToEnd({2, 3, 1, 1, 4})` ===\n";
    //   i=0 (2): farthest=2, i==curEnd(0) -> jump #1, curEnd=2
    //   i=1 (3): farthest=max(2, 1+3)=4 >= 4 -> next jump reaches end!
    //   i=2 (1): i==curEnd(2) -> jump #2, curEnd=4 -> break!
    // Total jumps = 2!
    std::cout << "  Min jumps = " << minJumpsToEnd({2, 3, 1, 1, 4}) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    assert((buildPrefixMax({5, 8, 6, 9, 9, 10}) ==
            std::vector<int>{5, 8, 8, 9, 9, 10}));
    assert(countRecordHighs({5, 8, 6, 9, 9, 10}) == 3); // 8, 9, 10

    StockSpanner ss;
    assert(ss.next(100) == 1);
    assert(ss.next(80) == 1);
    assert(ss.next(60) == 1);
    assert(ss.next(70) == 2);
    assert(ss.next(60) == 1);
    assert(ss.next(75) == 4);
    assert(ss.next(85) == 6);

    // Phase 3 tests: Max Chunks
    assert(maxChunksPermuted({4, 3, 2, 1, 0}) == 1);
    assert(maxChunksPermuted({1, 0, 2, 3, 4}) == 4);
    assert(maxChunksGeneral({2, 1, 3, 4, 4}) == 4);
    assert(maxChunksGeneral({5, 4, 3, 2, 1}) == 1);

    // Phase 4 tests: Jump Game I & II
    assert(canReachEnd({2, 3, 1, 1, 4}));
    assert(!canReachEnd({3, 2, 1, 0, 4}));
    assert(minJumpsToEnd({2, 3, 1, 1, 4}) == 2);
    assert(minJumpsToEnd({2, 3, 0, 1, 4}) == 2);

    // Phase 5 tests: 2D Skyline
    assert(maxIncreaseKeepingSkyline({
        {3, 0, 8, 4},
        {2, 4, 5, 7},
        {9, 2, 6, 3},
        {0, 3, 1, 0}
    }) == 35);

    std::cout << "\n[PASS] All D08 prefix-max & greedy assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
