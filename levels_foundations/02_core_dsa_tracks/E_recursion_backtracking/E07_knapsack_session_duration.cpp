// ============================================================================
// E07. Knapsack Family — 0/1, Reconstruction, Unbounded, Bounded & Fractional
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> E Recursion & Backtracking
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — 0/1 Knapsack: Memoization, 2D/1D Tabulation & Item Reconstruction
//     Phase 1: Top-Down Memoization -> 2D Table -> 1D O(W) Space Optimization
//     Phase 2: Reconstructing the Exact Chosen Items from the 2D DP Table
//
//   LEVEL 2 — Unbounded, Binary-Split Bounded, 2-Constraint & Fractional
//     Phase 3: Unbounded Knapsack & Bounded Knapsack (Binary Splitting)
//     Phase 4: Two-Constraint Knapsack (`dp[cap1][cap2]`, Backward Nested)
//     Phase 5: Fractional Knapsack (Greedy Ratio) vs 0/1 Counterexample
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - 0/1 & Unbounded Knapsack : O(N * W) time, O(W) space (1D)
//   - Bounded Binary Split     : O(W * sum(log count_i)) time
//   - Fractional Knapsack      : O(N log N) time
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: TOP-DOWN MEMOIZATION -> 2D -> 1D 0/1 KNAPSACK
// ============================================================================

int knapMemoHelper(size_t idx, int remW, const std::vector<int>& wt,
                   const std::vector<int>& val,
                   std::vector<std::vector<int>>& dp) {
    if (idx == wt.size() || remW == 0) return 0;
    if (dp[idx][static_cast<size_t>(remW)] != -1) {
        return dp[idx][static_cast<size_t>(remW)];
    }
    int skip = knapMemoHelper(idx + 1, remW, wt, val, dp);
    int take = (wt[idx] <= remW)
                   ? val[idx] + knapMemoHelper(idx + 1, remW - wt[idx], wt, val, dp)
                   : 0;
    return dp[idx][static_cast<size_t>(remW)] = std::max(skip, take);
}

// [SIMPLE-1] Top-down memoized 0/1 Knapsack.
int knapsackMemo(const std::vector<int>& wt, const std::vector<int>& val, int W) {
    assert(wt.size() == val.size() && W >= 0);
    std::vector<std::vector<int>> dp(wt.size(),
                                     std::vector<int>(static_cast<size_t>(W) + 1, -1));
    return knapMemoHelper(0, W, wt, val, dp);
}

// [SIMPLE-2] Space-optimized 1D 0/1 Knapsack (O(W) space, backward loop!).
int knapsack1D(const std::vector<int>& wt, const std::vector<int>& val, int W) {
    assert(wt.size() == val.size() && W >= 0);
    std::vector<int> dp(static_cast<size_t>(W) + 1, 0);
    for (size_t i = 0; i < wt.size(); ++i) {
        for (int w = W; w >= wt[i]; --w) {
            dp[static_cast<size_t>(w)] = std::max(
                dp[static_cast<size_t>(w)],
                dp[static_cast<size_t>(w - wt[i])] + val[i]);
        }
    }
    return dp[static_cast<size_t>(W)];
}

// ============================================================================
// LEVEL 1 — PHASE 2: RECONSTRUCTING CHOSEN ITEMS (2D DP TRACEBACK)
// ============================================================================
// 1D DP forgets which items were picked. To recover the exact subset of items:
//   1. Build the full 2D table `dp[N + 1][W + 1]`.
//   2. Walk backward from `i = N, w = W`:
//        If `dp[i][w] != dp[i - 1][w]`, then item `i - 1` MUST have been taken!
//        Record `i - 1` and subtract `w -= wt[i - 1]`.

struct KnapsackPlan {
    int maxValue = 0;
    std::vector<size_t> chosenIndices;
};

KnapsackPlan knapsackWithReconstruction(const std::vector<int>& wt,
                                        const std::vector<int>& val, int W) {
    assert(wt.size() == val.size() && W >= 0);
    const size_t N = wt.size();
    std::vector<std::vector<int>> dp(
        N + 1, std::vector<int>(static_cast<size_t>(W) + 1, 0));

    for (size_t i = 1; i <= N; ++i) {
        for (int w = 0; w <= W; ++w) {
            dp[i][static_cast<size_t>(w)] = dp[i - 1][static_cast<size_t>(w)];
            if (wt[i - 1] <= w) {
                dp[i][static_cast<size_t>(w)] = std::max(
                    dp[i][static_cast<size_t>(w)],
                    dp[i - 1][static_cast<size_t>(w - wt[i - 1])] + val[i - 1]);
            }
        }
    }

    KnapsackPlan plan;
    plan.maxValue = dp[N][static_cast<size_t>(W)];
    int w = W;
    for (size_t i = N; i > 0 && w > 0; --i) {
        if (dp[i][static_cast<size_t>(w)] != dp[i - 1][static_cast<size_t>(w)]) {
            plan.chosenIndices.push_back(i - 1);
            w -= wt[i - 1];
        }
    }
    std::reverse(plan.chosenIndices.begin(), plan.chosenIndices.end());
    return plan;
}

// ============================================================================
// LEVEL 2 — PHASE 3: UNBOUNDED & BOUNDED (BINARY SPLITTING) KNAPSACK
// ============================================================================

// [MEDIUM-1] Unbounded Knapsack (each item usable infinitely many times):
// Forward inner loop `w = wt[i] .. W` allows reusing item `i`!
int unboundedKnapsack1D(const std::vector<int>& wt, const std::vector<int>& val,
                        int W) {
    assert(wt.size() == val.size() && W >= 0);
    std::vector<int> dp(static_cast<size_t>(W) + 1, 0);
    for (size_t i = 0; i < wt.size(); ++i) {
        for (int w = wt[i]; w <= W; ++w) {
            dp[static_cast<size_t>(w)] = std::max(
                dp[static_cast<size_t>(w)],
                dp[static_cast<size_t>(w - wt[i])] + val[i]);
        }
    }
    return dp[static_cast<size_t>(W)];
}

// [HARD-1] Bounded Knapsack via Binary Splitting:
// Suppose item `i` is available `count[i]` times. Instead of pushing `count[i]`
// identical copies (O(N * W * C)), split `count[i]` into powers of 2:
//   `1, 2, 4, ..., remainder` (any integer in `[0 .. count[i]]` is a subset sum
//   of these log2(count[i]) bundles!), then run standard 0/1 Knapsack!
int boundedKnapsackBinarySplit(const std::vector<int>& wt,
                               const std::vector<int>& val,
                               const std::vector<int>& counts, int W) {
    assert(wt.size() == val.size() && wt.size() == counts.size() && W >= 0);
    std::vector<int> bundleWt;
    std::vector<int> bundleVal;

    for (size_t i = 0; i < wt.size(); ++i) {
        int rem = counts[i];
        for (int k = 1; rem > 0; k *= 2) {
            int take = std::min(k, rem);
            bundleWt.push_back(wt[i] * take);
            bundleVal.push_back(val[i] * take);
            rem -= take;
        }
    }
    return knapsack1D(bundleWt, bundleVal, W);
}

// ============================================================================
// LEVEL 2 — PHASE 4: TWO-CONSTRAINT 0/1 KNAPSACK
// ============================================================================
// Example: Maximize value subject to BOTH `weight <= W1` AND `volume <= W2`.
// Iterate BOTH `c1` and `c2` backward so each item is used at most once!

int knapsackTwoConstraints(const std::vector<int>& w1,
                           const std::vector<int>& w2,
                           const std::vector<int>& val,
                           int cap1, int cap2) {
    assert(w1.size() == w2.size() && w1.size() == val.size());
    std::vector<std::vector<int>> dp(
        static_cast<size_t>(cap1) + 1,
        std::vector<int>(static_cast<size_t>(cap2) + 1, 0));

    for (size_t i = 0; i < val.size(); ++i) {
        for (int c1 = cap1; c1 >= w1[i]; --c1) {
            for (int c2 = cap2; c2 >= w2[i]; --c2) {
                dp[static_cast<size_t>(c1)][static_cast<size_t>(c2)] = std::max(
                    dp[static_cast<size_t>(c1)][static_cast<size_t>(c2)],
                    dp[static_cast<size_t>(c1 - w1[i])][static_cast<size_t>(c2 - w2[i])] +
                        val[i]);
            }
        }
    }
    return dp[static_cast<size_t>(cap1)][static_cast<size_t>(cap2)];
}

// ============================================================================
// LEVEL 2 — PHASE 5: FRACTIONAL KNAPSACK (GREEDY) VS 0/1 COUNTEREXAMPLE
// ============================================================================
// When items CAN be cut into fractions, greedy by `value / weight` is optimal!
// Counterexample showing why greedy FAILS for 0/1 indivisible items:
//   W = 30, items: (w=10, v=60 [ratio 6]), (w=20, v=100 [ratio 5]), (w=30, v=120 [ratio 4])
//   Here 10+20=30 gives 160 in BOTH fractional and 0/1.
//   Now take W = 50, items: (w=10, v=60), (w=20, v=100), (w=30, v=120):
//     0/1 picks (20 + 30) = 220! Greedy picks 10 + 20 + (2/3 of 30) = 240 (fractional),
//     but for 0/1, greedy gets stuck at 10 + 20 = 160 < 220!

double fractionalKnapsack(const std::vector<int>& wt,
                          const std::vector<int>& val, int W) {
    assert(wt.size() == val.size() && W >= 0);
    struct Item {
        int w;
        int v;
    };
    std::vector<Item> items;
    items.reserve(wt.size());
    for (size_t i = 0; i < wt.size(); ++i) {
        if (wt[i] > 0) items.push_back({wt[i], val[i]});
    }
    std::sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return static_cast<long long>(a.v) * b.w >
               static_cast<long long>(b.v) * a.w; // Exact ratio compare!
    });

    double totalVal = 0.0;
    int rem = W;
    for (const auto& it : items) {
        if (rem == 0) break;
        if (it.w <= rem) {
            totalVal += it.v;
            rem -= it.w;
        } else {
            totalVal += static_cast<double>(it.v) *
                        (static_cast<double>(rem) / static_cast<double>(it.w));
            rem = 0;
        }
    }
    return totalVal;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced 0/1 Reconstruction (W=30) ===\n";
    // wt={10, 20, 30}, val={60, 100, 120}, W=30:
    //   1D/2D DP chooses indices {0, 1} -> weight 10+20=30, value 60+100=160!
    auto plan = knapsackWithReconstruction({10, 20, 30}, {60, 100, 120}, 30);
    std::cout << "  Max value=" << plan.maxValue << ", chosen indices: ";
    for (size_t idx : plan.chosenIndices) std::cout << idx << " ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Greedy vs 0/1 Counterexample (W=50) ===\n";
    std::cout << "  0/1 DP=" << knapsack1D({10, 20, 30}, {60, 100, 120}, 50)
              << ", Fractional Greedy="
              << fractionalKnapsack({10, 20, 30}, {60, 100, 120}, 50) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    assert(knapsackMemo({10, 20, 30}, {60, 100, 120}, 30) == 160);
    assert(knapsack1D({10, 20, 30}, {60, 100, 120}, 30) == 160);
    auto plan = knapsackWithReconstruction({10, 20, 30}, {60, 100, 120}, 30);
    assert(plan.maxValue == 160 &&
           (plan.chosenIndices == std::vector<size_t>{0, 1}));

    // Phase 3 tests: Unbounded & Bounded Binary Split
    assert(unboundedKnapsack1D({10, 20, 30}, {60, 100, 120}, 30) == 180); // 3x item 0
    assert(boundedKnapsackBinarySplit({10, 20}, {60, 100}, {2, 1}, 30) == 160);
    assert(boundedKnapsackBinarySplit({10, 20}, {60, 100}, {3, 1}, 30) == 180);

    // Phase 4 tests: Two-constraint knapsack
    assert(knapsackTwoConstraints({2, 3, 4}, {3, 2, 5}, {10, 12, 18}, 5, 5) == 22);

    // Phase 5 tests: Fractional vs 0/1
    assert(knapsack1D({10, 20, 30}, {60, 100, 120}, 50) == 220);
    assert(fractionalKnapsack({10, 20, 30}, {60, 100, 120}, 50) == 240.0);

    std::cout << "\n[PASS] All E07 knapsack assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
