/*
 * ============================================================================
 * H08. Sorting Metrics Instrumentation & Tracked<T> Proxy (C++17)
 * ============================================================================
 *
 * Overview:
 *   Comparing sorting algorithms purely by wall-clock time can be noisy for
 *   small N or cache effects. Counting *exact* comparisons, element moves/
 *   writes, and swaps exposes each algorithm's true asymptotic behavior:
 *     - Selection Sort : always N*(N-1)/2 comparisons, at most N - 1 swaps!
 *     - Bubble Sort    : N*(N-1)/2 worst comparisons, swaps == inversions I
 *     - Insertion Sort : O(N + I) comparisons and shifts
 *     - Merge Sort     : O(N log N) comparisons regardless of input order
 *
 *   Instead of duplicating every STL algorithm to add counters, we can wrap
 *   elements in `Tracked<T>` (overloading `<`, copy, and move operations) to
 *   instrument `std::sort`, `std::stable_sort`, `std::nth_element`, etc.
 *
 * Structure (2 Levels / 6 Phases):
 *   Level 1 — Manual Instrumentation & Closed-Form Bounds
 *     Phase 1: Manual `SortMetrics` on Bubble, Selection, Insertion, Merge Sort
 *     Phase 2: Exact inversion count & closed-form bound verification
 *   Level 2 — Non-Invasive `Tracked<T>` Wrapper & Benchmark Matrix
 *     Phase 3: `Tracked<T>` proxy type for instrumenting STL sorts
 *     Phase 4: Deterministic input generators (sorted, reversed, nearly, random)
 *     Phase 5: Multi-algorithm comparison table with `std::chrono` timing
 *     Phase 6: Step-by-step traced examples & <cassert> self-test suite
 *
 * Complexity Summary:
 *   - Bubble / Selection / Insertion : O(N^2) worst; Insertion O(N) on sorted
 *   - Merge / std::sort / stable_sort: O(N log N) comparisons
 * ============================================================================
 */

#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace {

struct SortMetrics {
    long long comparisons = 0;
    long long writes = 0;
    long long swaps = 0;
};

// ============================================================================
// LEVEL 1, PHASE 1: Manually Instrumented Sorting Algorithms
// ============================================================================
SortMetrics bubbleSortEarlyMetrics(std::vector<int> a) {
    SortMetrics m;
    const std::size_t n = a.size();
    for (std::size_t i = 0; i + 1 < n; ++i) {
        bool swapped = false;
        for (std::size_t j = 0; j + 1 < n - i; ++j) {
            ++m.comparisons;
            if (a[j] > a[j + 1]) {
                std::swap(a[j], a[j + 1]);
                ++m.swaps;
                m.writes += 3;
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
    return m;
}

// Selection Sort: always N*(N-1)/2 comparisons, but at most N - 1 swaps!
// Useful when writes/swaps are far more expensive than comparisons.
SortMetrics selectionSortMetrics(std::vector<int> a) {
    SortMetrics m;
    const std::size_t n = a.size();
    for (std::size_t i = 0; i + 1 < n; ++i) {
        std::size_t minIdx = i;
        for (std::size_t j = i + 1; j < n; ++j) {
            ++m.comparisons;
            if (a[j] < a[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            std::swap(a[i], a[minIdx]);
            ++m.swaps;
            m.writes += 3;
        }
    }
    return m;
}

SortMetrics insertionSortMetrics(std::vector<int> a) {
    SortMetrics m;
    const std::size_t n = a.size();
    for (std::size_t i = 1; i < n; ++i) {
        const int key = a[i];
        std::size_t pos = i;
        while (pos > 0) {
            ++m.comparisons;
            if (a[pos - 1] > key) {
                a[pos] = a[pos - 1];
                ++m.writes;
                ++m.swaps;  // Count each shift as 1 displacement step
                --pos;
            } else {
                break;
            }
        }
        if (pos != i) {
            a[pos] = key;
            ++m.writes;
        }
    }
    return m;
}

void mergeSortMetricsImpl(std::vector<int>& a, std::size_t left, std::size_t right,
                          std::vector<int>& scratch, SortMetrics& m) {
    if (left >= right) {
        return;
    }
    const std::size_t mid = left + (right - left) / 2;
    mergeSortMetricsImpl(a, left, mid, scratch, m);
    mergeSortMetricsImpl(a, mid + 1, right, scratch, m);

    std::size_t i = left;
    std::size_t j = mid + 1;
    std::size_t k = 0;
    while (i <= mid && j <= right) {
        ++m.comparisons;
        if (a[i] <= a[j]) {
            scratch[k++] = a[i++];
        } else {
            scratch[k++] = a[j++];
        }
        ++m.writes;
    }
    while (i <= mid) {
        scratch[k++] = a[i++];
        ++m.writes;
    }
    while (j <= right) {
        scratch[k++] = a[j++];
        ++m.writes;
    }
    for (std::size_t idx = 0; idx < k; ++idx) {
        a[left + idx] = scratch[idx];
        ++m.writes;
    }
}

SortMetrics mergeSortMetrics(std::vector<int> a) {
    SortMetrics m;
    if (a.size() < 2) {
        return m;
    }
    std::vector<int> scratch(a.size());
    mergeSortMetricsImpl(a, 0, a.size() - 1, scratch, m);
    return m;
}

// ============================================================================
// LEVEL 1, PHASE 2: Exact Inversion Counter for Bound Verification
// ============================================================================
long long countInversions(const std::vector<int>& a) {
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

// ============================================================================
// LEVEL 2, PHASE 3: Non-Invasive `Tracked<T>` Wrapper for STL Algorithms
// ============================================================================
// Wraps a value `T` and holds a pointer to an external `SortMetrics` struct.
// Every `<` comparison, copy, and move increments the shared counters, letting
// us instrument `std::sort`, `std::stable_sort`, `std::nth_element`, etc.
template <typename T>
class Tracked {
public:
    Tracked() = default;
    Tracked(T val, SortMetrics* metrics) : value_(std::move(val)), metrics_(metrics) {}

    Tracked(const Tracked& other) : value_(other.value_), metrics_(other.metrics_) {
        if (metrics_ != nullptr) {
            ++metrics_->writes;
        }
    }

    Tracked(Tracked&& other) noexcept
        : value_(std::move(other.value_)), metrics_(other.metrics_) {
        if (metrics_ != nullptr) {
            ++metrics_->writes;
        }
    }

    Tracked& operator=(const Tracked& other) {
        if (this != &other) {
            value_ = other.value_;
            metrics_ = other.metrics_;
            if (metrics_ != nullptr) {
                ++metrics_->writes;
            }
        }
        return *this;
    }

    Tracked& operator=(Tracked&& other) noexcept {
        if (this != &other) {
            value_ = std::move(other.value_);
            metrics_ = other.metrics_;
            if (metrics_ != nullptr) {
                ++metrics_->writes;
            }
        }
        return *this;
    }

    bool operator<(const Tracked& other) const {
        if (metrics_ != nullptr) {
            ++metrics_->comparisons;
        }
        return value_ < other.value_;
    }

    const T& get() const { return value_; }

private:
    T value_{};
    SortMetrics* metrics_ = nullptr;
};

template <typename StlSortFn>
SortMetrics instrumentStlSort(const std::vector<int>& input, StlSortFn sortFn) {
    SortMetrics m;
    std::vector<Tracked<int>> wrapped;
    wrapped.reserve(input.size());
    for (int x : input) {
        wrapped.emplace_back(x, &m);
    }
    // Reset writes from initial construction so we only measure the sort itself.
    m.writes = 0;
    sortFn(wrapped.begin(), wrapped.end());
    assert(std::is_sorted(wrapped.begin(), wrapped.end()));
    return m;
}

// ============================================================================
// LEVEL 2, PHASE 4: Deterministic Input Distributions
// ============================================================================
std::vector<int> makeSorted(std::size_t n) {
    std::vector<int> v(n);
    for (std::size_t i = 0; i < n; ++i) {
        v[i] = static_cast<int>(i);
    }
    return v;
}

std::vector<int> makeReversed(std::size_t n) {
    std::vector<int> v(n);
    for (std::size_t i = 0; i < n; ++i) {
        v[i] = static_cast<int>(n - i);
    }
    return v;
}

std::vector<int> makeNearlySorted(std::size_t n) {
    std::vector<int> v = makeSorted(n);
    for (std::size_t i = 1; i + 1 < n; i += 5) {
        std::swap(v[i], v[i + 1]);
    }
    return v;
}

std::vector<int> makeRandom(std::size_t n, std::uint32_t seed = 42U) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(0, static_cast<int>(n * 2));
    std::vector<int> v(n);
    for (std::size_t i = 0; i < n; ++i) {
        v[i] = dist(rng);
    }
    return v;
}

// ============================================================================
// LEVEL 2, PHASE 5: Multi-Algorithm Comparison Table + Timing
// ============================================================================
void printMetricsRow(const std::string& name, const SortMetrics& m, long long us) {
    std::cout << "  " << std::left << std::setw(18) << name
              << "comps=" << std::setw(7) << m.comparisons
              << "writes=" << std::setw(7) << m.writes
              << "swaps=" << std::setw(6) << m.swaps
              << "time=" << us << " us\n";
}

void benchmarkDistribution(const std::string& label, const std::vector<int>& data) {
    std::cout << "=== " << label << " (N=" << data.size()
              << ", inversions=" << countInversions(data) << ") ===\n";

    auto runTimed = [&](const std::string& algoName, auto fn) {
        const auto t0 = std::chrono::steady_clock::now();
        const SortMetrics m = fn();
        const auto t1 = std::chrono::steady_clock::now();
        const long long us =
            std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();
        printMetricsRow(algoName, m, us);
    };

    runTimed("Bubble (Early)", [&] { return bubbleSortEarlyMetrics(data); });
    runTimed("Selection Sort", [&] { return selectionSortMetrics(data); });
    runTimed("Insertion Sort", [&] { return insertionSortMetrics(data); });
    runTimed("Merge Sort", [&] { return mergeSortMetrics(data); });
    runTimed("std::sort", [&] {
        return instrumentStlSort(data, [](auto b, auto e) { std::sort(b, e); });
    });
    runTimed("std::stable_sort", [&] {
        return instrumentStlSort(data, [](auto b, auto e) { std::stable_sort(b, e); });
    });
    std::cout << "\n";
}

// ============================================================================
// LEVEL 2, PHASE 6: Traced Examples & <cassert> Self-Test Suite
// ============================================================================
void runTracedExamples() {
    const std::size_t n = 40;
    benchmarkDistribution("Sorted", makeSorted(n));
    benchmarkDistribution("Nearly Sorted", makeNearlySorted(n));
    benchmarkDistribution("Reversed", makeReversed(n));
    benchmarkDistribution("Random (seed=42)", makeRandom(n, 42U));
}

void runSelfTests() {
    // Test 1: Reverse-sorted {5, 4, 3, 2, 1} -> N*(N-1)/2 = 10 swaps & comparisons
    const std::vector<int> rev5 = {5, 4, 3, 2, 1};
    const SortMetrics bRev = bubbleSortEarlyMetrics(rev5);
    const SortMetrics iRev = insertionSortMetrics(rev5);
    const SortMetrics sRev = selectionSortMetrics(rev5);

    assert(bRev.comparisons == 10 && bRev.swaps == 10);
    assert(iRev.comparisons == 10 && iRev.swaps == 10);
    // Selection sort does 10 comparisons, but only 2 swaps on {5,4,3,2,1}!
    assert(sRev.comparisons == 10 && sRev.swaps <= 4);

    // Test 2: Already-sorted array of size 12 -> Bubble & Insertion do N-1 comps, 0 swaps
    const std::vector<int> sorted12 = makeSorted(12);
    const SortMetrics bSort = bubbleSortEarlyMetrics(sorted12);
    const SortMetrics iSort = insertionSortMetrics(sorted12);
    const SortMetrics sSort = selectionSortMetrics(sorted12);
    assert(bSort.comparisons == 11 && bSort.swaps == 0);
    assert(iSort.comparisons == 11 && iSort.swaps == 0);
    assert(sSort.comparisons == 66 && sSort.swaps == 0);

    // Test 3: Random array invariants: swaps/shifts == inversions for Bubble & Insertion
    const std::vector<int> rnd = makeRandom(25, 123U);
    const long long inv = countInversions(rnd);
    assert(bubbleSortEarlyMetrics(rnd).swaps == inv);
    assert(insertionSortMetrics(rnd).swaps == inv);
    assert(selectionSortMetrics(rnd).swaps <= 24);

    // Test 4: Tracked<int> instruments std::sort & std::stable_sort without altering order
    const SortMetrics stlM =
        instrumentStlSort(rnd, [](auto b, auto e) { std::sort(b, e); });
    const SortMetrics stableM =
        instrumentStlSort(rnd, [](auto b, auto e) { std::stable_sort(b, e); });
    assert(stlM.comparisons > 0 && stlM.writes > 0);
    assert(stableM.comparisons > 0);
}

}  // namespace

int main() {
    runSelfTests();
    runTracedExamples();
    std::cout << "All H08 sort metrics instrumentation self-tests passed.\n";
    return 0;
}
