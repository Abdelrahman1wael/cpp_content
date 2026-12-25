// ============================================================================
// F01. Two Pointers (Sorted) — Pairs, Counting, 3-Sum, Triangles & Water Area
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> F Two Pointer & Sliding Window
// Standard: C++17 (<algorithm>, <cassert>, <cmath>, <cstddef>, <iostream>, <limits>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Opposite-Direction Two Pointers (Exact, Counting & Closest)
//     Phase 1: Exact Pair Sum & All Unique Pairs (Duplicate Skipping)
//     Phase 2: Count Pairs <= Budget (`count += r - l`) & Closest Pair
//
//   LEVEL 2 — 3-Sum, Triangles, Container With Most Water & Sorted Squares
//     Phase 3: 3-Sum Unique Triplets & 3-Sum Closest (O(N^2))
//     Phase 4: Valid Triangle Count (`a[i] + a[j] > a[k]` in O(N^2))
//     Phase 5: Container With Most Water & Sorted Squares of Negatives (O(N))
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Two-Sum / Counting / Closest / Water / Squares : O(N) on sorted input, O(1) space
//   - 3-Sum / 3-Sum Closest / Valid Triangles        : O(N^2) time
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: EXACT PAIR, UNIQUE PAIRS, COUNTING & CLOSEST
// ============================================================================
// Invariant on a sorted array `a`:
//   - If `a[l] + a[r] < target`: `a[l]` paired with ANY index `<= r` is too
//     small, so we can safely discard `l` (`++l`).
//   - If `a[l] + a[r] > target`: `a[r]` paired with ANY index `>= l` is too
//     large, so we can safely discard `r` (`--r`).

// [SIMPLE-1] Find any pair `(a[l], a[r])` summing to `target`.
bool hasExactPair(const std::vector<int>& sorted, int target,
                  std::pair<int, int>& out) {
    int l = 0;
    int r = static_cast<int>(sorted.size()) - 1;
    while (l < r) {
        long long s = static_cast<long long>(sorted[static_cast<size_t>(l)]) +
                      sorted[static_cast<size_t>(r)];
        if (s == target) {
            out = {sorted[static_cast<size_t>(l)], sorted[static_cast<size_t>(r)]};
            return true;
        }
        if (s < target) ++l;
        else --r;
    }
    return false;
}

// [MEDIUM-1] Find ALL unique value pairs `(x, y)` summing to `target`.
std::vector<std::pair<int, int>> allUniquePairsWithSum(
    const std::vector<int>& sorted, int target) {
    std::vector<std::pair<int, int>> pairs;
    int l = 0;
    int r = static_cast<int>(sorted.size()) - 1;

    while (l < r) {
        long long s = static_cast<long long>(sorted[static_cast<size_t>(l)]) +
                      sorted[static_cast<size_t>(r)];
        if (s == target) {
            int lv = sorted[static_cast<size_t>(l)];
            int rv = sorted[static_cast<size_t>(r)];
            pairs.emplace_back(lv, rv);
            while (l < r && sorted[static_cast<size_t>(l)] == lv) ++l;
            while (l < r && sorted[static_cast<size_t>(r)] == rv) --r;
        } else if (s < target) {
            ++l;
        } else {
            --r;
        }
    }
    return pairs;
}

// [MEDIUM-2] Count all pairs `(i, j)` (`i < j`) with `a[i] + a[j] <= budget`:
// If `a[l] + a[r] <= budget`, then `a[l]` forms a valid pair with EVERY index
// in `[l + 1 .. r]` (`r - l` pairs!), so add `r - l` and advance `++l`.
long long countPairsWithinBudget(const std::vector<int>& sorted, int budget) {
    long long count = 0;
    int l = 0;
    int r = static_cast<int>(sorted.size()) - 1;
    while (l < r) {
        if (static_cast<long long>(sorted[static_cast<size_t>(l)]) +
                sorted[static_cast<size_t>(r)] <= budget) {
            count += (r - l);
            ++l;
        } else {
            --r;
        }
    }
    return count;
}

// [MEDIUM-3] Find pair with sum closest to `target`.
std::pair<int, int> closestPairToTarget(const std::vector<int>& sorted,
                                        int target) {
    assert(sorted.size() >= 2);
    int l = 0;
    int r = static_cast<int>(sorted.size()) - 1;
    long long bestDiff = std::numeric_limits<long long>::max();
    std::pair<int, int> bestPair = {sorted[0], sorted.back()};

    while (l < r) {
        long long sum = static_cast<long long>(sorted[static_cast<size_t>(l)]) +
                        sorted[static_cast<size_t>(r)];
        long long diff = std::abs(sum - target);
        if (diff < bestDiff) {
            bestDiff = diff;
            bestPair = {sorted[static_cast<size_t>(l)],
                        sorted[static_cast<size_t>(r)]};
        }
        if (sum == target) break;
        if (sum < target) ++l;
        else --r;
    }
    return bestPair;
}

// ============================================================================
// LEVEL 2 — PHASE 3: 3-SUM & 3-SUM CLOSEST (O(N^2))
// ============================================================================

// [HARD-1] 3-Sum (LeetCode 15) — All unique triplets summing to 0:
std::vector<std::vector<int>> threeSumZero(std::vector<int> nums) {
    std::sort(nums.begin(), nums.end());
    std::vector<std::vector<int>> res;
    const int n = static_cast<int>(nums.size());

    for (int i = 0; i + 2 < n; ++i) {
        if (nums[static_cast<size_t>(i)] > 0) break; // Sorted pruning!
        if (i > 0 && nums[static_cast<size_t>(i)] == nums[static_cast<size_t>(i - 1)]) {
            continue; // Skip duplicate first element
        }
        int l = i + 1;
        int r = n - 1;
        while (l < r) {
            long long sum =
                static_cast<long long>(nums[static_cast<size_t>(i)]) +
                nums[static_cast<size_t>(l)] +
                nums[static_cast<size_t>(r)];
            if (sum == 0) {
                int lv = nums[static_cast<size_t>(l)];
                int rv = nums[static_cast<size_t>(r)];
                res.push_back({nums[static_cast<size_t>(i)], lv, rv});
                while (l < r && nums[static_cast<size_t>(l)] == lv) ++l;
                while (l < r && nums[static_cast<size_t>(r)] == rv) --r;
            } else if (sum < 0) {
                ++l;
            } else {
                --r;
            }
        }
    }
    return res;
}

// ============================================================================
// LEVEL 2 — PHASE 4: VALID TRIANGLE COUNT (O(N^2))
// ============================================================================
// A triplet `(a <= b <= c)` forms a valid triangle iff `a + b > c`.
// Sort `nums`, fix largest side `k` from `N - 1` down to `2`, and run two
// pointers `i = 0, j = k - 1`:
//   If `nums[i] + nums[j] > nums[k]`: ALL `i' in [i .. j - 1]` also satisfy it!
//   So `count += (j - i)` and `--j`; else `++i`.

long long countValidTriangles(std::vector<int> nums) {
    if (nums.size() < 3) return 0;
    std::sort(nums.begin(), nums.end());
    long long count = 0;

    for (size_t k = nums.size() - 1; k >= 2; --k) {
        size_t i = 0;
        size_t j = k - 1;
        while (i < j) {
            if (static_cast<long long>(nums[i]) + nums[j] > nums[k]) {
                count += static_cast<long long>(j - i);
                --j;
            } else {
                ++i;
            }
        }
    }
    return count;
}

// ============================================================================
// LEVEL 2 — PHASE 5: CONTAINER WITH MOST WATER & SORTED SQUARES
// ============================================================================

// [HARD-2] Container With Most Water (LeetCode 11) in O(N) time, O(1) space:
// Area = `min(h[l], h[r]) * (r - l)`.
// Always move the SHORTER bar inward: moving the taller bar can never increase
// `min(h[l], h[r])` while strictly decreasing width `(r - l)`!
long long maxWaterArea(const std::vector<int>& height) {
    if (height.size() < 2) return 0;
    size_t l = 0;
    size_t r = height.size() - 1;
    long long best = 0;

    while (l < r) {
        long long h = std::min(height[l], height[r]);
        best = std::max(best, h * static_cast<long long>(r - l));
        if (height[l] < height[r]) ++l;
        else --r;
    }
    return best;
}

// [SIMPLE-2] Squares of a Sorted Array (handles negatives in O(N)):
// Largest squares sit at the two ends (`l` and `r`), so fill `out` backward!
std::vector<long long> sortedSquares(const std::vector<int>& sorted) {
    const size_t n = sorted.size();
    std::vector<long long> out(n);
    size_t l = 0;
    size_t r = n;
    size_t write = n;

    while (l < r) {
        long long lv = static_cast<long long>(sorted[l]) * sorted[l];
        long long rv = static_cast<long long>(sorted[r - 1]) * sorted[r - 1];
        if (lv >= rv) {
            out[--write] = lv;
            ++l;
        } else {
            out[--write] = rv;
            --r;
        }
    }
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `countPairsWithinBudget({12,18,25,30,42}, 50)` ===\n";
    //   l=0(12), r=4(42): 12+42=54 > 50 -> --r (r=3)
    //   l=0(12), r=3(30): 12+30=42 <= 50 -> count += 3 (pairs (12,18),(12,25),(12,30)), ++l (l=1)
    //   l=1(18), r=3(30): 18+30=48 <= 50 -> count += 2 (pairs (18,25),(18,30)), ++l (l=2)
    //   l=2(25), r=3(30): 25+30=55 > 50  -> --r (r=2 == l, stop!)
    // Total = 5 pairs!
    std::cout << "  Pairs <= 50 = "
              << countPairsWithinBudget({12, 18, 25, 30, 42}, 50) << "\n";

    std::cout << "\n=== Phase 6B: Traced `maxWaterArea({1,8,6,2,5,4,8,3,7})` ===\n";
    std::cout << "  Max water area = "
              << maxWaterArea({1, 8, 6, 2, 5, 4, 8, 3, 7}) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    std::vector<int> scores = {12, 18, 25, 30, 42};
    std::pair<int, int> exact;
    assert(hasExactPair(scores, 48, exact) && exact.first == 18 && exact.second == 30);
    assert(!hasExactPair(scores, 999, exact));
    assert(allUniquePairsWithSum({1, 1, 2, 2, 3, 3}, 4).size() == 2); // (1,3), (2,2)
    assert(countPairsWithinBudget(scores, 50) == 5);
    assert((closestPairToTarget(scores, 53) == std::pair<int, int>{12, 42})); // 54

    // Phase 3 tests: 3-Sum
    auto t3 = threeSumZero({-1, 0, 1, 2, -1, -4});
    assert(t3.size() == 2); // [-1,-1,2], [-1,0,1]

    // Phase 4 tests: Triangles
    assert(countValidTriangles({2, 2, 3, 4}) == 3);
    assert(countValidTriangles({4, 2, 3, 4}) == 4);

    // Phase 5 tests: Water Area & Sorted Squares
    assert(maxWaterArea({1, 8, 6, 2, 5, 4, 8, 3, 7}) == 49);
    assert((sortedSquares({-4, -1, 0, 3, 10}) ==
            std::vector<long long>{0, 1, 9, 16, 100}));

    std::cout << "\n[PASS] All F01 opposite-two-pointer assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
