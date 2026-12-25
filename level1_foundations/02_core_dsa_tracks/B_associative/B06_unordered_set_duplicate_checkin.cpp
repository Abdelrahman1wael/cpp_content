// ============================================================================
// B06. std::unordered_set — Hash Table, Buckets, Custom Hash & O(N) Patterns
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> B Associative
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <cstdint>, <iostream>, <string>, <unordered_set>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Hash Table Internals, Buckets, Reserve & Duplicate Detection
//     Phase 1: Buckets, load_factor(), Rehash Rules & reserve(N)
//     Phase 2: O(1) insert().second Duplicate Detection & Two-Sum Existence
//
//   LEVEL 2 — Custom Struct Hashers, O(N) Algorithms & Anti-Hash Defense
//     Phase 3: Custom Struct Key (operator== + Hash-Combine Functor)
//     Phase 4: Longest Consecutive Sequence (O(N)), Cycle & Fast Intersection
//     Phase 5: SplitMix64 Anti-Collision Hash & Window Uniqueness
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - insert / erase / find / count : O(1) average, O(N) worst-case collisions
//   - Longest Consecutive Sequence  : O(N) average time, O(N) space
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: BUCKETS, LOAD FACTOR, REHASHING & RESERVE()
// ============================================================================
// `std::unordered_set<T>` is a hash table using separate chaining:
//   - `bucket_count()`: number of hash buckets currently allocated.
//   - `load_factor() = size() / bucket_count()`.
//   - When `load_factor() > max_load_factor()` (default ~1.0), the table
//     REHASHES: allocates ~2x buckets and re-inserts every element (O(N)).
//   - Calling `s.reserve(N)` upfront pre-allocates enough buckets for N items,
//     avoiding intermediate rehashes!
//   - INVALIDATION RULE:
//       Rehashing invalidates ALL iterators, but pointers/references to
//       elements (`const T* p = &(*it)`) remain VALID (node-based storage)!

void demonstrateBucketMechanics() {
    std::cout << "=== Phase 1: Buckets, Load Factor & reserve() ===\n";
    std::unordered_set<int> s;
    std::cout << "  Initial buckets=" << s.bucket_count()
              << ", max_load_factor=" << s.max_load_factor() << "\n";

    s.reserve(64);
    size_t bucketsAfterReserve = s.bucket_count();
    for (int i = 0; i < 50; ++i) s.insert(i * 7);
    assert(s.bucket_count() == bucketsAfterReserve); // Zero rehashes!

    std::cout << "  After 50 inserts (reserved 64): size=" << s.size()
              << ", buckets=" << s.bucket_count()
              << ", load_factor=" << s.load_factor() << "\n";
}

// ============================================================================
// LEVEL 1 — PHASE 2: DUPLICATE DETECTION & TWO-SUM EXISTENCE (SIMPLE -> MED)
// ============================================================================

// [SIMPLE-1] Return the first duplicate ID encountered in a stream (or -1).
int firstDuplicateId(const std::vector<int>& stream) {
    std::unordered_set<int> seen;
    seen.reserve(stream.size());
    for (int id : stream) {
        if (!seen.insert(id).second) {
            return id; // `insert().second == false` means `id` was already present
        }
    }
    return -1;
}

// [SIMPLE-2] Collect all duplicate IDs (each reported once, in first-dup order).
std::vector<int> collectDuplicates(const std::vector<int>& stream) {
    std::unordered_set<int> seen;
    std::unordered_set<int> reported;
    seen.reserve(stream.size());
    std::vector<int> dups;

    for (int id : stream) {
        if (!seen.insert(id).second && reported.insert(id).second) {
            dups.push_back(id);
        }
    }
    return dups;
}

// [MEDIUM-1] Two-Sum Existence Check in O(N) average time:
// Returns true if there exist two distinct indices `i != j` with `a[i] + a[j] == target`.
bool hasTwoSumPair(const std::vector<int>& a, int target) {
    std::unordered_set<int> seen;
    seen.reserve(a.size());
    for (int x : a) {
        if (seen.count(target - x)) {
            return true;
        }
        seen.insert(x);
    }
    return false;
}

// ============================================================================
// LEVEL 2 — PHASE 3: CUSTOM STRUCT KEY (OPERATOR== & HASH-COMBINE)
// ============================================================================
// To store a custom `struct` in `std::unordered_set`, you need TWO things:
//   1. `operator==` (so hash collisions in the same bucket can be disambiguated).
//   2. A stateless Hash functor `struct MyHash { size_t operator()(const T&) const noexcept; }`.
//
// Hash-combine formula (Boost-inspired):
//   `h ^= std::hash<U>{}(field) + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);`
//   Unlike naive `h1 ^ h2` (where `(3, 4)` and `(4, 3)` collide!), hash-combine
//   is asymmetric and mixes bits across the word.

struct Coord2D {
    int x;
    int y;
    bool operator==(const Coord2D& other) const {
        return x == other.x && y == other.y;
    }
};

struct Coord2DHash {
    size_t operator()(const Coord2D& c) const noexcept {
        size_t h = std::hash<int>{}(c.x);
        size_t hy = std::hash<int>{}(c.y);
        h ^= hy + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
        return h;
    }
};

// [MEDIUM-2] Count unique grid cells visited along a path of `(dx, dy)` steps.
size_t countUniqueVisitedCells(const std::vector<std::pair<int, int>>& steps) {
    std::unordered_set<Coord2D, Coord2DHash> visited;
    visited.reserve(steps.size() + 1);
    Coord2D cur{0, 0};
    visited.insert(cur);

    for (const auto& [dx, dy] : steps) {
        cur.x += dx;
        cur.y += dy;
        visited.insert(cur);
    }
    return visited.size();
}

// ============================================================================
// LEVEL 2 — PHASE 4: O(N) CLASSIC HASH-SET ALGORITHMS (HARD)
// ============================================================================

// [HARD-1] Longest Consecutive Sequence (LeetCode 128) in O(N) average time:
// Given an unsorted array (e.g. `[100, 4, 200, 1, 3, 2]`), find the length of
// the longest consecutive integer sequence (`1, 2, 3, 4` -> length 4).
// Key Insight:
//   Insert all numbers into `std::unordered_set<int> s`.
//   ONLY start counting forward (`x, x+1, x+2, ...`) when `!s.count(x - 1)`,
//   meaning `x` is the TRUE START of a streak! That guarantees every element is
//   visited at most twice -> O(N) total time!
int longestConsecutiveSequence(const std::vector<int>& nums) {
    if (nums.empty()) return 0;
    std::unordered_set<int> s(nums.begin(), nums.end());
    int best = 0;

    for (int x : s) {
        if (!s.count(x - 1)) { // `x` is the start of a sequence
            int cur = x;
            int len = 1;
            while (s.count(cur + 1)) {
                ++cur;
                ++len;
            }
            best = std::max(best, len);
        }
    }
    return best;
}

// [HARD-2] Happy Number Cycle Detection via `std::unordered_set<int>`:
// Repeatedly replace `n` with the sum of squares of its digits until `n == 1`
// (returns true) or a cycle is detected via `!seen.insert(n).second` (false).
bool isHappyNumber(int n) {
    auto sumDigitSquares = [](int v) {
        int sum = 0;
        while (v > 0) {
            int d = v % 10;
            sum += d * d;
            v /= 10;
        }
        return sum;
    };

    std::unordered_set<int> seen;
    while (n != 1 && seen.insert(n).second) {
        n = sumDigitSquares(n);
    }
    return n == 1;
}

// [HARD-3] Fast Intersection of Two Unsorted Vectors in O(N + M) average time:
// Always build the hash set from the SMALLER vector to minimize memory & hashing!
std::vector<int> uniqueIntersection(const std::vector<int>& a,
                                    const std::vector<int>& b) {
    if (a.size() > b.size()) return uniqueIntersection(b, a);
    std::unordered_set<int> lookup(a.begin(), a.end());
    std::unordered_set<int> added;
    std::vector<int> result;

    for (int x : b) {
        if (lookup.count(x) && added.insert(x).second) {
            result.push_back(x);
        }
    }
    return result;
}

// ============================================================================
// LEVEL 2 — PHASE 5: ANTI-HASH DEFENSE (SPLITMIX64) & SLIDING UNIQUENESS
// ============================================================================
// WHY CUSTOM SPLITMIX64 HASH MATTERS:
//   On many standard libraries (like libstdc++), `std::hash<int>(x)` is simply
//   `x` itself! Adversarial inputs (multiples of `bucket_count`) can force all
//   keys into a SINGLE bucket, degrading O(1) lookup to O(N) -> O(N^2) overall!
//   Mixing with SplitMix64 eliminates predictable bucket collisions.

struct SplitMix64Hash {
    size_t operator()(uint64_t x) const noexcept {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return static_cast<size_t>(x ^ (x >> 31));
    }
};

// [HARD-4] Longest Substring Without Repeating Characters in O(N) time:
// Uses `std::unordered_set<char>` as the active window `[left .. right]`.
size_t longestUniqueSubstringLen(const std::string& s) {
    std::unordered_set<char> window;
    size_t left = 0;
    size_t best = 0;

    for (size_t right = 0; right < s.size(); ++right) {
        while (window.count(s[right])) {
            window.erase(s[left++]);
        }
        window.insert(s[right]);
        best = std::max(best, right - left + 1);
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== Phase 6A: Traced `longestConsecutiveSequence` ===\n";
    // Input: {100, 4, 200, 1, 3, 2}
    // Set `s` contains {100, 4, 200, 1, 3, 2}.
    // Trace:
    //   x=4:   3 is in s -> SKIP (not a sequence start)
    //   x=3:   2 is in s -> SKIP
    //   x=2:   1 is in s -> SKIP
    //   x=1:   0 is NOT in s -> START! Walk 1 -> 2 -> 3 -> 4 (len = 4)
    //   x=100: 99 is NOT in s -> START! Walk 100 (len = 1)
    //   x=200: 199 is NOT in s -> START! Walk 200 (len = 1)
    // Max length = 4!
    int lcs = longestConsecutiveSequence({100, 4, 200, 1, 3, 2});
    std::cout << "  Longest consecutive length = " << lcs << "\n";

    std::cout << "\n=== Phase 6B: Traced SplitMix64 Anti-Collision Set ===\n";
    std::unordered_set<uint64_t, SplitMix64Hash> hardened;
    hardened.reserve(8);
    for (uint64_t k : {0ULL, 1024ULL, 2048ULL, 3072ULL}) {
        hardened.insert(k);
    }
    std::cout << "  Hardened set size=" << hardened.size()
              << ", bucket(1024)=" << hardened.bucket(1024ULL)
              << ", bucket(2048)=" << hardened.bucket(2048ULL) << "\n";
}

void runSelfTests() {
    // Phase 2 tests: duplicates & two-sum
    assert(firstDuplicateId({201, 202, 201, 203}) == 201);
    assert(firstDuplicateId({1, 2, 3}) == -1);
    assert((collectDuplicates({5, 1, 5, 2, 1, 5}) == std::vector<int>{5, 1}));
    assert(hasTwoSumPair({2, 7, 11, 15}, 9));
    assert(!hasTwoSumPair({3, 5, 8}, 6)); // 3 + 3 requires two distinct indices

    // Phase 3 tests: custom Coord2D hash
    // Path: (0,0) -> (1,0) -> (1,1) -> (0,1) -> (0,0) => 4 unique cells
    assert(countUniqueVisitedCells({{1, 0}, {0, 1}, {-1, 0}, {0, -1}}) == 4);

    // Phase 4 tests: LCS, Happy Number, Intersection
    assert(longestConsecutiveSequence({100, 4, 200, 1, 3, 2}) == 4);
    assert(longestConsecutiveSequence({}) == 0);
    assert(isHappyNumber(19));
    assert(!isHappyNumber(2));

    auto inter = uniqueIntersection({4, 9, 5, 4}, {9, 4, 9, 8});
    std::sort(inter.begin(), inter.end());
    assert((inter == std::vector<int>{4, 9}));

    // Phase 5 tests: longestUniqueSubstringLen
    assert(longestUniqueSubstringLen("abcabcbb") == 3);
    assert(longestUniqueSubstringLen("bbbbb") == 1);
    assert(longestUniqueSubstringLen("pwwkew") == 3);

    std::cout << "\n[PASS] All B06 std::unordered_set assertions passed!\n";
}

int main() {
    demonstrateBucketMechanics();
    runTracedExamples();
    runSelfTests();
    return 0;
}
