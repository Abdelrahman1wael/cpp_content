/*
 * ============================================================================
 * H07. Inversion Counting & Divide-and-Conquer Extensions (C++17)
 * ============================================================================
 *
 * Overview:
 *   An *inversion* in an array A is a pair of indices (i, j) with i < j and
 *   A[i] > A[j]. Note that for N = 10^5, the maximum inversion count is
 *   N*(N-1)/2 ~ 5 * 10^9, which overflows 32-bit `int` — always use `long long`.
 *   Merge sort's divide-and-conquer structure also solves harder pair-counting
 *   problems where the condition differs from `A[i] > A[j]` by running a
 *   linear two-pointer pass *before* the standard merge step.
 *
 * Structure (2 Levels / 6 Phases):
 *   Level 1 — Standard Inversion Count & Per-Element Right-Smaller Count
 *     Phase 1: O(N^2) oracle vs. single-buffer O(N log N) merge-sort counter
 *     Phase 2: Per-element count of smaller elements to the right (LC 315)
 *   Level 2 — Generalized Pair Counting & Fenwick Tree Alternative
 *     Phase 3: Significant reverse pairs (`A[i] > 2LL * A[j]`) via pre-merge sweep
 *     Phase 4: Count of range sums (`lower <= sum(i..j) <= upper`) in O(N log N)
 *     Phase 5: Coordinate-compressed Fenwick Tree (BIT) inversion counter
 *     Phase 6: Step-by-step traced examples & <cassert> self-test suite
 *
 * Complexity Summary:
 *   - Merge-sort inversion count : Time O(N log N), Space O(N)
 *   - Reverse pairs / Range sum  : Time O(N log N), Space O(N)
 *   - BIT + Coordinate Compress  : Time O(N log N), Space O(N)
 * ============================================================================
 */

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

namespace {

void printVector(const std::vector<int>& a) {
    std::cout << "[";
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << a[i];
    }
    std::cout << "]";
}

// ============================================================================
// LEVEL 1, PHASE 1: Brute-Force Oracle & Single-Buffer Merge-Sort Counter
// ============================================================================
long long countInversionsBrute(const std::vector<int>& a) {
    long long inv = 0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        for (std::size_t j = i + 1; j < a.size(); ++j) {
            if (a[i] > a[j]) {
                ++inv;
            }
        }
    }
    return inv;
}

long long mergeAndCount(std::vector<int>& a, std::size_t left, std::size_t mid,
                        std::size_t right, std::vector<int>& scratch) {
    std::size_t i = left;
    std::size_t j = mid + 1;
    std::size_t k = 0;
    long long inv = 0;

    while (i <= mid && j <= right) {
        if (a[i] <= a[j]) {
            scratch[k++] = a[i++];
        } else {
            // a[i..mid] are all > a[j]
            inv += static_cast<long long>(mid - i + 1);
            scratch[k++] = a[j++];
        }
    }
    while (i <= mid) {
        scratch[k++] = a[i++];
    }
    while (j <= right) {
        scratch[k++] = a[j++];
    }
    for (std::size_t idx = 0; idx < k; ++idx) {
        a[left + idx] = scratch[idx];
    }
    return inv;
}

long long countInvMergeImpl(std::vector<int>& a, std::size_t left,
                            std::size_t right, std::vector<int>& scratch) {
    if (left >= right) {
        return 0;
    }
    const std::size_t mid = left + (right - left) / 2;
    long long inv = countInvMergeImpl(a, left, mid, scratch);
    inv += countInvMergeImpl(a, mid + 1, right, scratch);
    inv += mergeAndCount(a, left, mid, right, scratch);
    return inv;
}

// Takes by value so the caller's original vector stays intact (or pass ref).
long long countInversionsMergeSort(std::vector<int> a) {
    if (a.size() < 2) {
        return 0;
    }
    std::vector<int> scratch(a.size());
    return countInvMergeImpl(a, 0, a.size() - 1, scratch);
}

// ============================================================================
// LEVEL 1, PHASE 2: Per-Element Count of Smaller Elements to the Right
// ============================================================================
// For every index i, computes `counts[i] = |{j > i : a[j] < a[i]}|`.
// During the merge of sorted halves [left..mid] and [mid+1..right]:
//   Whenever we pick `leftItem` (from [left..mid]), exactly `rightMoved` items
//   from [mid+1..right] have already been placed because they were strictly
//   smaller than `leftItem`! So we add `rightMoved` to `counts[leftItem.idx]`.
struct IndexedVal {
    int val;
    std::size_t origIdx;
};

void smallerAfterMerge(std::vector<IndexedVal>& items, std::size_t left,
                       std::size_t mid, std::size_t right,
                       std::vector<IndexedVal>& scratch,
                       std::vector<int>& counts) {
    std::size_t i = left;
    std::size_t j = mid + 1;
    std::size_t k = 0;
    int rightMoved = 0;

    while (i <= mid && j <= right) {
        if (items[i].val <= items[j].val) {
            counts[items[i].origIdx] += rightMoved;
            scratch[k++] = items[i++];
        } else {
            ++rightMoved;
            scratch[k++] = items[j++];
        }
    }
    while (i <= mid) {
        counts[items[i].origIdx] += rightMoved;
        scratch[k++] = items[i++];
    }
    while (j <= right) {
        scratch[k++] = items[j++];
    }
    for (std::size_t idx = 0; idx < k; ++idx) {
        items[left + idx] = scratch[idx];
    }
}

void smallerAfterImpl(std::vector<IndexedVal>& items, std::size_t left,
                      std::size_t right, std::vector<IndexedVal>& scratch,
                      std::vector<int>& counts) {
    if (left >= right) {
        return;
    }
    const std::size_t mid = left + (right - left) / 2;
    smallerAfterImpl(items, left, mid, scratch, counts);
    smallerAfterImpl(items, mid + 1, right, scratch, counts);
    smallerAfterMerge(items, left, mid, right, scratch, counts);
}

std::vector<int> countSmallerAfterSelf(const std::vector<int>& a) {
    const std::size_t n = a.size();
    std::vector<int> counts(n, 0);
    if (n < 2) {
        return counts;
    }
    std::vector<IndexedVal> items(n);
    for (std::size_t i = 0; i < n; ++i) {
        items[i] = {a[i], i};
    }
    std::vector<IndexedVal> scratch(n);
    smallerAfterImpl(items, 0, n - 1, scratch, counts);
    return counts;
}

// ============================================================================
// LEVEL 2, PHASE 3: Significant Reverse Pairs (`A[i] > 2LL * A[j]`)
// ============================================================================
// Because `A[i] > 2 * A[j]` is NOT the same predicate as `A[i] > A[j]`, we
// count cross-half reverse pairs in a dedicated O(N) two-pointer sweep BEFORE
// merging the two sorted halves.
long long reversePairsImpl(std::vector<int>& a, std::size_t left,
                           std::size_t right, std::vector<int>& scratch) {
    if (left >= right) {
        return 0;
    }
    const std::size_t mid = left + (right - left) / 2;
    long long pairs = reversePairsImpl(a, left, mid, scratch);
    pairs += reversePairsImpl(a, mid + 1, right, scratch);

    // Both halves [left..mid] and [mid+1..right] are sorted ascending.
    std::size_t j = mid + 1;
    for (std::size_t i = left; i <= mid; ++i) {
        while (j <= right &&
               static_cast<long long>(a[i]) > 2LL * static_cast<long long>(a[j])) {
            ++j;
        }
        pairs += static_cast<long long>(j - (mid + 1));
    }

    // Standard merge (ignoring its return value).
    mergeAndCount(a, left, mid, right, scratch);
    return pairs;
}

long long countReversePairs(std::vector<int> a) {
    if (a.size() < 2) {
        return 0;
    }
    std::vector<int> scratch(a.size());
    return reversePairsImpl(a, 0, a.size() - 1, scratch);
}

// ============================================================================
// LEVEL 2, PHASE 4: Count of Range Sums (`lower <= sum(i..j) <= upper`)
// ============================================================================
// Let prefix[k] = sum of a[0..k-1] (prefix[0] = 0).
// Subarray sum [i..j] is in [lower, upper] iff:
//   lower <= prefix[j + 1] - prefix[i] <= upper
// Equivalently, for each right-half prefix[r], count left-half prefix[l] in
//   [prefix[r] - upper, prefix[r] - lower] via monotone two-pointers!
long long rangeSumImpl(std::vector<long long>& pref, std::size_t left,
                       std::size_t right, long long lower, long long upper,
                       std::vector<long long>& scratch) {
    if (left >= right) {
        return 0;
    }
    const std::size_t mid = left + (right - left) / 2;
    long long count = rangeSumImpl(pref, left, mid, lower, upper, scratch);
    count += rangeSumImpl(pref, mid + 1, right, lower, upper, scratch);

    std::size_t lo = left;
    std::size_t hi = left;
    for (std::size_t r = mid + 1; r <= right; ++r) {
        const long long minLeft = pref[r] - upper;
        const long long maxLeft = pref[r] - lower;
        while (lo <= mid && pref[lo] < minLeft) {
            ++lo;
        }
        while (hi <= mid && pref[hi] <= maxLeft) {
            ++hi;
        }
        count += static_cast<long long>(hi - lo);
    }

    // Merge sorted prefix halves.
    std::size_t i = left;
    std::size_t j = mid + 1;
    std::size_t k = 0;
    while (i <= mid && j <= right) {
        if (pref[i] <= pref[j]) {
            scratch[k++] = pref[i++];
        } else {
            scratch[k++] = pref[j++];
        }
    }
    while (i <= mid) {
        scratch[k++] = pref[i++];
    }
    while (j <= right) {
        scratch[k++] = pref[j++];
    }
    for (std::size_t idx = 0; idx < k; ++idx) {
        pref[left + idx] = scratch[idx];
    }
    return count;
}

long long countRangeSum(const std::vector<int>& a, long long lower, long long upper) {
    const std::size_t n = a.size();
    std::vector<long long> pref(n + 1, 0LL);
    for (std::size_t i = 0; i < n; ++i) {
        pref[i + 1] = pref[i] + a[i];
    }
    std::vector<long long> scratch(n + 1);
    return rangeSumImpl(pref, 0, n, lower, upper, scratch);
}

// ============================================================================
// LEVEL 2, PHASE 5: Coordinate-Compressed Fenwick Tree (BIT) Alternative
// ============================================================================
// Scans right-to-left: for each element rank `r`, queries how many elements
// strictly smaller than `r` have already been seen to its right, then adds `r`.
class FenwickTree {
public:
    explicit FenwickTree(std::size_t n) : bit_(n + 1, 0LL) {}

    void add(std::size_t idx1Based, long long delta) {
        for (; idx1Based < bit_.size(); idx1Based += idx1Based & (~idx1Based + 1)) {
            bit_[idx1Based] += delta;
        }
    }

    long long prefixSum(std::size_t idx1Based) const {
        long long sum = 0;
        for (; idx1Based > 0; idx1Based -= idx1Based & (~idx1Based + 1)) {
            sum += bit_[idx1Based];
        }
        return sum;
    }

private:
    std::vector<long long> bit_;
};

long long countInversionsBIT(const std::vector<int>& a) {
    if (a.size() < 2) {
        return 0;
    }
    std::vector<int> coords = a;
    std::sort(coords.begin(), coords.end());
    coords.erase(std::unique(coords.begin(), coords.end()), coords.end());

    FenwickTree bit(coords.size());
    long long inv = 0;
    for (std::size_t idx = a.size(); idx-- > 0;) {
        const std::size_t rank1Based = static_cast<std::size_t>(
            std::lower_bound(coords.begin(), coords.end(), a[idx]) - coords.begin()) + 1;
        inv += bit.prefixSum(rank1Based - 1);
        bit.add(rank1Based, 1);
    }
    return inv;
}

// ============================================================================
// LEVEL 2, PHASE 6: Traced Examples & <cassert> Self-Test Suite
// ============================================================================
void runTracedExamples() {
    const std::vector<int> scores = {8, 5, 9, 4};
    std::cout << "=== TRACE 1: Inversion Count on {8, 5, 9, 4} ===\n";
    std::cout << "  Input : ";
    printVector(scores);
    std::cout << "\n";
    std::cout << "  Inversions (Merge Sort) : " << countInversionsMergeSort(scores) << "\n";
    std::cout << "  Inversions (Fenwick BIT): " << countInversionsBIT(scores) << "\n";
    const std::vector<int> rightSmaller = countSmallerAfterSelf(scores);
    std::cout << "  Smaller elements to right per index: ";
    printVector(rightSmaller);
    std::cout << "  (8 has {5,4}->2, 5 has {4}->1, 9 has {4}->1, 4 has {}->0)\n\n";

    const std::vector<int> revSample = {2, 4, 3, 5, 1};
    std::cout << "=== TRACE 2: Significant Reverse Pairs (a[i] > 2*a[j]) on {2, 4, 3, 5, 1} ===\n";
    std::cout << "  Count: " << countReversePairs(revSample)
              << "  ((4,1), (3,1), (5,1))\n\n";

    const std::vector<int> rangeSample = {-2, 5, -1};
    std::cout << "=== TRACE 3: Count of Range Sums in [-2, 2] on {-2, 5, -1} ===\n";
    std::cout << "  Count: " << countRangeSum(rangeSample, -2, 2)
              << "  ([-2], [-1], [-2, 5, -1])\n\n";
}

void runSelfTests() {
    // Test 1: Standard inversions across Brute, Merge Sort, and BIT
    const std::vector<int> s1 = {8, 5, 9, 4};
    assert(countInversionsBrute(s1) == 5);
    assert(countInversionsMergeSort(s1) == 5);
    assert(countInversionsBIT(s1) == 5);

    const std::vector<int> s2 = {3, 1, 2, 3, 1, 5, 4, 2};
    const long long expectedInv2 = countInversionsBrute(s2);
    assert(countInversionsMergeSort(s2) == expectedInv2);
    assert(countInversionsBIT(s2) == expectedInv2);

    // Test 2: Per-element smaller-after-self sums to total inversions
    const std::vector<int> rightSmaller = countSmallerAfterSelf(s2);
    long long sumRight = 0;
    for (int c : rightSmaller) {
        sumRight += c;
    }
    assert(sumRight == expectedInv2);
    assert((countSmallerAfterSelf({8, 5, 9, 4}) == std::vector<int>{2, 1, 1, 0}));

    // Test 3: Reverse pairs (including negative numbers & overflow safety)
    assert(countReversePairs({1, 3, 2, 3, 1}) == 2);
    assert(countReversePairs({2, 4, 3, 5, 1}) == 3);
    assert(countReversePairs({-5, -5}) == 1);  // -5 > 2 * (-5) == -10 is true!
    assert(countReversePairs({2147483647, 2147483647, 2147483647}) == 0);

    // Test 4: Count of range sums
    assert(countRangeSum({-2, 5, -1}, -2, 2) == 3);
    assert(countRangeSum({0}, 0, 0) == 1);

    // Test 5: Empty & single-element edge cases
    assert(countInversionsMergeSort({}) == 0);
    assert(countInversionsBIT({}) == 0);
    assert(countSmallerAfterSelf({}).empty());
    assert(countReversePairs({42}) == 0);
}

}  // namespace

int main() {
    runSelfTests();
    runTracedExamples();
    std::cout << "All H07 inversion counting & D&C self-tests passed.\n";
    return 0;
}
