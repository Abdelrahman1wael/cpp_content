// ============================================================================
// G08. Bitmask Set Algebra — Profile Diff, Jaccard, Disjoint & Set-Cover DP
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> G Bitwise Masking
// Standard: C++17 (<algorithm>, <bitset>, <cassert>, <cstddef>, <cstdint>, <iostream>, <string>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Bitmask Set Algebra & Similarity Metrics
//     Phase 1: Set Operations (`|`, `&`, `^`, `a & ~b`, Subset, Disjoint)
//     Phase 2: Profile Diff Report & O(1) Jaccard Similarity
//
//   LEVEL 2 — Disjoint Words, Superset Filtering & Set-Cover Bitmask DP
//     Phase 3: Maximum Product of Word Lengths With No Common Letters (O(1)/Pair)
//     Phase 4: Fast Superset & Conflict Filtering (`(cand & req) == req`)
//     Phase 5: Minimum Team Set-Cover via Bitmask DP (O(N * 2^K))
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Set algebra / Jaccard / Superset check : O(1)
//   - Disjoint Word Product                  : O(N^2 + TotalChars)
//   - Set-Cover Bitmask DP                   : O(N * 2^K)
// ============================================================================

#include <algorithm>
#include <bitset>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: BITMASK SET ALGEBRA & JACCARD SIMILARITY
// ============================================================================
// Dictionary of Set Algebra <-> Bitwise C++ Operators:
//   - Union (A u B)                : `a | b`
//   - Intersection (A n B)         : `a & b`
//   - Difference (A \ B)           : `a & ~b`
//   - Symmetric Difference (A Δ B) : `a ^ b`
//   - Is A subset of B?            : `(a & b) == a`
//   - Are A and B disjoint?        : `(a & b) == 0`

int popcount32(uint32_t x) {
    int c = 0;
    while (x != 0U) {
        x &= (x - 1U);
        ++c;
    }
    return c;
}

struct MaskDiff {
    uint32_t shared;
    uint32_t onlyInA;
    uint32_t onlyInB;
    uint32_t combined;
};

// [SIMPLE-1] Complete O(1) comparison report between two 32-bit feature masks.
constexpr MaskDiff compareMasks(uint32_t a, uint32_t b) {
    return {
        a & b,
        a & ~b,
        b & ~a,
        a | b
    };
}

constexpr bool isSubset(uint32_t sub, uint32_t super) {
    return (sub & super) == sub;
}

constexpr bool areDisjoint(uint32_t a, uint32_t b) {
    return (a & b) == 0U;
}

// [MEDIUM-1] Jaccard Similarity `|A n B| / |A u B|` in O(1) time.
double jaccardSimilarity(uint32_t a, uint32_t b) {
    uint32_t uni = a | b;
    if (uni == 0U) return 1.0;
    return static_cast<double>(popcount32(a & b)) /
           static_cast<double>(popcount32(uni));
}

// ============================================================================
// LEVEL 2 — PHASE 3: MAX PRODUCT OF DISJOINT-LETTER WORDS (LEETCODE 318)
// ============================================================================
// Encode each lowercase word into a 26-bit mask (`mask |= 1U << (ch - 'a')`).
// Two words share ZERO letters iff `(mask[i] & mask[j]) == 0` (checked in O(1)!).

size_t maxProductDisjointWords(const std::vector<std::string>& words) {
    const size_t n = words.size();
    std::vector<uint32_t> masks(n, 0);
    for (size_t i = 0; i < n; ++i) {
        uint32_t m = 0;
        for (char ch : words[i]) {
            m |= (uint32_t{1} << (ch - 'a'));
        }
        masks[i] = m;
    }

    size_t best = 0;
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = i + 1; j < n; ++j) {
            if ((masks[i] & masks[j]) == 0U) {
                best = std::max(best, words[i].size() * words[j].size());
            }
        }
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 4: SUPERSET & CONFLICT FILTERING (O(1) PER CANDIDATE)
// ============================================================================

// [MEDIUM-2] Return indices of candidates that have ALL `requiredMask` flags
// and NONE of `forbiddenMask` flags!
std::vector<size_t> filterCompatibleProfiles(
    const std::vector<uint32_t>& candidates,
    uint32_t requiredMask,
    uint32_t forbiddenMask) {
    std::vector<size_t> matches;
    for (size_t i = 0; i < candidates.size(); ++i) {
        uint32_t c = candidates[i];
        if (isSubset(requiredMask, c) && areDisjoint(c, forbiddenMask)) {
            matches.push_back(i);
        }
    }
    return matches;
}

// ============================================================================
// LEVEL 2 — PHASE 5: MINIMUM TEAM SET-COVER VIA BITMASK DP (LEETCODE 1125)
// ============================================================================
// Given `numSkills` (`<= 16`) and `peopleMasks[i]` representing the skills
// held by person `i`, find the smallest subset of people whose union of masks
// equals `(1 << numSkills) - 1` (covers ALL skills)!
//   `dp[mask]` = minimum team size to cover skill set `mask` (or `INF`).
//   Transition for each person `p`:
//     `nextMask = mask | peopleMasks[p];`
//     `dp[nextMask] = min(dp[nextMask], dp[mask] + 1);`

int minTeamToCoverAllSkills(int numSkills,
                            const std::vector<uint32_t>& peopleMasks) {
    assert(numSkills >= 0 && numSkills <= 16);
    const uint32_t fullMask = (uint32_t{1} << numSkills) - 1U;
    const int INF = static_cast<int>(peopleMasks.size()) + 1;
    std::vector<int> dp(static_cast<size_t>(fullMask) + 1, INF);
    dp[0] = 0;

    for (uint32_t pMask : peopleMasks) {
        uint32_t cleanMask = pMask & fullMask;
        for (uint32_t mask = fullMask + 1; mask > 0; --mask) {
            uint32_t cur = mask - 1;
            if (dp[cur] == INF) continue;
            uint32_t nxt = cur | cleanMask;
            dp[nxt] = std::min(dp[nxt], dp[cur] + 1);
        }
    }
    return (dp[fullMask] < INF) ? dp[fullMask] : -1;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `compareMasks(0b1011, 0b1101)` ===\n";
    //   a = 1011, b = 1101
    //   shared   (a & b)  = 1001 (9)
    //   onlyInA  (a & ~b) = 0010 (2)
    //   onlyInB  (b & ~a) = 0100 (4)
    //   combined (a | b)  = 1111 (15)
    //   Jaccard           = 2 / 4 = 0.5
    uint32_t a = 0b1011U;
    uint32_t b = 0b1101U;
    auto d = compareMasks(a, b);
    std::cout << "  shared=" << std::bitset<4>(d.shared)
              << ", onlyA=" << std::bitset<4>(d.onlyInA)
              << ", onlyB=" << std::bitset<4>(d.onlyInB)
              << ", jaccard=" << jaccardSimilarity(a, b) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    auto d = compareMasks(0b1011U, 0b1101U);
    assert(d.shared == 0b1001U && d.onlyInA == 0b0010U &&
           d.onlyInB == 0b0100U && d.combined == 0b1111U);
    assert(jaccardSimilarity(0b1011U, 0b1101U) == 0.5);
    assert(isSubset(0b1001U, 0b1011U) && !isSubset(0b1101U, 0b1011U));

    // Phase 3 tests: Max Product of Disjoint Words
    assert(maxProductDisjointWords({"abcw", "baz", "foo", "bar", "xtfn", "abcdef"}) == 16);
    assert(maxProductDisjointWords({"a", "aa", "aaa", "aaaa"}) == 0);

    // Phase 4 tests: Compatible profile filter
    auto compat = filterCompatibleProfiles(
        {0b1111U, 0b0111U, 0b0101U, 0b1011U}, 0b0011U, 0b1000U);
    assert((compat == std::vector<size_t>{1})); // Only 0b0111 has 0b0011 & no 0b1000

    // Phase 5 tests: Bitmask Set-Cover DP
    assert(minTeamToCoverAllSkills(3, {0b001U, 0b010U, 0b110U}) == 2); // 0b001 | 0b110
    assert(minTeamToCoverAllSkills(3, {0b001U, 0b010U}) == -1);

    std::cout << "\n[PASS] All G08 bitmask set-algebra assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
