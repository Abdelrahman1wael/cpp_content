// ============================================================================
// F04. Read/Write Two Pointers — Deduplicate, At-Most-K, DNF & Compression
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> F Two Pointer & Sliding Window
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <string>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Slow/Fast Compaction & Generalized At-Most-K
//     Phase 1: Deduplicate Sorted (k=1), Remove Target & Move Zeros
//     Phase 2: Generalized At-Most-K Duplicates (`a[read] != a[write - k]`)
//
//   LEVEL 2 — 3-Way Partition, In-Place RLE Compression & Space Trimming
//     Phase 3: Dutch National Flag 3-Way Partition (0/1/2 in One Pass)
//     Phase 4: In-Place Run-Length String Compression (O(1) Extra Space)
//     Phase 5: In-Place Trim Spaces & Reverse Words (O(N), O(1) Space)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - All read/write compaction & 3-way partition : O(N) time, O(1) extra space
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: DEDUPLICATE, REMOVE, MOVE ZEROS & AT-MOST-K
// ============================================================================

// [SIMPLE-1] Remove consecutive duplicates in a sorted vector in-place.
size_t deduplicateSorted(std::vector<int>& a) {
    if (a.empty()) return 0;
    size_t write = 1;
    for (size_t read = 1; read < a.size(); ++read) {
        if (a[read] != a[write - 1]) {
            a[write++] = a[read];
        }
    }
    a.resize(write);
    return write;
}

// [SIMPLE-2] Remove all occurrences of `target` in-place, preserving order.
size_t removeValueInPlace(std::vector<int>& a, int target) {
    size_t write = 0;
    for (size_t read = 0; read < a.size(); ++read) {
        if (a[read] != target) {
            a[write++] = a[read];
        }
    }
    a.resize(write);
    return write;
}

// [MEDIUM-1] Generalized At-Most-K Duplicates in Sorted Array (LeetCode 80):
// Keep at most `k` copies of each distinct value in O(N) time, O(1) space!
// Why `a[read] != a[write - k]` works:
//   Since the written prefix `[0 .. write - 1]` is sorted, if `a[read]` equals
//   `a[write - k]`, then `a[write - k .. write - 1]` ALL equal `a[read]` (already
//   `k` copies written!), so we skip `a[read]`.
size_t deduplicateAtMostK(std::vector<int>& a, size_t k) {
    if (k == 0) {
        a.clear();
        return 0;
    }
    if (a.size() <= k) return a.size();
    size_t write = k;
    for (size_t read = k; read < a.size(); ++read) {
        if (a[read] != a[write - k]) {
            a[write++] = a[read];
        }
    }
    a.resize(write);
    return write;
}

// ============================================================================
// LEVEL 2 — PHASE 3: DUTCH NATIONAL FLAG 3-WAY PARTITION (0, 1, 2)
// ============================================================================
// Partition `a` into `[0s | 1s | 2s]` in ONE pass and O(1) space:
//   Invariants:
//     - `[0 .. lo - 1]`   are all `0`
//     - `[lo .. mid - 1]` are all `1`
//     - `[mid .. hi]`     are unexplored
//     - `[hi + 1 .. N-1]` are all `2`
// CRITICAL: When swapping `a[mid]` with `a[hi]`, do NOT increment `mid`, because
// the value arriving from `a[hi]` hasn't been inspected yet!

void sortColors012(std::vector<int>& a) {
    if (a.empty()) return;
    size_t lo = 0;
    size_t mid = 0;
    size_t hi = a.size() - 1;

    while (mid <= hi) {
        if (a[mid] == 0) {
            std::swap(a[lo++], a[mid++]);
        } else if (a[mid] == 1) {
            ++mid;
        } else {
            std::swap(a[mid], a[hi]);
            if (hi == 0) break;
            --hi;
        }
    }
}

// ============================================================================
// LEVEL 2 — PHASE 4: IN-PLACE RUN-LENGTH COMPRESSION (LEETCODE 443)
// ============================================================================
// Compress `['a','a','b','b','c','c','c']` -> `['a','2','b','2','c','3']`
// in-place! Since any run of length `L >= 2` uses `1 + digits(L) <= L` chars,
// `write` NEVER overtakes `read`!

size_t compressCharsInPlace(std::vector<char>& chars) {
    size_t write = 0;
    size_t read = 0;
    while (read < chars.size()) {
        char ch = chars[read];
        size_t start = read;
        while (read < chars.size() && chars[read] == ch) {
            ++read;
        }
        size_t runLen = read - start;
        chars[write++] = ch;
        if (runLen > 1) {
            std::string digits = std::to_string(runLen);
            for (char d : digits) {
                chars[write++] = d;
            }
        }
    }
    chars.resize(write);
    return write;
}

// ============================================================================
// LEVEL 2 — PHASE 5: IN-PLACE SPACE TRIMMING & REVERSE WORDS (O(1) SPACE)
// ============================================================================
// Reverse word order in `"  hello   world  "` -> `"world hello"` in O(N) time
// and O(1) extra space:
//   1. Compact spaces in-place using `read`/`write` (no leading, trailing, or
//      double spaces).
//   2. Reverse the entire compacted string.
//   3. Reverse each individual word.

std::string reverseWordsInPlace(std::string s) {
    size_t write = 0;
    size_t read = 0;
    const size_t n = s.size();

    while (read < n) {
        while (read < n && s[read] == ' ') ++read; // Skip spaces
        if (read == n) break;
        if (write > 0) s[write++] = ' ';           // Single space between words
        while (read < n && s[read] != ' ') {
            s[write++] = s[read++];
        }
    }
    s.resize(write);

    std::reverse(s.begin(), s.end());
    size_t wordStart = 0;
    for (size_t i = 0; i <= s.size(); ++i) {
        if (i == s.size() || s[i] == ' ') {
            std::reverse(s.begin() + static_cast<std::ptrdiff_t>(wordStart),
                         s.begin() + static_cast<std::ptrdiff_t>(i));
            wordStart = i + 1;
        }
    }
    return s;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `deduplicateAtMostK({1,1,1,2,2,3}, k=2)` ===\n";
    //   write=2, read=2 (1 == a[0]=1) -> skip!
    //   write=2, read=3 (2 != a[0]=1) -> a[2]=2, write=3
    //   write=3, read=4 (2 != a[1]=1) -> a[3]=2, write=4
    //   write=4, read=5 (3 != a[2]=2) -> a[4]=3, write=5
    // Result: {1, 1, 2, 2, 3}
    std::vector<int> v = {1, 1, 1, 2, 2, 3};
    deduplicateAtMostK(v, 2);
    std::cout << "  At-most-2 result: ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced Dutch National Flag ({2,0,2,1,1,0}) ===\n";
    std::vector<int> colors = {2, 0, 2, 1, 1, 0};
    sortColors012(colors);
    std::cout << "  Sorted 0/1/2: ";
    for (int c : colors) std::cout << c << " ";
    std::cout << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    std::vector<int> log = {1, 1, 2, 3, 3, 3, 5};
    assert(deduplicateSorted(log) == 4 && (log == std::vector<int>{1, 2, 3, 5}));

    std::vector<int> rem = {3, 2, 2, 3};
    assert(removeValueInPlace(rem, 3) == 2 && (rem == std::vector<int>{2, 2}));

    std::vector<int> k2 = {1, 1, 1, 2, 2, 3};
    assert(deduplicateAtMostK(k2, 2) == 5 &&
           (k2 == std::vector<int>{1, 1, 2, 2, 3}));

    // Phase 3 tests: DNF
    std::vector<int> c = {2, 0, 2, 1, 1, 0};
    sortColors012(c);
    assert((c == std::vector<int>{0, 0, 1, 1, 2, 2}));

    // Phase 4 tests: RLE compression
    std::vector<char> ch = {'a', 'a', 'b', 'b', 'c', 'c', 'c'};
    assert(compressCharsInPlace(ch) == 6 &&
           (ch == std::vector<char>{'a', '2', 'b', '2', 'c', '3'}));

    // Phase 5 tests: Reverse words
    assert(reverseWordsInPlace("  hello   world  ") == "world hello");
    assert(reverseWordsInPlace("a good   example") == "example good a");

    std::cout << "\n[PASS] All F04 read/write two-pointer assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
