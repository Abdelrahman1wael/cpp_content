/*
 * ============================================================================
 * H04. Insertion Sort vs. Bubble Sort on Nearly-Sorted & k-Sorted Arrays (C++17)
 * ============================================================================
 *
 * Overview:
 *   Both Insertion Sort and Early-Exit Bubble Sort are *adaptive*: they run in
 *   O(N) on already-sorted input. However, on *nearly-sorted* inputs (bounded
 *   inversion count I, or k-sorted where every element is <= k slots from its
 *   sorted position), Insertion Sort has two decisive advantages:
 *     1. Comparisons: Insertion Sort performs at most (N - 1) + I comparisons,
 *        whereas Bubble Sort can still do O(N * k) comparisons (e.g. a single
 *        "turtle" at the end forces Bubble Sort to scan almost the whole array
 *        on every pass, while Insertion Sort fixes it in one O(N) sweep!).
 *     2. Data Writes: A Bubble Sort swap does 3 element assignments, while an
 *        Insertion Sort shift does only 1 assignment (plus 2 for key save/place).
 *
 * Structure (2 Levels / 6 Phases):
 *   Level 1 — Telemetry & Disorder Metrics
 *     Phase 1: Instrumented Insertion Sort vs. Early-Exit & Last-Swap Bubble Sort
 *     Phase 2: Disorder metrics: exact inversion count I & max displacement k
 *   Level 2 — k-Sorted Optimal Heap Sort & Hybrid Cutoffs
 *     Phase 3: Adversarial nearly-sorted cases (adjacent swaps vs. single turtle)
 *     Phase 4: Optimal O(N log k) min-heap sort for k-sorted arrays
 *     Phase 5: Hybrid Merge + Insertion Sort (why Timsort/Introsort use Insertion)
 *     Phase 6: Step-by-step traced comparison & <cassert> self-test suite
 *
 * Complexity Summary:
 *   - Insertion Sort on I inversions : Time O(N + I), Shifts = I
 *   - Bubble Sort on max-disp k      : Time O(N * k) worst, Swaps = I
 *   - Min-Heap on k-sorted array     : Time O(N log k), Space O(k)
 * ============================================================================
 */

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <functional>
#include <iomanip>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

namespace {

struct AlgoStats {
    std::size_t comparisons = 0;
    std::size_t writes = 0;   // Element assignments (shift = 1, swap = 3)
    std::size_t swapsOrShifts = 0;
};

struct DisorderMetrics {
    std::size_t inversions = 0;
    std::size_t maxDisplacement = 0;
};

// ============================================================================
// LEVEL 1, PHASE 1: Instrumented Insertion Sort vs. Bubble Sort Variants
// ============================================================================
AlgoStats measureInsertionSort(std::vector<int>& a) {
    AlgoStats stats;
    const std::size_t n = a.size();
    for (std::size_t i = 1; i < n; ++i) {
        const int key = a[i];
        std::size_t pos = i;
        while (pos > 0) {
            ++stats.comparisons;
            if (a[pos - 1] > key) {
                a[pos] = a[pos - 1];
                ++stats.writes;
                ++stats.swapsOrShifts;
                --pos;
            } else {
                break;
            }
        }
        if (pos != i) {
            a[pos] = key;
            ++stats.writes;
        }
    }
    return stats;
}

AlgoStats measureBubbleEarlyExit(std::vector<int>& a) {
    AlgoStats stats;
    const std::size_t n = a.size();
    for (std::size_t i = 0; i + 1 < n; ++i) {
        bool swapped = false;
        for (std::size_t j = 0; j + 1 < n - i; ++j) {
            ++stats.comparisons;
            if (a[j] > a[j + 1]) {
                std::swap(a[j], a[j + 1]);
                stats.writes += 3;
                ++stats.swapsOrShifts;
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
    return stats;
}

AlgoStats measureBubbleLastSwap(std::vector<int>& a) {
    AlgoStats stats;
    if (a.size() < 2) {
        return stats;
    }
    std::size_t limit = a.size() - 1;
    while (limit > 0) {
        std::size_t lastSwap = 0;
        for (std::size_t j = 0; j < limit; ++j) {
            ++stats.comparisons;
            if (a[j] > a[j + 1]) {
                std::swap(a[j], a[j + 1]);
                stats.writes += 3;
                ++stats.swapsOrShifts;
                lastSwap = j;
            }
        }
        limit = lastSwap;
    }
    return stats;
}

// ============================================================================
// LEVEL 1, PHASE 2: Disorder Metrics (Inversions & Max Displacement k)
// ============================================================================
DisorderMetrics computeDisorderMetrics(const std::vector<int>& a) {
    DisorderMetrics m;
    const std::size_t n = a.size();
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = i + 1; j < n; ++j) {
            if (a[i] > a[j]) {
                ++m.inversions;
            }
        }
    }

    // Compute max |i - sortedIndex(a[i])| using stable index tracking.
    std::vector<std::pair<int, std::size_t>> indexed;
    indexed.reserve(n);
    for (std::size_t i = 0; i < n; ++i) {
        indexed.push_back({a[i], i});
    }
    std::stable_sort(indexed.begin(), indexed.end(),
                     [](const auto& lhs, const auto& rhs) {
                         return lhs.first < rhs.first;
                     });
    for (std::size_t sortedIdx = 0; sortedIdx < n; ++sortedIdx) {
        const std::size_t origIdx = indexed[sortedIdx].second;
        const std::size_t disp =
            (sortedIdx > origIdx) ? (sortedIdx - origIdx) : (origIdx - sortedIdx);
        if (disp > m.maxDisplacement) {
            m.maxDisplacement = disp;
        }
    }
    return m;
}

// ============================================================================
// LEVEL 2, PHASE 3: Adversarial Nearly-Sorted Generators
// ============================================================================
// Case A: Only adjacent pairs swapped at stride 3 (I = N/3, k = 1).
std::vector<int> makeAdjacentPerturbed(std::size_t n) {
    std::vector<int> v(n);
    for (std::size_t i = 0; i < n; ++i) {
        v[i] = static_cast<int>(i + 1);
    }
    for (std::size_t i = 1; i + 1 < n; i += 3) {
        std::swap(v[i], v[i + 1]);
    }
    return v;
}

// Case B: Already sorted except the smallest element is at the end ("turtle"):
// [2, 3, 4, ..., N, 1]. Here I = N - 1 and k = N - 1.
// Insertion Sort: ~2N comparisons. Bubble Sort: ~N^2 / 2 comparisons!
std::vector<int> makeSingleTurtle(std::size_t n) {
    std::vector<int> v;
    v.reserve(n);
    for (std::size_t i = 2; i <= n; ++i) {
        v.push_back(static_cast<int>(i));
    }
    if (n >= 1) {
        v.push_back(1);
    }
    return v;
}

// ============================================================================
// LEVEL 2, PHASE 4: Optimal O(N log k) Min-Heap Sort for k-Sorted Arrays
// ============================================================================
// If every element is at most `k` positions away from its final sorted index,
// the minimum element for index 0 must reside in [0, min(k, n - 1)].
// Maintaining a min-heap of size (k + 1) yields O(N log k) time, beating O(N * k).
void sortKSortedWithMinHeap(std::vector<int>& a, std::size_t k) {
    const std::size_t n = a.size();
    if (n < 2) {
        return;
    }

    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;
    const std::size_t initialCount = std::min(n, k + 1);
    for (std::size_t i = 0; i < initialCount; ++i) {
        minHeap.push(a[i]);
    }

    std::size_t writeIdx = 0;
    for (std::size_t i = initialCount; i < n; ++i) {
        a[writeIdx++] = minHeap.top();
        minHeap.pop();
        minHeap.push(a[i]);
    }

    while (!minHeap.empty()) {
        a[writeIdx++] = minHeap.top();
        minHeap.pop();
    }
}

// ============================================================================
// LEVEL 2, PHASE 5: Hybrid Merge + Insertion Sort (Cutoff Optimization)
// ============================================================================
// Standard O(N log N) divide-and-conquer sorts switch to Insertion Sort when
// subarray size <= `cutoff` (typically 16 or 32) to eliminate recursion overhead
// and exploit cache locality.
void insertionSortRange(std::vector<int>& a, std::size_t left, std::size_t right) {
    for (std::size_t i = left + 1; i <= right; ++i) {
        const int key = a[i];
        std::size_t pos = i;
        while (pos > left && a[pos - 1] > key) {
            a[pos] = a[pos - 1];
            --pos;
        }
        a[pos] = key;
    }
}

void mergeRanges(std::vector<int>& a, std::size_t left, std::size_t mid,
                 std::size_t right, std::vector<int>& scratch) {
    std::size_t i = left;
    std::size_t j = mid + 1;
    std::size_t k = 0;
    while (i <= mid && j <= right) {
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

void hybridMergeInsertionImpl(std::vector<int>& a, std::size_t left,
                              std::size_t right, std::size_t cutoff,
                              std::vector<int>& scratch) {
    if (left >= right) {
        return;
    }
    if (right - left + 1 <= cutoff) {
        insertionSortRange(a, left, right);
        return;
    }
    const std::size_t mid = left + (right - left) / 2;
    hybridMergeInsertionImpl(a, left, mid, cutoff, scratch);
    hybridMergeInsertionImpl(a, mid + 1, right, cutoff, scratch);
    if (a[mid] <= a[mid + 1]) {
        return;  // Already ordered across the split!
    }
    mergeRanges(a, left, mid, right, scratch);
}

void hybridMergeInsertionSort(std::vector<int>& a, std::size_t cutoff = 16) {
    if (a.size() < 2) {
        return;
    }
    std::vector<int> scratch(a.size());
    hybridMergeInsertionImpl(a, 0, a.size() - 1, std::max<std::size_t>(1, cutoff), scratch);
}

// ============================================================================
// LEVEL 2, PHASE 6: Traced Examples & <cassert> Self-Test Suite
// ============================================================================
void printComparisonRow(const std::string& label, const AlgoStats& s) {
    std::cout << "  " << std::left << std::setw(22) << label
              << "comps=" << std::setw(5) << s.comparisons
              << "writes=" << std::setw(5) << s.writes
              << "swaps/shifts=" << s.swapsOrShifts << "\n";
}

void runTracedExamples() {
    {
        const std::vector<int> adj = makeAdjacentPerturbed(20);
        const DisorderMetrics dm = computeDisorderMetrics(adj);
        std::vector<int> a = adj, b = adj, c = adj;
        const AlgoStats ins = measureInsertionSort(a);
        const AlgoStats bub = measureBubbleEarlyExit(b);
        const AlgoStats bubLast = measureBubbleLastSwap(c);

        std::cout << "=== TRACE 1: Adjacent-Perturbed (N=20, I=" << dm.inversions
                  << ", k=" << dm.maxDisplacement << ") ===\n";
        printComparisonRow("Insertion Sort", ins);
        printComparisonRow("Bubble (Early-Exit)", bub);
        printComparisonRow("Bubble (Last-Swap)", bubLast);
        std::cout << "\n";
    }

    {
        const std::vector<int> turtle = makeSingleTurtle(20);
        const DisorderMetrics dm = computeDisorderMetrics(turtle);
        std::vector<int> a = turtle, b = turtle, c = turtle;
        const AlgoStats ins = measureInsertionSort(a);
        const AlgoStats bub = measureBubbleEarlyExit(b);
        const AlgoStats bubLast = measureBubbleLastSwap(c);

        std::cout << "=== TRACE 2: Single Turtle [2..20, 1] (N=20, I=" << dm.inversions
                  << ", k=" << dm.maxDisplacement << ") ===\n";
        printComparisonRow("Insertion Sort", ins);
        printComparisonRow("Bubble (Early-Exit)", bub);
        printComparisonRow("Bubble (Last-Swap)", bubLast);
        std::cout << "\n";
    }
}

void runSelfTests() {
    // Test 1: Adjacent-perturbed array (N=10: {1,2,4,3,5,6,7,9,8,10})
    const std::vector<int> nearly = {1, 2, 4, 3, 5, 6, 7, 9, 8, 10};
    const DisorderMetrics dm1 = computeDisorderMetrics(nearly);
    assert(dm1.inversions == 2);
    assert(dm1.maxDisplacement == 1);

    std::vector<int> a1 = nearly, b1 = nearly, c1 = nearly, d1 = nearly, e1 = nearly;
    const AlgoStats sIns = measureInsertionSort(a1);
    const AlgoStats sBub = measureBubbleEarlyExit(b1);
    const AlgoStats sLast = measureBubbleLastSwap(c1);
    sortKSortedWithMinHeap(d1, dm1.maxDisplacement);
    hybridMergeInsertionSort(e1, 4);

    const std::vector<int> expected1 = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    assert(a1 == expected1 && b1 == expected1 && c1 == expected1 &&
           d1 == expected1 && e1 == expected1);

    // Insertion sort does <= (N - 1) + I comparisons, and shifts == I
    assert(sIns.swapsOrShifts == dm1.inversions);
    assert(sIns.comparisons <= (nearly.size() - 1) + dm1.inversions);
    assert(sIns.writes < sBub.writes);
    assert(sLast.comparisons <= sBub.comparisons);

    // Test 2: Single turtle [2..25, 1] — Insertion Sort beats Bubble Sort dramatically
    const std::vector<int> turtle = makeSingleTurtle(25);
    const DisorderMetrics dm2 = computeDisorderMetrics(turtle);
    assert(dm2.inversions == 24);
    assert(dm2.maxDisplacement == 24);

    std::vector<int> ta = turtle, tb = turtle;
    const AlgoStats tIns = measureInsertionSort(ta);
    const AlgoStats tBub = measureBubbleEarlyExit(tb);
    assert(ta == tb);
    assert(tIns.comparisons < tBub.comparisons / 3);
    assert(tIns.writes < tBub.writes);

    // Test 3: k-sorted Min-Heap & Hybrid Merge-Insertion on larger shuffled-in-window input
    const std::vector<int> kSorted = {3, 1, 2, 6, 4, 5, 9, 7, 8, 12, 10, 11};
    const DisorderMetrics dm3 = computeDisorderMetrics(kSorted);
    assert(dm3.maxDisplacement == 2);
    std::vector<int> h1 = kSorted, h2 = kSorted;
    sortKSortedWithMinHeap(h1, 2);
    hybridMergeInsertionSort(h2, 4);
    std::vector<int> exp3 = kSorted;
    std::sort(exp3.begin(), exp3.end());
    assert(h1 == exp3 && h2 == exp3);
}

}  // namespace

int main() {
    runSelfTests();
    runTracedExamples();
    std::cout << "All H04 insertion vs bubble nearly-sorted self-tests passed.\n";
    return 0;
}
