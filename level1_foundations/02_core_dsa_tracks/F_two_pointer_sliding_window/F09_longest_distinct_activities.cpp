// ============================================================================
// F09. Last-Seen Index Window — Unique Substrings, Partition Labels & Cards
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> F Two Pointer & Sliding Window
// Standard: C++17 (<algorithm>, <array>, <cassert>, <cstddef>, <iostream>, <string>, <unordered_map>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Last-Seen O(1) Left-Jump & Unique Substring Counting
//     Phase 1: O(1) Jump `l = max(l, last[c] + 1)` (Avoiding Backward Jump!)
//     Phase 2: Extract Longest Unique Substring & Count All Unique Substrings
//
//   LEVEL 2 — Partition Labels, K-Distinct, Window Distinct & Closest Pair
//     Phase 3: Partition Labels (Expand-to-Last-Occurrence Segments, O(N))
//     Phase 4: Longest Substring With At Most K Distinct Characters (O(N))
//     Phase 5: Distinct Count Per Fixed Window K & Closest Equal Pair Distance
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - All last-seen & distinct-window algorithms : O(N) time
// ============================================================================

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: O(1) LAST-SEEN JUMP & UNIQUE SUBSTRINGS
// ============================================================================
// Why check `last[ch] >= l` (or `l = max(l, last[ch] + 1)`)?
//   Suppose `s = "abba"`:
//     r=0 ('a'): l=0, last['a']=0
//     r=1 ('b'): l=0, last['b']=1
//     r=2 ('b'): last['b']=1 >= l(0) -> l jumps to 2!
//     r=3 ('a'): last['a']=0 < l(2)! If we didn't guard `>= l`, `l` would jump
//                BACKWARD to 0 + 1 = 1, falsely including the duplicate `'b'`!

// [SIMPLE-1] Return length AND exact substring of longest unique-char run.
std::string longestUniqueSubstring(const std::string& s) {
    std::array<int, 256> last;
    last.fill(-1);

    int l = 0;
    int bestLen = 0;
    int bestStart = 0;
    for (int r = 0; r < static_cast<int>(s.size()); ++r) {
        unsigned char ch = static_cast<unsigned char>(s[static_cast<size_t>(r)]);
        if (last[ch] >= l) {
            l = last[ch] + 1;
        }
        last[ch] = r;
        if (r - l + 1 > bestLen) {
            bestLen = r - l + 1;
            bestStart = l;
        }
    }
    return s.substr(static_cast<size_t>(bestStart),
                    static_cast<size_t>(bestLen));
}

// [MEDIUM-1] Count ALL contiguous substrings that have no repeating characters:
// For each `r`, `[l .. r]` is the longest unique window ending at `r`, so every
// suffix `[l..r], [l+1..r], ..., [r..r]` is also unique -> `+= (r - l + 1)`.
long long countAllUniqueSubstrings(const std::string& s) {
    std::array<int, 256> last;
    last.fill(-1);
    int l = 0;
    long long total = 0;

    for (int r = 0; r < static_cast<int>(s.size()); ++r) {
        unsigned char ch = static_cast<unsigned char>(s[static_cast<size_t>(r)]);
        if (last[ch] >= l) {
            l = last[ch] + 1;
        }
        last[ch] = r;
        total += static_cast<long long>(r - l + 1);
    }
    return total;
}

// ============================================================================
// LEVEL 2 — PHASE 3: PARTITION LABELS (LAST-OCCURRENCE EXPANSION)
// ============================================================================
// Classic Greedy + Last-Seen Pattern (LeetCode 763):
//   Partition lowercase string `s` into as many parts as possible so that each
//   letter appears in AT MOST ONE part.
//   1. Record `lastPos[c]` = last index of character `c` in `s`.
//   2. Walk `i` from `0 .. N - 1`, expanding `end = max(end, lastPos[s[i]])`.
//   3. Whenever `i == end`, every char inside `[start .. end]` has NO further
//      occurrences later in `s` -> close chunk of size `end - start + 1`!

std::vector<size_t> partitionLabels(const std::string& s) {
    std::array<size_t, 26> lastPos{};
    for (size_t i = 0; i < s.size(); ++i) {
        lastPos[static_cast<size_t>(s[i] - 'a')] = i;
    }

    std::vector<size_t> sizes;
    size_t start = 0;
    size_t end = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        end = std::max(end, lastPos[static_cast<size_t>(s[i] - 'a')]);
        if (i == end) {
            sizes.push_back(end - start + 1);
            start = i + 1;
        }
    }
    return sizes;
}

// ============================================================================
// LEVEL 2 — PHASE 4: LONGEST SUBSTRING WITH AT MOST K DISTINCT CHARS
// ============================================================================

size_t longestAtMostKDistinctChars(const std::string& s, int k) {
    if (k <= 0) return 0;
    std::array<int, 256> freq{};
    int distinct = 0;
    size_t l = 0;
    size_t best = 0;

    for (size_t r = 0; r < s.size(); ++r) {
        unsigned char rc = static_cast<unsigned char>(s[r]);
        if (freq[rc]++ == 0) ++distinct;
        while (distinct > k) {
            unsigned char lc = static_cast<unsigned char>(s[l++]);
            if (--freq[lc] == 0) --distinct;
        }
        best = std::max(best, r - l + 1);
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 5: DISTINCT PER WINDOW K & CLOSEST EQUAL PAIR
// ============================================================================

// [MEDIUM-2] Count distinct elements in every fixed window of size `k` (O(N)).
std::vector<size_t> distinctCountPerWindowK(const std::vector<int>& nums,
                                            size_t k) {
    std::vector<size_t> out;
    if (k == 0 || nums.size() < k) return out;
    out.reserve(nums.size() - k + 1);

    std::unordered_map<int, int> freq;
    freq.reserve(k + 1);
    for (size_t i = 0; i < nums.size(); ++i) {
        ++freq[nums[i]];
        if (i >= k) {
            int leftVal = nums[i - k];
            if (--freq[leftVal] == 0) freq.erase(leftVal);
        }
        if (i + 1 >= k) {
            out.push_back(freq.size());
        }
    }
    return out;
}

// [HARD-1] Minimum Consecutive Elements to Pick Up Matching Pair (LeetCode 2260):
// Find minimum `j - i + 1` (`i < j`) with `nums[i] == nums[j]` (or -1 if all unique).
// Tracking `lastSeen[x]` finds the closest previous occurrence in O(1) average!
int minLengthMatchingPair(const std::vector<int>& nums) {
    std::unordered_map<int, int> lastSeen;
    lastSeen.reserve(nums.size());
    int best = static_cast<int>(nums.size()) + 1;

    for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
        int val = nums[static_cast<size_t>(i)];
        if (auto it = lastSeen.find(val); it != lastSeen.end()) {
            best = std::min(best, i - it->second + 1);
        }
        lastSeen[val] = i;
    }
    return (best <= static_cast<int>(nums.size())) ? best : -1;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `longestUniqueSubstring(\"ABCBDA\")` ===\n";
    //   r=0 ('A'): l=0, last['A']=0 -> "A"    (len=1)
    //   r=1 ('B'): l=0, last['B']=1 -> "AB"   (len=2)
    //   r=2 ('C'): l=0, last['C']=2 -> "ABC"  (len=3)
    //   r=3 ('B'): last['B']=1 >= 0 -> l=2, last['B']=3 -> "CB"   (len=2)
    //   r=4 ('D'): l=2, last['D']=4 -> "CBD"  (len=3)
    //   r=5 ('A'): last['A']=0 < l(2) -> l stays 2! -> "CBDA" (len=4!)
    std::string sub = longestUniqueSubstring("ABCBDA");
    std::cout << "  Longest unique substring = \"" << sub
              << "\" (len=" << sub.size() << ")\n";

    std::cout << "\n=== Phase 6B: Traced `partitionLabels(\"ababcbacadefegdehijhklij\")` ===\n";
    auto parts = partitionLabels("ababcbacadefegdehijhklij");
    std::cout << "  Partition sizes: ";
    for (size_t sz : parts) std::cout << sz << " ";
    std::cout << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    assert(longestUniqueSubstring("ABCBDA") == "CBDA");
    assert(longestUniqueSubstring("abba").size() == 2);
    assert(longestUniqueSubstring("bbbbb") == "b");
    assert(countAllUniqueSubstrings("aba") == 5); // a, b, a, ab, ba

    // Phase 3 tests: Partition labels
    assert((partitionLabels("ababcbacadefegdehijhklij") ==
            std::vector<size_t>{9, 7, 8}));
    assert((partitionLabels("eccbbbbdec") == std::vector<size_t>{10}));

    // Phase 4 tests: At most K distinct
    assert(longestAtMostKDistinctChars("eceba", 2) == 3); // "ece"
    assert(longestAtMostKDistinctChars("aa", 1) == 2);

    // Phase 5 tests: Distinct per window & matching pair
    assert((distinctCountPerWindowK({1, 2, 1, 3, 4, 2, 3}, 4) ==
            std::vector<size_t>{3, 4, 4, 3}));
    assert(minLengthMatchingPair({3, 4, 2, 3, 4, 7}) == 4);
    assert(minLengthMatchingPair({1, 0, 5, 3}) == -1);

    std::cout << "\n[PASS] All F09 last-seen & distinct-window assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
