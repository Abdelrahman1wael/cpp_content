/*
 * ============================================================================
 * H01. Bubble Sort, Early Exit, Last-Swap Bound & Cocktail Shaker (C++17)
 * ============================================================================
 *
 * Overview:
 *   Bubble sort repeatedly compares adjacent elements and swaps out-of-order
 *   pairs so that the largest unsorted element "bubbles" to the right end on
 *   each pass. Although O(N^2) in the worst case, it is stable, in-place
 *   (O(1) auxiliary space), adaptive (O(N) on already-sorted input), and
 *   provides a clean introduction to inversion counts and pass-bound pruning.
 *
 * Structure (2 Levels / 6 Phases):
 *   Level 1 — Core Bubble Sort & Inversion Telemetry
 *     Phase 1: Standard early-exit bubble sort
 *     Phase 2: Instrumented bubble sort (passes, comparisons, swaps == inversions)
 *   Level 2 — Optimizations, Bidirectional Variants & Stability
 *     Phase 3: Last-swap-position boundary optimization (skips sorted tails)
 *     Phase 4: Bidirectional Cocktail Shaker Sort (handles "turtles" fast)
 *     Phase 5: Generic comparator-based bubble sort (stability) & odd-even sort
 *     Phase 6: Step-by-step traced examples & <cassert> self-test suite
 *
 * Complexity Summary:
 *   - Worst / Average Time : O(N^2) comparisons and swaps
 *   - Best Time (sorted)   : O(N) comparisons, 0 swaps (via early exit)
 *   - Auxiliary Space      : O(1) in-place
 *   - Stability            : Stable (strict `>` / `comp(right, left)` only)
 * ============================================================================
 */

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace {

struct SortStats {
    std::size_t passes = 0;
    std::size_t comparisons = 0;
    std::size_t swaps = 0;
};

struct Item {
    int key;
    int originalIndex;
    bool operator==(const Item& other) const {
        return key == other.key && originalIndex == other.originalIndex;
    }
};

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
// LEVEL 1, PHASE 1: Standard Early-Exit Bubble Sort
// ============================================================================
// After pass `i`, the last `i + 1` elements are in their final sorted positions.
// If an entire pass performs zero swaps, the array is already sorted -> break.
void bubbleSortEarlyExit(std::vector<int>& a) {
    const std::size_t n = a.size();
    for (std::size_t i = 0; i + 1 < n; ++i) {
        bool swapped = false;
        for (std::size_t j = 0; j + 1 < n - i; ++j) {
            if (a[j] > a[j + 1]) {
                std::swap(a[j], a[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

// ============================================================================
// LEVEL 1, PHASE 2: Instrumented Bubble Sort (Swaps == Inversion Count)
// ============================================================================
// Every adjacent swap removes exactly 1 inversion (a pair (i < j) with a[i] > a[j]).
// Therefore, total swaps performed by bubble sort == total inversions in input.
SortStats bubbleSortWithStats(std::vector<int>& a) {
    SortStats stats;
    const std::size_t n = a.size();
    for (std::size_t i = 0; i + 1 < n; ++i) {
        bool swapped = false;
        ++stats.passes;
        for (std::size_t j = 0; j + 1 < n - i; ++j) {
            ++stats.comparisons;
            if (a[j] > a[j + 1]) {
                std::swap(a[j], a[j + 1]);
                ++stats.swaps;
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
    return stats;
}

// Brute-force O(N^2) inversion counter for verification in tests.
std::size_t countInversions(const std::vector<int>& a) {
    std::size_t inv = 0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        for (std::size_t j = i + 1; j < a.size(); ++j) {
            if (a[i] > a[j]) {
                ++inv;
            }
        }
    }
    return inv;
}

// ============================================================================
// LEVEL 2, PHASE 3: Last-Swap-Position Boundary Optimization
// ============================================================================
// If the last swap in a pass occurred at index `j` (between j and j+1), then
// everything from index `j + 1` to the end is already in its final sorted order.
// Shrinking `limit` to `lastSwap` skips sorted tails in fewer comparisons.
SortStats bubbleSortLastSwap(std::vector<int>& a) {
    SortStats stats;
    if (a.size() < 2) {
        return stats;
    }

    std::size_t limit = a.size() - 1;
    while (limit > 0) {
        std::size_t lastSwap = 0;
        ++stats.passes;
        for (std::size_t j = 0; j < limit; ++j) {
            ++stats.comparisons;
            if (a[j] > a[j + 1]) {
                std::swap(a[j], a[j + 1]);
                ++stats.swaps;
                lastSwap = j;
            }
        }
        limit = lastSwap;
    }
    return stats;
}

// ============================================================================
// LEVEL 2, PHASE 4: Bidirectional Cocktail Shaker Sort
// ============================================================================
// Standard bubble sort moves large elements right quickly ("rabbits") but moves
// small elements left only 1 step per pass ("turtles").
// Cocktail shaker alternates left->right and right->left sweeps, tracking the
// last swap index on both ends to shrink [start, end] aggressively.
SortStats cocktailShakerSort(std::vector<int>& a) {
    SortStats stats;
    if (a.size() < 2) {
        return stats;
    }

    std::size_t start = 0;
    std::size_t end = a.size() - 1;

    while (start < end) {
        std::size_t newEnd = start;
        ++stats.passes;
        for (std::size_t i = start; i < end; ++i) {
            ++stats.comparisons;
            if (a[i] > a[i + 1]) {
                std::swap(a[i], a[i + 1]);
                ++stats.swaps;
                newEnd = i;
            }
        }
        end = newEnd;
        if (start >= end) {
            break;
        }

        std::size_t newStart = end;
        ++stats.passes;
        for (std::size_t i = end; i > start; --i) {
            ++stats.comparisons;
            if (a[i - 1] > a[i]) {
                std::swap(a[i - 1], a[i]);
                ++stats.swaps;
                newStart = i - 1;
            }
        }
        start = newStart + 1;
    }
    return stats;
}

// ============================================================================
// LEVEL 2, PHASE 5: Generic Comparator Bubble Sort (Stability) & Odd-Even Sort
// ============================================================================
// Swapping only when `comp(a[j + 1], a[j])` is true ensures equal elements
// (where neither `comp(x, y)` nor `comp(y, x)` holds) never cross each other.
template <typename T, typename Compare = std::less<T>>
void bubbleSortGeneric(std::vector<T>& a, Compare comp = Compare{}) {
    const std::size_t n = a.size();
    for (std::size_t i = 0; i + 1 < n; ++i) {
        bool swapped = false;
        for (std::size_t j = 0; j + 1 < n - i; ++j) {
            if (comp(a[j + 1], a[j])) {
                std::swap(a[j], a[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

// Odd-Even Transposition Sort ("brick sort"): alternates comparing (1,2),(3,4)...
// and (0,1),(2,3)... — a parallel-friendly sibling of bubble sort.
void oddEvenSort(std::vector<int>& a) {
    const std::size_t n = a.size();
    bool sorted = false;
    while (!sorted) {
        sorted = true;
        for (std::size_t i = 1; i + 1 < n; i += 2) {
            if (a[i] > a[i + 1]) {
                std::swap(a[i], a[i + 1]);
                sorted = false;
            }
        }
        for (std::size_t i = 0; i + 1 < n; i += 2) {
            if (a[i] > a[i + 1]) {
                std::swap(a[i], a[i + 1]);
                sorted = false;
            }
        }
    }
}

// ============================================================================
// LEVEL 2, PHASE 6: Traced Examples & <cassert> Self-Test Suite
// ============================================================================
void runTracedExamples() {
    std::cout << "=== TRACE 1: Pass-by-Pass Early-Exit Bubble Sort ===\n";
    std::vector<int> v1 = {5, 1, 4, 2, 8};
    std::cout << "  Initial: ";
    printVector(v1);
    std::cout << " (inversions = " << countInversions(v1) << ")\n";

    for (std::size_t i = 0; i + 1 < v1.size(); ++i) {
        bool swapped = false;
        int passSwaps = 0;
        for (std::size_t j = 0; j + 1 < v1.size() - i; ++j) {
            if (v1[j] > v1[j + 1]) {
                std::swap(v1[j], v1[j + 1]);
                swapped = true;
                ++passSwaps;
            }
        }
        std::cout << "  After pass " << (i + 1) << " (swaps=" << passSwaps << "): ";
        printVector(v1);
        std::cout << "\n";
        if (!swapped) {
            std::cout << "  -> Early exit! No swaps on pass " << (i + 1) << ".\n";
            break;
        }
    }
    std::cout << "\n";

    std::cout << "=== TRACE 2: Turtle Element Comparison (Standard vs Cocktail) ===\n";
    const std::vector<int> turtle = {2, 3, 4, 5, 6, 7, 1};
    std::vector<int> a = turtle;
    std::vector<int> b = turtle;
    std::vector<int> c = turtle;
    const SortStats sBasic = bubbleSortWithStats(a);
    const SortStats sLast = bubbleSortLastSwap(b);
    const SortStats sCocktail = cocktailShakerSort(c);

    std::cout << "  Input: ";
    printVector(turtle);
    std::cout << "\n";
    std::cout << "  Early-Exit Bubble : passes=" << sBasic.passes
              << ", comparisons=" << sBasic.comparisons
              << ", swaps=" << sBasic.swaps << "\n";
    std::cout << "  Last-Swap Bubble  : passes=" << sLast.passes
              << ", comparisons=" << sLast.comparisons
              << ", swaps=" << sLast.swaps << "\n";
    std::cout << "  Cocktail Shaker   : passes=" << sCocktail.passes
              << ", comparisons=" << sCocktail.comparisons
              << ", swaps=" << sCocktail.swaps << "\n\n";
}

void runSelfTests() {
    // Test 1: Empty & single-element arrays
    std::vector<int> emptyVec;
    bubbleSortEarlyExit(emptyVec);
    assert(emptyVec.empty());
    assert(cocktailShakerSort(emptyVec).swaps == 0);
    assert(bubbleSortLastSwap(emptyVec).swaps == 0);

    std::vector<int> single = {42};
    bubbleSortEarlyExit(single);
    assert(single == std::vector<int>{42});

    // Test 2: Already sorted input -> O(N) early exit (1 pass, 0 swaps)
    std::vector<int> sorted = {1, 2, 3, 4, 5, 6};
    const SortStats sortedStats = bubbleSortWithStats(sorted);
    assert(sortedStats.passes == 1);
    assert(sortedStats.comparisons == 5);
    assert(sortedStats.swaps == 0);

    // Test 3: Swaps == Inversion count across all variants
    const std::vector<int> sample = {78, 65, 84, 71, 90, 62};
    const std::size_t expectedInv = countInversions(sample);
    std::vector<int> expectedSorted = sample;
    std::sort(expectedSorted.begin(), expectedSorted.end());

    std::vector<int> v1 = sample, v2 = sample, v3 = sample, v4 = sample, v5 = sample;
    bubbleSortEarlyExit(v1);
    const SortStats st2 = bubbleSortWithStats(v2);
    const SortStats st3 = bubbleSortLastSwap(v3);
    const SortStats st4 = cocktailShakerSort(v4);
    oddEvenSort(v5);

    assert(v1 == expectedSorted);
    assert(v2 == expectedSorted && st2.swaps == expectedInv);
    assert(v3 == expectedSorted && st3.swaps == expectedInv);
    assert(v4 == expectedSorted && st4.swaps == expectedInv);
    assert(v5 == expectedSorted);

    // Test 4: Reverse-sorted input (maximum inversions = N*(N-1)/2)
    std::vector<int> rev = {5, 4, 3, 2, 1};
    const SortStats revStats = bubbleSortWithStats(rev);
    assert(rev == (std::vector<int>{1, 2, 3, 4, 5}));
    assert(revStats.swaps == 10);

    // Test 5: Stability check with duplicate keys
    std::vector<Item> items = {{2, 0}, {1, 1}, {2, 2}, {1, 3}, {2, 4}};
    bubbleSortGeneric(items, [](const Item& lhs, const Item& rhs) {
        return lhs.key < rhs.key;
    });
    const std::vector<Item> expectedItems = {{1, 1}, {1, 3}, {2, 0}, {2, 2}, {2, 4}};
    assert(items == expectedItems);
}

}  // namespace

int main() {
    runSelfTests();
    runTracedExamples();
    std::cout << "All H01 bubble sort self-tests passed.\n";
    return 0;
}
