/*
 * ============================================================================
 * H10. Hybrid Sorting: Merge+Insertion, Timsort Runs & Introsort (C++17)
 * ============================================================================
 *
 * Overview:
 *   Pure O(N log N) divide-and-conquer sorts spend most of their recursion
 *   and allocation overhead on tiny subarrays at the bottom of the recursion
 *   tree. Production sorting algorithms combine multiple strategies:
 *     1. Hybrid Merge + Insertion Sort: switches to Insertion Sort for
 *        subarrays of size <= K (typically 16..32), cutting recursion depth
 *        and merge calls dramatically while preserving stability.
 *     2. Timsort-Inspired Hybrid: detects natural ascending/descending runs,
 *        pads short runs to `minRun` with Insertion Sort, and merges runs.
 *     3. Introsort-Inspired Hybrid (how `std::sort` works): Quicksort with
 *        median-of-three pivot, Insertion Sort for small partitions (<= 16),
 *        and Heap Sort fallback if recursion depth exceeds 2 * log2(N).
 *
 * Structure (2 Levels / 6 Phases):
 *   Level 1 — Hybrid Merge + Insertion Sort & Telemetry
 *     Phase 1: Single-scratch-buffer `hybridMergeSort` with configurable cutoff
 *     Phase 2: `HybridStats` telemetry comparing cutoff=1 vs. cutoff=16
 *   Level 2 — Production Hybrid Patterns (Timsort-Style & Introsort-Style)
 *     Phase 3: Timsort-inspired natural-run + insertion + stack merge
 *     Phase 4: Introsort-inspired Quick + Insertion + Heap fallback
 *     Phase 5: Cutoff sweep benchmark (K = 1, 4, 8, 16, 32, 64)
 *     Phase 6: Traced examples & <cassert> self-test suite
 *
 * Complexity Summary:
 *   - Hybrid Merge+Insertion : Time O(N log(N/K) + N*K) = O(N log N), Stable
 *   - Timsort-Inspired       : Time O(N log N) worst, O(N) on sorted/reversed
 *   - Introsort-Inspired     : Time O(N log N) worst, O(log N) stack, Unstable
 * ============================================================================
 */

#include <algorithm>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace {

struct HybridStats {
    std::size_t recursiveCalls = 0;
    std::size_t mergeCalls = 0;
    std::size_t insertionCalls = 0;
    std::size_t comparisons = 0;
};

struct TaggedItem {
    int key;
    int seqId;
    bool operator==(const TaggedItem& other) const {
        return key == other.key && seqId == other.seqId;
    }
};

// ============================================================================
// LEVEL 1, PHASE 1 & 2: Hybrid Merge + Insertion Sort with Telemetry
// ============================================================================
void insertionSortRange(std::vector<int>& a, std::size_t left, std::size_t right,
                        HybridStats& stats) {
    ++stats.insertionCalls;
    for (std::size_t i = left + 1; i <= right; ++i) {
        const int key = a[i];
        std::size_t pos = i;
        while (pos > left) {
            ++stats.comparisons;
            if (a[pos - 1] > key) {
                a[pos] = a[pos - 1];
                --pos;
            } else {
                break;
            }
        }
        a[pos] = key;
    }
}

void mergeRanges(std::vector<int>& a, std::size_t left, std::size_t mid,
                 std::size_t right, std::vector<int>& scratch,
                 HybridStats& stats) {
    ++stats.mergeCalls;
    std::size_t i = left;
    std::size_t j = mid + 1;
    std::size_t k = 0;

    while (i <= mid && j <= right) {
        ++stats.comparisons;
        if (a[i] <= a[j]) {
            scratch[k++] = a[i++];
        } else {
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
}

void hybridMergeImpl(std::vector<int>& a, std::size_t left, std::size_t right,
                     std::size_t cutoff, std::vector<int>& scratch,
                     HybridStats& stats) {
    ++stats.recursiveCalls;
    if (left >= right) {
        return;
    }
    if (right - left + 1 <= cutoff) {
        insertionSortRange(a, left, right, stats);
        return;
    }
    const std::size_t mid = left + (right - left) / 2;
    hybridMergeImpl(a, left, mid, cutoff, scratch, stats);
    hybridMergeImpl(a, mid + 1, right, cutoff, scratch, stats);

    ++stats.comparisons;
    if (a[mid] <= a[mid + 1]) {
        return;
    }
    mergeRanges(a, left, mid, right, scratch, stats);
}

HybridStats hybridMergeSort(std::vector<int>& a, std::size_t cutoff = 16) {
    HybridStats stats;
    if (a.size() < 2) {
        return stats;
    }
    std::vector<int> scratch(a.size());
    hybridMergeImpl(a, 0, a.size() - 1, std::max<std::size_t>(1, cutoff),
                    scratch, stats);
    return stats;
}

// Generic stable hybrid merge+insertion sort for custom comparators.
template <typename T, typename Compare>
void hybridMergeGenericImpl(std::vector<T>& a, std::size_t left, std::size_t right,
                            std::size_t cutoff, std::vector<T>& scratch,
                            Compare comp) {
    if (left >= right) {
        return;
    }
    if (right - left + 1 <= cutoff) {
        for (std::size_t i = left + 1; i <= right; ++i) {
            T key = std::move(a[i]);
            std::size_t pos = i;
            while (pos > left && comp(key, a[pos - 1])) {
                a[pos] = std::move(a[pos - 1]);
                --pos;
            }
            a[pos] = std::move(key);
        }
        return;
    }
    const std::size_t mid = left + (right - left) / 2;
    hybridMergeGenericImpl(a, left, mid, cutoff, scratch, comp);
    hybridMergeGenericImpl(a, mid + 1, right, cutoff, scratch, comp);
    if (!comp(a[mid + 1], a[mid])) {
        return;
    }
    std::size_t i = left, j = mid + 1, k = 0;
    while (i <= mid && j <= right) {
        if (!comp(a[j], a[i])) {
            scratch[k++] = std::move(a[i++]);
        } else {
            scratch[k++] = std::move(a[j++]);
        }
    }
    while (i <= mid) {
        scratch[k++] = std::move(a[i++]);
    }
    while (j <= right) {
        scratch[k++] = std::move(a[j++]);
    }
    for (std::size_t idx = 0; idx < k; ++idx) {
        a[left + idx] = std::move(scratch[idx]);
    }
}

template <typename T, typename Compare>
void hybridMergeSortGeneric(std::vector<T>& a, Compare comp,
                            std::size_t cutoff = 16) {
    if (a.size() < 2) {
        return;
    }
    std::vector<T> scratch(a.size());
    hybridMergeGenericImpl(a, 0, a.size() - 1, std::max<std::size_t>(1, cutoff),
                           scratch, comp);
}

// ============================================================================
// LEVEL 2, PHASE 3: Timsort-Inspired Natural-Run + Insertion + Stack Merge
// ============================================================================
// 1. Scan for natural ascending runs, or strictly descending runs (reversed
//    in-place to become ascending — strict `<` preserves stability!).
// 2. Extend runs shorter than `minRun` using insertion sort.
// 3. Maintain a stack of runs and merge when invariant `A > B + C` or `B > C`
//    is violated, then collapse remaining runs at the end.
void timSortInspired(std::vector<int>& a, std::size_t minRun = 16) {
    const std::size_t n = a.size();
    if (n < 2) {
        return;
    }

    struct Run {
        std::size_t start;
        std::size_t len;
    };

    std::vector<Run> runStack;
    std::vector<int> scratch(n);
    HybridStats unusedStats;

    auto mergeAdjacentRuns = [&](std::size_t stackIdx) {
        const Run r1 = runStack[stackIdx];
        const Run r2 = runStack[stackIdx + 1];
        const std::size_t left = r1.start;
        const std::size_t mid = r1.start + r1.len - 1;
        const std::size_t right = r2.start + r2.len - 1;
        if (a[mid] > a[mid + 1]) {
            mergeRanges(a, left, mid, right, scratch, unusedStats);
        }
        runStack[stackIdx] = {r1.start, r1.len + r2.len};
        runStack.erase(runStack.begin() + static_cast<std::ptrdiff_t>(stackIdx + 1));
    };

    std::size_t i = 0;
    while (i < n) {
        std::size_t runEnd = i + 1;
        if (runEnd < n && a[runEnd] < a[i]) {
            // Strictly descending run -> reverse to ascending (stable!).
            while (runEnd < n && a[runEnd] < a[runEnd - 1]) {
                ++runEnd;
            }
            std::reverse(a.begin() + static_cast<std::ptrdiff_t>(i),
                         a.begin() + static_cast<std::ptrdiff_t>(runEnd));
        } else {
            // Non-decreasing run.
            while (runEnd < n && a[runEnd] >= a[runEnd - 1]) {
                ++runEnd;
            }
        }

        const std::size_t targetEnd = std::min(n, i + minRun);
        if (runEnd < targetEnd) {
            insertionSortRange(a, i, targetEnd - 1, unusedStats);
            runEnd = targetEnd;
        }

        runStack.push_back({i, runEnd - i});
        i = runEnd;

        // Enforce Timsort stack invariant: X > Y + Z and Y > Z.
        while (runStack.size() > 1) {
            const std::size_t sz = runStack.size();
            if (sz >= 3 && runStack[sz - 3].len <= runStack[sz - 2].len + runStack[sz - 1].len) {
                if (runStack[sz - 3].len < runStack[sz - 1].len) {
                    mergeAdjacentRuns(sz - 3);
                } else {
                    mergeAdjacentRuns(sz - 2);
                }
            } else if (runStack[sz - 2].len <= runStack[sz - 1].len) {
                mergeAdjacentRuns(sz - 2);
            } else {
                break;
            }
        }
    }

    while (runStack.size() > 1) {
        const std::size_t sz = runStack.size();
        if (sz >= 3 && runStack[sz - 3].len < runStack[sz - 1].len) {
            mergeAdjacentRuns(sz - 3);
        } else {
            mergeAdjacentRuns(sz - 2);
        }
    }
}

// ============================================================================
// LEVEL 2, PHASE 4: Introsort-Inspired Quick + Insertion + Heap Fallback
// ============================================================================
// Combines Quicksort (fast average case, O(1) space), Insertion Sort for small
// partitions (<= 16), and `std::make_heap` / `std::sort_heap` when recursion
// depth hits 0 (guaranteeing O(N log N) worst-case time).
std::size_t medianOfThreeIndex(const std::vector<int>& a, std::size_t lo,
                               std::size_t mid, std::size_t hi) {
    if ((a[lo] < a[mid]) ^ (a[lo] < a[hi])) {
        return lo;
    }
    if ((a[mid] < a[lo]) ^ (a[mid] < a[hi])) {
        return mid;
    }
    return hi;
}

void introsortImpl(std::vector<int>& a, std::size_t left, std::size_t right,
                   int depthLimit) {
    while (right > left) {
        const std::size_t len = right - left + 1;
        if (len <= 16) {
            HybridStats unused;
            insertionSortRange(a, left, right, unused);
            return;
        }
        if (depthLimit == 0) {
            auto beginIt = a.begin() + static_cast<std::ptrdiff_t>(left);
            auto endIt = a.begin() + static_cast<std::ptrdiff_t>(right + 1);
            std::make_heap(beginIt, endIt);
            std::sort_heap(beginIt, endIt);
            return;
        }
        --depthLimit;

        const std::size_t mid = left + (right - left) / 2;
        const std::size_t pivotIdx = medianOfThreeIndex(a, left, mid, right);
        const int pivotVal = a[pivotIdx];

        // Hoare-style 3-way-friendly partition around `pivotVal`.
        std::size_t i = left;
        std::size_t j = right;
        while (i <= j) {
            while (a[i] < pivotVal) {
                ++i;
            }
            while (a[j] > pivotVal) {
                --j;
            }
            if (i <= j) {
                std::swap(a[i], a[j]);
                ++i;
                if (j == 0) {
                    break;
                }
                --j;
            }
        }

        // Recurse on smaller half, tail-loop on larger half (O(log N) stack).
        if (j > left && (j - left) < (right - i)) {
            introsortImpl(a, left, j, depthLimit);
            left = i;
        } else {
            if (i < right) {
                introsortImpl(a, i, right, depthLimit);
            }
            if (j <= left) {
                return;
            }
            right = j;
        }
    }
}

void introsortInspired(std::vector<int>& a) {
    if (a.size() < 2) {
        return;
    }
    int depthLimit = 0;
    for (std::size_t n = a.size(); n > 1; n >>= 1U) {
        ++depthLimit;
    }
    introsortImpl(a, 0, a.size() - 1, 2 * depthLimit);
}

// ============================================================================
// LEVEL 2, PHASE 5 & 6: Cutoff Sweep, Traced Examples & <cassert> Self-Tests
// ============================================================================
std::vector<int> makeRandom(std::size_t n, std::uint32_t seed = 2026U) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(0, 100000);
    std::vector<int> v(n);
    for (std::size_t i = 0; i < n; ++i) {
        v[i] = dist(rng);
    }
    return v;
}

void runTracedExamples() {
    std::cout << "=== TRACE 1: Cutoff Sweep on Random Array (N = 2000) ===\n";
    const std::vector<int> base = makeRandom(2000);
    for (std::size_t cutoff : {1U, 4U, 8U, 16U, 32U, 64U}) {
        std::vector<int> v = base;
        const auto t0 = std::chrono::steady_clock::now();
        const HybridStats st = hybridMergeSort(v, cutoff);
        const auto t1 = std::chrono::steady_clock::now();
        const long long us =
            std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();

        std::cout << "  cutoff=" << std::setw(2) << cutoff
                  << "  recCalls=" << std::setw(4) << st.recursiveCalls
                  << "  merges=" << std::setw(4) << st.mergeCalls
                  << "  insCalls=" << std::setw(4) << st.insertionCalls
                  << "  comps=" << std::setw(5) << st.comparisons
                  << "  time=" << us << " us\n";
    }
    std::cout << "\n";
}

void runSelfTests() {
    // Test 1: All hybrid algorithms match std::sort across random & edge inputs
    const std::vector<int> rnd = makeRandom(300, 77U);
    std::vector<int> expected = rnd;
    std::sort(expected.begin(), expected.end());

    for (std::size_t cutoff : {1U, 4U, 16U, 32U}) {
        std::vector<int> v = rnd;
        hybridMergeSort(v, cutoff);
        assert(v == expected);
    }

    std::vector<int> vTim = rnd;
    timSortInspired(vTim, 16);
    assert(vTim == expected);

    std::vector<int> vIntro = rnd;
    introsortInspired(vIntro);
    assert(vIntro == expected);

    // Test 2: Cutoff=16 performs far fewer recursive & merge calls than cutoff=1
    std::vector<int> a1 = rnd, a16 = rnd;
    const HybridStats st1 = hybridMergeSort(a1, 1);
    const HybridStats st16 = hybridMergeSort(a16, 16);
    assert(st16.recursiveCalls < st1.recursiveCalls / 4);
    assert(st16.mergeCalls < st1.mergeCalls / 4);

    // Test 3: Stability verification for hybridMergeSortGeneric
    std::vector<TaggedItem> items = {
        {5, 0}, {2, 1}, {5, 2}, {1, 3}, {2, 4}, {5, 5}, {3, 6}, {2, 7},
        {4, 8}, {1, 9}, {5, 10}, {3, 11}, {4, 12}, {2, 13}, {1, 14}, {5, 15},
        {0, 16}, {3, 17}, {4, 18}, {2, 19}
    };
    std::vector<TaggedItem> expectedItems = items;
    std::stable_sort(expectedItems.begin(), expectedItems.end(),
                     [](const TaggedItem& x, const TaggedItem& y) {
                         return x.key < y.key;
                     });
    hybridMergeSortGeneric(items, [](const TaggedItem& x, const TaggedItem& y) {
        return x.key < y.key;
    }, 8);
    assert(items == expectedItems);

    // Test 4: Reverse-sorted, all-equal, empty, and single-element edge cases
    std::vector<int> rev = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    std::vector<int> revTim = rev, revIntro = rev;
    timSortInspired(revTim);
    introsortInspired(revIntro);
    const std::vector<int> expRev = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    assert(revTim == expRev && revIntro == expRev);

    std::vector<int> allSame(25, 7);
    timSortInspired(allSame);
    introsortInspired(allSame);
    assert(allSame == std::vector<int>(25, 7));

    std::vector<int> emptyVec;
    hybridMergeSort(emptyVec);
    timSortInspired(emptyVec);
    introsortInspired(emptyVec);
    assert(emptyVec.empty());
}

}  // namespace

int main() {
    runSelfTests();
    runTracedExamples();
    std::cout << "All H10 hybrid sorting self-tests passed.\n";
    return 0;
}
