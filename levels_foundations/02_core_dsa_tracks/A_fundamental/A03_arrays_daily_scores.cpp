// ============================================================================
// A03. Arrays — Contiguous Indexing, In-Place Transformations & Subarray Math
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> A Fundamental
// Standard: C++17 (<algorithm>, <array>, <cassert>, <cstddef>, <iostream>, <limits>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Contiguous Storage & O(1) Random Access
//     Phase 1: Address Calculation `base + i * sizeof(T)`, Cache Locality & std::array
//     Phase 2: Bounds-Safe Access, Single-Pass Scans & In-Place Compaction
//
//   LEVEL 2 — In-Place Transformations, Prefix Math & Subarray Patterns
//     Phase 3: Reversal Algorithm (O(1)-Space Cyclic Rotation) & Zero Compaction
//     Phase 4: Prefix Sums (O(1) Range Queries) & Difference Arrays (O(1) Updates)
//     Phase 5: Sliding Window, Kadane's Max Subarray & Boyer-Moore Majority Vote
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Random access / range sum query : O(1)
//   - Scan / Rotate / Kadane / Window : O(N) time, O(1) extra space
// ============================================================================

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: CONTIGUOUS MEMORY, CACHE LOCALITY & std::array
// ============================================================================
// Every element in a C-style array, `std::array<T, N>`, or `std::vector<T>`
// sits back-to-back in contiguous virtual memory:
//
//   Index:     0         1         2         3
//   Bytes:  [ 4 B ]   [ 4 B ]   [ 4 B ]   [ 4 B ]
//   Addr:   base+0    base+4    base+8    base+12   (for 32-bit int)
//
// Why this matters:
//   1. O(1) Random Access: `addr(a[i]) = base + i * sizeof(T)` (1 multiply + 1 add).
//   2. Cache Locality: CPUs fetch memory in 64-byte cache lines (~16 ints at once).
//      Sequential array scans hit L1 cache almost every step, making O(N) array
//      scans dramatically faster than pointer-chasing through linked lists.
//   3. `std::array<T, N>` vs raw `T[N]`:
//      - Raw `T[N]` silently decays to `T*` when passed to a function (losing size!).
//      - `std::array<T, N>` never decays, knows `.size()`, supports `.at()` bounds
//        checking (throws `std::out_of_range`), and lives on the stack with zero
//        heap overhead.
//   4. `std::vector<T>`: heap-allocated contiguous buffer with dynamic `.size()`
//      and `.capacity()`. Call `v.reserve(n)` when final size is known to avoid
//      repeated O(N) reallocations during `push_back`.

void demonstrateArrayMemoryBasics() {
    std::cout << "=== Phase 1: Contiguous Memory & std::array ===\n";

    std::array<int, 4> fixed = {10, 20, 30, 40};
    std::cout << "  std::array size=" << fixed.size()
              << ", sizeof=" << sizeof(fixed) << " bytes\n";

    // Verify contiguous addresses: &fixed[i+1] - &fixed[i] == 1 element
    const std::ptrdiff_t elemStride = &fixed[1] - &fixed[0];
    const std::ptrdiff_t byteStride =
        reinterpret_cast<const char*>(&fixed[1]) -
        reinterpret_cast<const char*>(&fixed[0]);
    std::cout << "  element stride=" << elemStride
              << ", byte stride=" << byteStride << " bytes\n";

    // Vector capacity growth vs reserve()
    std::vector<int> dyn;
    dyn.reserve(8);
    dyn.push_back(5);
    dyn.push_back(10);
    std::cout << "  vector size=" << dyn.size()
              << ", capacity=" << dyn.capacity() << "\n";
}

// ============================================================================
// LEVEL 1 — PHASE 2: LINEAR SCANS & IN-PLACE COMPACTION (SIMPLE -> MEDIUM)
// ============================================================================

struct ArrayStats {
    int minVal;
    int maxVal;
    double average;
};

// [SIMPLE-1] Compute min, max, and average in a single O(N) pass, O(1) space.
ArrayStats computeArrayStats(const std::vector<int>& a) {
    assert(!a.empty());
    int mn = a[0];
    int mx = a[0];
    long long sum = 0; // Use 64-bit accumulator to prevent int overflow
    for (int x : a) {
        if (x < mn) mn = x;
        if (x > mx) mx = x;
        sum += x;
    }
    return {mn, mx, static_cast<double>(sum) / static_cast<double>(a.size())};
}

double arrayAverage(const std::vector<int>& a) {
    if (a.empty()) return 0.0;
    return computeArrayStats(a).average;
}

// [SIMPLE-2] Second-largest distinct value in a single O(N) pass, O(1) space.
// Returns `std::numeric_limits<int>::min()` if fewer than 2 distinct values exist.
int secondLargestDistinct(const std::vector<int>& a) {
    int first = std::numeric_limits<int>::min();
    int second = std::numeric_limits<int>::min();
    for (int x : a) {
        if (x > first) {
            second = first;
            first = x;
        } else if (x > second && x < first) {
            second = x;
        }
    }
    return second;
}

// [MEDIUM-1] In-place deduplication on a SORTED array using write-index compaction.
// Returns the new logical length `write`. Elements in `[0..write)` are unique.
// Complexity: O(N) time, O(1) extra space.
size_t removeDuplicatesSorted(std::vector<int>& a) {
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

// ============================================================================
// LEVEL 2 — PHASE 3: IN-PLACE ROTATION & ZERO COMPACTION
// ============================================================================

// [MEDIUM-2] Reversal Algorithm — Rotate right by `k` in O(N) time, O(1) space:
//   1. Normalize `k %= n` (rotating by `n` is a no-op).
//   2. Reverse the entire array `[0..n)`.
//   3. Reverse the prefix `[0..k)`.
//   4. Reverse the suffix `[k..n)`.
void rotateRightInPlace(std::vector<int>& a, size_t k) {
    if (a.empty()) return;
    k %= a.size();
    if (k == 0) return;
    std::reverse(a.begin(), a.end());
    std::reverse(a.begin(), a.begin() + static_cast<std::ptrdiff_t>(k));
    std::reverse(a.begin() + static_cast<std::ptrdiff_t>(k), a.end());
}

// [MEDIUM-3] Rotate left by `k` in O(N) time, O(1) space:
// Rotating left by `k` is equivalent to rotating right by `n - (k % n)`.
void rotateLeftInPlace(std::vector<int>& a, size_t k) {
    if (a.empty()) return;
    k %= a.size();
    if (k == 0) return;
    rotateRightInPlace(a, a.size() - k);
}

// [MEDIUM-4] Move all zeros to the end while preserving relative order of
// non-zero elements (stable compaction).
// Complexity: O(N) time, O(1) extra space.
void moveZerosPreservingOrder(std::vector<int>& a) {
    size_t write = 0;
    for (size_t read = 0; read < a.size(); ++read) {
        if (a[read] != 0) {
            if (write != read) {
                std::swap(a[write], a[read]);
            }
            ++write;
        }
    }
}

// ============================================================================
// LEVEL 2 — PHASE 4: PREFIX SUMS & DIFFERENCE ARRAYS
// ============================================================================

// [MEDIUM-5] Build 1-padded prefix sum array `pref` of size `n + 1`:
//   pref[0] = 0
//   pref[i + 1] = pref[i] + a[i]
// Any inclusive range sum `[l, r]` (0-indexed) is answered in O(1):
//   sum(l..r) = pref[r + 1] - pref[l]
std::vector<long long> buildPrefixSums(const std::vector<int>& a) {
    std::vector<long long> pref(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); ++i) {
        pref[i + 1] = pref[i] + a[i];
    }
    return pref;
}

long long rangeSum(const std::vector<long long>& pref, size_t l, size_t r) {
    assert(l <= r && r + 1 < pref.size());
    return pref[r + 1] - pref[l];
}

// [HARD-1] Difference Array for O(1) Range Increment Updates:
// Applying `+delta` to every index in `[l, r]` naively takes O(N) per update.
// With a difference array `diff` of size `n + 1`:
//   - `addRange(l, r, delta)` does only TWO O(1) writes:
//       diff[l] += delta;
//       diff[r + 1] -= delta;
//   - Taking the prefix sum of `diff` at the end materializes all updates in O(N)!
class DifferenceArray {
public:
    explicit DifferenceArray(size_t n) : n_(n), diff_(n + 1, 0) {}

    void addRange(size_t l, size_t r, long long delta) {
        assert(l <= r && r < n_);
        diff_[l] += delta;
        diff_[r + 1] -= delta;
    }

    std::vector<long long> buildFinal() const {
        std::vector<long long> out(n_, 0);
        long long running = 0;
        for (size_t i = 0; i < n_; ++i) {
            running += diff_[i];
            out[i] = running;
        }
        return out;
    }

private:
    size_t n_;
    std::vector<long long> diff_;
};

// ============================================================================
// LEVEL 2 — PHASE 5: SLIDING WINDOW, KADANE'S & BOYER-MOORE (HARD)
// ============================================================================

// [HARD-2] Fixed-size Sliding Window: maximum sum of any contiguous subarray
// of length `k`.
// Avoids recomputing the window sum from scratch (O(N*K) -> O(N)) by adding the
// entering element `a[i]` and subtracting the leaving element `a[i - k]`.
long long maxWindowSum(const std::vector<int>& a, size_t k) {
    assert(k > 0 && k <= a.size());
    long long window = 0;
    for (size_t i = 0; i < k; ++i) {
        window += a[i];
    }
    long long best = window;
    for (size_t i = k; i < a.size(); ++i) {
        window += a[i] - a[i - k];
        if (window > best) best = window;
    }
    return best;
}

// [HARD-3] Kadane's Algorithm — Maximum Sum Contiguous Subarray + Bounds:
// Returns `{bestSum, {startIdx, endIdx}}` (inclusive indices) in O(N) time, O(1) space.
// Core recurrence at index `i`:
//   Either extend the previous subarray (`current + a[i]`), OR start fresh at `a[i]`
//   if `current < 0` (since a negative prefix only hurts future sums).
struct SubarrayResult {
    long long sum;
    size_t start;
    size_t end;
};

SubarrayResult maxSubarrayKadane(const std::vector<int>& a) {
    assert(!a.empty());
    long long current = a[0];
    long long best = a[0];
    size_t curStart = 0;
    size_t bestStart = 0;
    size_t bestEnd = 0;

    for (size_t i = 1; i < a.size(); ++i) {
        if (current < 0) {
            current = a[i];
            curStart = i;
        } else {
            current += a[i];
        }
        if (current > best) {
            best = current;
            bestStart = curStart;
            bestEnd = i;
        }
    }
    return {best, bestStart, bestEnd};
}

// [HARD-4] Boyer-Moore Majority Vote Algorithm:
// Finds an element appearing strictly more than `n / 2` times in O(N) time
// and O(1) space (returns `{true, candidate}` if one exists, `{false, 0}` otherwise).
// Intuition: Every non-majority element can pair off and cancel at most one
// majority element, leaving the true majority as the surviving candidate.
std::pair<bool, int> findMajorityElement(const std::vector<int>& a) {
    if (a.empty()) return {false, 0};

    int candidate = 0;
    int votes = 0;
    for (int x : a) {
        if (votes == 0) {
            candidate = x;
            votes = 1;
        } else if (x == candidate) {
            ++votes;
        } else {
            --votes;
        }
    }

    // Verification pass (required when a majority is not guaranteed to exist)
    size_t freq = 0;
    for (int x : a) {
        if (x == candidate) ++freq;
    }
    if (freq > a.size() / 2) {
        return {true, candidate};
    }
    return {false, 0};
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== Phase 6A: Traced Example — Reversal Rotation ===\n";
    // `rotateRightInPlace({1, 2, 3, 4, 5}, 2)`:
    //   1. Reverse all [0..5) -> {5, 4, 3, 2, 1}
    //   2. Reverse [0..2)     -> {4, 5, 3, 2, 1}
    //   3. Reverse [2..5)     -> {4, 5, 1, 2, 3}
    std::vector<int> rot = {1, 2, 3, 4, 5};
    rotateRightInPlace(rot, 2);
    std::cout << "  Rotated right by 2: ";
    for (int x : rot) std::cout << x << " ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced Example — Kadane's Algorithm ===\n";
    // Input: [-2, 1, -3, 4, -1, 2, 1, -5, 4]
    //   i=0: cur=-2, best=-2 [0..0]
    //   i=1: cur<0 -> restart at 1, curStart=1, best=1 [1..1]
    //   i=2: cur=1+(-3)=-2, best=1
    //   i=3: cur<0 -> restart at 4, curStart=3, best=4 [3..3]
    //   i=4: cur=4+(-1)=3, best=4
    //   i=5: cur=3+2=5, best=5 [3..5]
    //   i=6: cur=5+1=6, best=6 [3..6]  <-- {4, -1, 2, 1} sums to 6
    //   i=7: cur=6+(-5)=1, best=6
    //   i=8: cur=1+4=5, best=6
    SubarrayResult kad = maxSubarrayKadane({-2, 1, -3, 4, -1, 2, 1, -5, 4});
    std::cout << "  Max subarray sum=" << kad.sum
              << " on indices [" << kad.start << ".." << kad.end << "]\n";

    std::cout << "\n=== Phase 6C: Traced Example — Difference Array ===\n";
    // n = 5 (initially [0, 0, 0, 0, 0])
    //   addRange(1, 3, +10): diff = [0, +10, 0, 0, -10, 0]
    //   addRange(2, 4, +5):  diff = [0, +10, +5, 0, -10, -5]
    //   Prefix sum of diff[0..5): [0, 10, 15, 15, 5]
    DifferenceArray da(5);
    da.addRange(1, 3, 10);
    da.addRange(2, 4, 5);
    auto materialized = da.buildFinal();
    std::cout << "  Materialized array: ";
    for (long long v : materialized) std::cout << v << " ";
    std::cout << "\n";
}

void runSelfTests() {
    // Phase 2 tests
    std::vector<int> scores = {1, 2, 3, 4, 5};
    auto stats = computeArrayStats(scores);
    assert(stats.minVal == 1 && stats.maxVal == 5 && stats.average == 3.0);
    assert(arrayAverage(scores) == 3.0);
    assert(secondLargestDistinct({10, 40, 40, 25, 30}) == 30);
    assert(secondLargestDistinct({7, 7, 7}) == std::numeric_limits<int>::min());

    std::vector<int> dup = {1, 1, 2, 2, 2, 3, 4, 4};
    assert(removeDuplicatesSorted(dup) == 4);
    assert((dup == std::vector<int>{1, 2, 3, 4}));

    // Phase 3 tests
    rotateRightInPlace(scores, 2);
    assert((scores == std::vector<int>{4, 5, 1, 2, 3}));
    rotateLeftInPlace(scores, 2);
    assert((scores == std::vector<int>{1, 2, 3, 4, 5}));

    std::vector<int> zeros = {0, 1, 0, 3, 12};
    moveZerosPreservingOrder(zeros);
    assert((zeros == std::vector<int>{1, 3, 12, 0, 0}));

    // Phase 4 tests
    auto pref = buildPrefixSums({2, 4, 6, 8, 10});
    assert(rangeSum(pref, 1, 3) == 18); // 4 + 6 + 8
    assert(rangeSum(pref, 0, 4) == 30);

    DifferenceArray da(5);
    da.addRange(1, 3, 10);
    da.addRange(2, 4, 5);
    assert((da.buildFinal() == std::vector<long long>{0, 10, 15, 15, 5}));

    // Phase 5 tests
    assert(maxWindowSum({2, 1, 5, 1, 3, 2}, 3) == 9); // 5 + 1 + 3
    auto kad = maxSubarrayKadane({-2, 1, -3, 4, -1, 2, 1, -5, 4});
    assert(kad.sum == 6 && kad.start == 3 && kad.end == 6);
    assert((findMajorityElement({2, 2, 1, 1, 1, 2, 2}) == std::pair<bool, int>{true, 2}));
    assert(!findMajorityElement({1, 2, 3, 4}).first);

    std::cout << "\n[PASS] All A03 array assertions passed!\n";
}

int main() {
    demonstrateArrayMemoryBasics();
    runTracedExamples();
    runSelfTests();
    return 0;
}
