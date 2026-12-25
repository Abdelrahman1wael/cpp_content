// ============================================================================
// D01. Frequency Arrays — Direct Indexing, Counting Sort & O(1)-Space Tricks
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> D Prefix & Suffix
// Standard: C++17 (<algorithm>, <array>, <cassert>, <cmath>, <cstddef>, <iostream>, <string>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Direct-Indexed Histograms & Offset Mapping
//     Phase 1: Bounded Domain O(1) Histogram, Mode & Deficit Filtering
//     Phase 2: Offset-Shifted Frequency Arrays for Negative Ranges [min..max]
//
//   LEVEL 2 — Counting Sort, Range-Count Prefix, Anagrams & O(1)-Space Tricks
//     Phase 3: Stable Counting Sort in O(N + K) Time
//     Phase 4: Frequency Prefix Sums (O(1) Range Count) & Sliding Anagrams
//     Phase 5: O(1)-Extra-Space Sign-Flip Duplicate & Missing Finder (1..N)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Direct frequency build / query : O(N + K) build, O(1) lookup
//   - Stable Counting Sort           : O(N + K) time & space
//   - Sliding Anagrams               : O(N * 26) = O(N) time, O(1) space
// ============================================================================

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: BOUNDED DOMAIN HISTOGRAM, MODE & DEFICITS (SIMPLE -> MED)
// ============================================================================
// When keys lie in a small integer range `[0 .. maxId]` (e.g., 0..10,000):
//   A flat `std::vector<int> freq(maxId + 1, 0)` beats `std::unordered_map`:
//     + True O(1) worst-case access (no hashing, no collision chains).
//     + Contiguous L1-cache-friendly memory.
//     + Naturally sorted by key index `0, 1, ..., maxId`!

// [SIMPLE-1] Build frequency histogram for IDs in `[0..maxId]`.
std::vector<int> buildFreqHistogram(const std::vector<int>& events, int maxId) {
    assert(maxId >= 0);
    std::vector<int> freq(static_cast<size_t>(maxId) + 1, 0);
    for (int id : events) {
        if (id >= 0 && id <= maxId) {
            ++freq[static_cast<size_t>(id)];
        }
    }
    return freq;
}

// [MEDIUM-1] Find the mode (most frequent ID; tie-break smallest ID).
int mostFrequentId(const std::vector<int>& freq) {
    assert(!freq.empty());
    int bestId = 0;
    for (size_t i = 1; i < freq.size(); ++i) {
        if (freq[i] > freq[static_cast<size_t>(bestId)]) {
            bestId = static_cast<int>(i);
        }
    }
    return bestId;
}

// [MEDIUM-2] Find all required IDs whose observed count is `< minTarget`.
std::vector<int> findDeficitIds(const std::vector<int>& freq,
                                const std::vector<int>& requiredIds,
                                int minTarget) {
    std::vector<int> deficits;
    for (int id : requiredIds) {
        if (id >= 0 && id < static_cast<int>(freq.size()) &&
            freq[static_cast<size_t>(id)] < minTarget) {
            deficits.push_back(id);
        }
    }
    return deficits;
}

// ============================================================================
// LEVEL 1 — PHASE 2: OFFSET-SHIFTED FREQUENCY ARRAYS (NEGATIVE RANGES)
// ============================================================================
// What if values range from `[-50 .. +50]`? Arrays can't have negative indices!
// Solution: Map `val -> val - minVal` into `[0 .. maxVal - minVal]`.

class OffsetHistogram {
public:
    OffsetHistogram(int minVal, int maxVal)
        : minVal_(minVal),
          maxVal_(maxVal),
          counts_(static_cast<size_t>(maxVal - minVal + 1), 0) {
        assert(minVal <= maxVal);
    }

    void add(int val) {
        assert(val >= minVal_ && val <= maxVal_);
        ++counts_[static_cast<size_t>(val - minVal_)];
    }

    int countOf(int val) const {
        if (val < minVal_ || val > maxVal_) return 0;
        return counts_[static_cast<size_t>(val - minVal_)];
    }

    std::vector<int> toSortedValues() const {
        std::vector<int> out;
        for (size_t i = 0; i < counts_.size(); ++i) {
            for (int c = 0; c < counts_[i]; ++c) {
                out.push_back(minVal_ + static_cast<int>(i));
            }
        }
        return out;
    }

private:
    int minVal_;
    int maxVal_;
    std::vector<int> counts_;
};

// ============================================================================
// LEVEL 2 — PHASE 3: STABLE COUNTING SORT IN O(N + K)
// ============================================================================
// Counting Sort sorts `(key, tag)` pairs by `key in [0..maxKey]` WITHOUT any
// comparisons in O(N + K) time, AND preserves relative order of equal keys!
// How stability works:
//   1. Count frequencies in `cnt[0..maxKey]`.
//   2. Convert `cnt` to prefix sums: `cnt[k]` now equals the 1-based ENDING
//      position of key `k` in the sorted output!
//   3. Walk input BACKWARD (`i = N - 1` down to `0`), placing `items[i]` at
//      `--cnt[items[i].key]`! Walking backward guarantees earlier occurrences
//      land at smaller indices.

struct TaggedItem {
    int key;
    char tag;
    bool operator==(const TaggedItem& o) const {
        return key == o.key && tag == o.tag;
    }
};

std::vector<TaggedItem> countingSortStable(const std::vector<TaggedItem>& items,
                                           int maxKey) {
    if (items.empty()) return {};
    std::vector<size_t> cnt(static_cast<size_t>(maxKey) + 1, 0);
    for (const auto& it : items) {
        assert(it.key >= 0 && it.key <= maxKey);
        ++cnt[static_cast<size_t>(it.key)];
    }
    for (size_t k = 1; k < cnt.size(); ++k) {
        cnt[k] += cnt[k - 1];
    }

    std::vector<TaggedItem> sorted(items.size());
    for (size_t i = items.size(); i > 0; --i) {
        const auto& item = items[i - 1];
        size_t pos = --cnt[static_cast<size_t>(item.key)];
        sorted[pos] = item;
    }
    return sorted;
}

// ============================================================================
// LEVEL 2 — PHASE 4: FREQUENCY PREFIX SUMS & SLIDING ANAGRAMS
// ============================================================================

// [MEDIUM-3] Answer "how many elements lie in `[lo .. hi]`?" in O(1) per query!
// Build `pref[v + 1] = count of elements <= v`, then `countInRange(lo, hi) =
// pref[hi + 1] - pref[lo]`.
class ValueRangeCounter {
public:
    ValueRangeCounter(const std::vector<int>& vals, int maxVal)
        : maxVal_(maxVal), pref_(static_cast<size_t>(maxVal) + 2, 0) {
        for (int v : vals) {
            if (v >= 0 && v <= maxVal) {
                ++pref_[static_cast<size_t>(v) + 1];
            }
        }
        for (size_t i = 1; i < pref_.size(); ++i) {
            pref_[i] += pref_[i - 1];
        }
    }

    int countInRange(int lo, int hi) const {
        if (lo > hi || hi < 0 || lo > maxVal_) return 0;
        lo = std::max(lo, 0);
        hi = std::min(hi, maxVal_);
        return pref_[static_cast<size_t>(hi) + 1] - pref_[static_cast<size_t>(lo)];
    }

private:
    int maxVal_;
    std::vector<int> pref_;
};

// [HARD-1] Find All Anagram Start Indices (LeetCode 438) in O(N) time:
// Maintain two `std::array<int, 26>` histograms (`need` and `win`), sliding
// a window of length `p.size()` across `s` in O(1) per step!
std::vector<size_t> findAllAnagramIndices(const std::string& s,
                                          const std::string& p) {
    std::vector<size_t> indices;
    if (p.empty() || s.size() < p.size()) return indices;

    std::array<int, 26> need{};
    std::array<int, 26> win{};
    for (char ch : p) ++need[static_cast<size_t>(ch - 'a')];

    const size_t k = p.size();
    for (size_t i = 0; i < s.size(); ++i) {
        ++win[static_cast<size_t>(s[i] - 'a')];
        if (i >= k) {
            --win[static_cast<size_t>(s[i - k] - 'a')];
        }
        if (i + 1 >= k && win == need) {
            indices.push_back(i + 1 - k);
        }
    }
    return indices;
}

// ============================================================================
// LEVEL 2 — PHASE 5: O(1)-SPACE INDEX SIGN-FLIP DUPLICATE FINDER (1..N)
// ============================================================================
// Given an array of length `N` with integers in `[1 .. N]` (some appear twice,
// others once): find all duplicates in O(N) time and O(1) extra space!
// Trick: Treat the array itself as a frequency bitset by negating `a[abs(x)-1]`.
//   When visiting `x`, let `idx = abs(x) - 1`.
//   If `a[idx] < 0`, we already flipped it once -> `abs(x)` is a DUPLICATE!
//   Otherwise negate `a[idx] = -a[idx]`.

std::vector<int> findDuplicatesInPlace1ToN(std::vector<int> nums) {
    std::vector<int> dups;
    for (size_t i = 0; i < nums.size(); ++i) {
        int val = std::abs(nums[i]);
        size_t idx = static_cast<size_t>(val - 1);
        if (nums[idx] < 0) {
            dups.push_back(val);
        } else {
            nums[idx] = -nums[idx];
        }
    }
    return dups;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced Stable Counting Sort ===\n";
    // Input: [(2,'a'), (1,'b'), (2,'c'), (1,'d')]
    //   1. Counts: cnt[1]=2, cnt[2]=2
    //   2. Prefix: cnt[1]=2, cnt[2]=4
    //   3. Backward pass:
    //      i=3 (1,'d') -> pos=--cnt[1]=1 -> sorted[1]=(1,'d')
    //      i=2 (2,'c') -> pos=--cnt[2]=3 -> sorted[3]=(2,'c')
    //      i=1 (1,'b') -> pos=--cnt[1]=0 -> sorted[0]=(1,'b')
    //      i=0 (2,'a') -> pos=--cnt[2]=2 -> sorted[2]=(2,'a')
    //   Result: [(1,'b'), (1,'d'), (2,'a'), (2,'c')] ('b' stays before 'd', 'a' before 'c'!)
    auto sorted = countingSortStable({{2, 'a'}, {1, 'b'}, {2, 'c'}, {1, 'd'}}, 2);
    std::cout << "  Sorted: ";
    for (const auto& it : sorted) std::cout << "(" << it.key << "," << it.tag << ") ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced In-Place Sign-Flip ([4, 3, 2, 7, 8, 2, 3, 1]) ===\n";
    auto dups = findDuplicatesInPlace1ToN({4, 3, 2, 7, 8, 2, 3, 1});
    std::cout << "  Duplicates found: ";
    for (int d : dups) std::cout << d << " ";
    std::cout << "\n";
}

void runSelfTests() {
    // Phase 1 tests
    auto freq = buildFreqHistogram({1, 3, 1, 5, 3, 1, 2, 4}, 10);
    assert(mostFrequentId(freq) == 1 && freq[1] == 3);
    assert((findDeficitIds(freq, {1, 2, 3, 4, 5, 6}, 2) ==
            std::vector<int>{2, 4, 5, 6}));

    // Phase 2 tests: OffsetHistogram
    OffsetHistogram oh(-10, 10);
    oh.add(-5); oh.add(0); oh.add(-5); oh.add(3);
    assert(oh.countOf(-5) == 2 && oh.countOf(99) == 0);
    assert((oh.toSortedValues() == std::vector<int>{-5, -5, 0, 3}));

    // Phase 3 tests: Stable Counting Sort
    auto cs = countingSortStable({{2, 'a'}, {1, 'b'}, {2, 'c'}, {1, 'd'}}, 2);
    assert((cs == std::vector<TaggedItem>{{1, 'b'}, {1, 'd'}, {2, 'a'}, {2, 'c'}}));

    // Phase 4 tests: Range counter & Anagrams
    ValueRangeCounter vrc({1, 3, 3, 5, 8, 10}, 10);
    assert(vrc.countInRange(3, 8) == 4); // 3, 3, 5, 8
    assert(vrc.countInRange(0, 2) == 1);
    assert((findAllAnagramIndices("cbaebabacd", "abc") ==
            std::vector<size_t>{0, 6}));

    // Phase 5 tests: In-place duplicates
    auto dups = findDuplicatesInPlace1ToN({4, 3, 2, 7, 8, 2, 3, 1});
    std::sort(dups.begin(), dups.end());
    assert((dups == std::vector<int>{2, 3}));

    std::cout << "\n[PASS] All D01 frequency-array assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
