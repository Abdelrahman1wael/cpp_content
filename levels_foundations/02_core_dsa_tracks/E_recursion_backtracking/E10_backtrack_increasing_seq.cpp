// ============================================================================
// E10. Combinatorial Backtracking — Combinations, Permutations & Partitions
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> E Recursion & Backtracking
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <string>, <unordered_set>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Combinations C(N, K) with Pruning & Power-Set Subsets
//     Phase 1: Combinations [1..N] of Size K + Remaining-Count Pruning
//     Phase 2: All Subsets (2^N) & Unique Subsets with Duplicate Skipping
//
//   LEVEL 2 — Permutations, Non-Decreasing Subsequences & Palindrome Cuts
//     Phase 3: Permutations & Unique Permutations (`!used[i-1]` Rule)
//     Phase 4: Non-Decreasing Subsequences on Unsorted Input (Local Set)
//     Phase 5: Palindrome Partitioning & Well-Formed Parentheses Generation
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Combinations   : O(C(N, K) * K)
//   - Permutations   : O(N! * N)
//   - Subsets        : O(2^N * N)
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: COMBINATIONS (PRUNED) & SUBSETS
// ============================================================================

// [SIMPLE-1] Generate all combinations of `k` numbers from `[1..n]` in
// increasing order.
// PRUNING OPTIMIZATION:
//   If we still need `need = k - cur.size()` elements, the largest valid
//   starting `i` is `n - need + 1`. Anything larger leaves too few elements!
void combineHelper(int start, int n, size_t k, std::vector<int>& cur,
                   std::vector<std::vector<int>>& out) {
    if (cur.size() == k) {
        out.push_back(cur);
        return;
    }
    int need = static_cast<int>(k - cur.size());
    int maxStart = n - need + 1;
    for (int i = start; i <= maxStart; ++i) {
        cur.push_back(i);
        combineHelper(i + 1, n, k, cur, out);
        cur.pop_back();
    }
}

std::vector<std::vector<int>> generateCombinations(int n, size_t k) {
    std::vector<std::vector<int>> out;
    if (k == 0) {
        out.emplace_back();
        return out;
    }
    if (n <= 0 || k > static_cast<size_t>(n)) return out;
    std::vector<int> cur;
    cur.reserve(k);
    combineHelper(1, n, k, cur, out);
    return out;
}

// [MEDIUM-1] All unique subsets of `nums` (may contain duplicates).
void uniqueSubsetsHelper(const std::vector<int>& nums, size_t start,
                         std::vector<int>& cur,
                         std::vector<std::vector<int>>& out) {
    out.push_back(cur);
    for (size_t i = start; i < nums.size(); ++i) {
        if (i > start && nums[i] == nums[i - 1]) continue;
        cur.push_back(nums[i]);
        uniqueSubsetsHelper(nums, i + 1, cur, out);
        cur.pop_back();
    }
}

std::vector<std::vector<int>> generateUniqueSubsets(std::vector<int> nums) {
    std::sort(nums.begin(), nums.end());
    std::vector<std::vector<int>> out;
    std::vector<int> cur;
    uniqueSubsetsHelper(nums, 0, cur, out);
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 3: PERMUTATIONS & UNIQUE PERMUTATIONS
// ============================================================================
// When generating unique permutations of a sorted array with duplicates (e.g. `[1, 1, 2]`):
//   Skip `nums[i]` if `i > 0 && nums[i] == nums[i - 1] && !used[i - 1]`.
//   Why `!used[i - 1]`? It forces identical values to be picked in fixed
//   left-to-right order (`first 1` before `second 1`), preventing duplicate trees!

void uniquePermHelper(const std::vector<int>& nums, std::vector<bool>& used,
                      std::vector<int>& cur,
                      std::vector<std::vector<int>>& out) {
    if (cur.size() == nums.size()) {
        out.push_back(cur);
        return;
    }
    for (size_t i = 0; i < nums.size(); ++i) {
        if (used[i]) continue;
        if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1]) continue;
        used[i] = true;
        cur.push_back(nums[i]);
        uniquePermHelper(nums, used, cur, out);
        cur.pop_back();
        used[i] = false;
    }
}

std::vector<std::vector<int>> generateUniquePermutations(std::vector<int> nums) {
    std::sort(nums.begin(), nums.end());
    std::vector<std::vector<int>> out;
    std::vector<int> cur;
    std::vector<bool> used(nums.size(), false);
    uniquePermHelper(nums, used, cur, out);
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 4: NON-DECREASING SUBSEQUENCES (UNSORTED INPUT!)
// ============================================================================
// Classic Problem (LeetCode 491):
//   Given an UNSORTED array `nums` (cannot sort because subsequence order must
//   be preserved!), find all unique non-decreasing subsequences of length >= 2.
//   Deduplication trick: maintain a local `std::unordered_set<int> usedAtDepth`
//   inside each recursion frame so the same value isn't chosen twice at the
//   same position!

void nonDecHelper(const std::vector<int>& nums, size_t start,
                  std::vector<int>& cur, std::vector<std::vector<int>>& out) {
    if (cur.size() >= 2) {
        out.push_back(cur);
    }
    std::unordered_set<int> usedAtDepth;
    for (size_t i = start; i < nums.size(); ++i) {
        if (!cur.empty() && nums[i] < cur.back()) continue;
        if (!usedAtDepth.insert(nums[i]).second) continue; // Dedup at this level
        cur.push_back(nums[i]);
        nonDecHelper(nums, i + 1, cur, out);
        cur.pop_back();
    }
}

std::vector<std::vector<int>> findNonDecreasingSubsequences(
    const std::vector<int>& nums) {
    std::vector<std::vector<int>> out;
    std::vector<int> cur;
    nonDecHelper(nums, 0, cur, out);
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 5: PALINDROME PARTITIONING & VALID PARENTHESES
// ============================================================================

// [HARD-1] Partition `s` into all lists of palindromic substrings (LeetCode 131):
bool isPalRange(const std::string& s, size_t l, size_t r) {
    while (l < r) {
        if (s[l++] != s[r--]) return false;
    }
    return true;
}

void palPartHelper(const std::string& s, size_t start,
                   std::vector<std::string>& cur,
                   std::vector<std::vector<std::string>>& out) {
    if (start == s.size()) {
        out.push_back(cur);
        return;
    }
    for (size_t end = start; end < s.size(); ++end) {
        if (isPalRange(s, start, end)) {
            cur.push_back(s.substr(start, end - start + 1));
            palPartHelper(s, end + 1, cur, out);
            cur.pop_back();
        }
    }
}

std::vector<std::vector<std::string>> partitionPalindromes(const std::string& s) {
    std::vector<std::vector<std::string>> out;
    std::vector<std::string> cur;
    palPartHelper(s, 0, cur, out);
    return out;
}

// [MEDIUM-2] Generate all well-formed parentheses strings of `n` pairs:
//   - Can append `'('` whenever `open < n`.
//   - Can append `')'` whenever `close < open`.
void genParenHelper(int n, int open, int close, std::string& cur,
                    std::vector<std::string>& out) {
    if (static_cast<int>(cur.size()) == 2 * n) {
        out.push_back(cur);
        return;
    }
    if (open < n) {
        cur.push_back('(');
        genParenHelper(n, open + 1, close, cur, out);
        cur.pop_back();
    }
    if (close < open) {
        cur.push_back(')');
        genParenHelper(n, open, close + 1, cur, out);
        cur.pop_back();
    }
}

std::vector<std::string> generateParentheses(int n) {
    std::vector<std::string> out;
    std::string cur;
    genParenHelper(n, 0, 0, cur, out);
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `generateCombinations(4, 2)` ===\n";
    //   i=1: [1, 2], [1, 3], [1, 4]
    //   i=2: [2, 3], [2, 4]
    //   i=3: [3, 4]
    //   i=4: pruned! (need=2 -> maxStart = 4 - 2 + 1 = 3)
    auto combs = generateCombinations(4, 2);
    std::cout << "  C(4, 2) = " << combs.size() << " combinations: ";
    for (const auto& c : combs) {
        std::cout << "[" << c[0] << "," << c[1] << "] ";
    }
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced `generateParentheses(3)` ===\n";
    auto parens = generateParentheses(3);
    std::cout << "  Catalan(3) = " << parens.size() << " strings.\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    auto combs = generateCombinations(4, 2);
    assert(combs.size() == 6);
    assert((combs[0] == std::vector<int>{1, 2}));
    assert((combs[5] == std::vector<int>{3, 4}));

    auto subs = generateUniqueSubsets({1, 2, 2});
    assert(subs.size() == 6); // [], [1], [1,2], [1,2,2], [2], [2,2]

    // Phase 3 tests: Unique Permutations
    auto perms = generateUniquePermutations({1, 1, 2});
    assert(perms.size() == 3); // [1,1,2], [1,2,1], [2,1,1]

    // Phase 4 tests: Non-Decreasing Subsequences
    auto nds = findNonDecreasingSubsequences({4, 6, 7, 7});
    assert(nds.size() == 8);

    // Phase 5 tests: Palindrome Partitioning & Parentheses
    auto pals = partitionPalindromes("aab");
    assert(pals.size() == 2); // ["a","a","b"], ["aa","b"]
    assert(generateParentheses(3).size() == 5);

    std::cout << "\n[PASS] All E10 combinatorial backtracking assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
