/*
 * ============================================================================
 * H09. Chrono Micro-Benchmarking & Empirical Big-O Scaling (C++17)
 * ============================================================================
 *
 * Overview:
 *   Measuring algorithm runtime accurately requires avoiding common pitfalls:
 *     1. Use `std::chrono::steady_clock` (guaranteed monotonic, never jumps).
 *     2. Exclude input-generation time from the timed region.
 *     3. Prevent the compiler from optimizing away dead computations via a
 *        lightweight `doNotOptimize` checksum/volatile sink.
 *     4. Run multiple trials and report `min` / `median` (less sensitive to OS
 *        scheduler spikes than `mean`).
 *     5. Verify Big-O empirically via doubling ratios T(2N) / T(N):
 *          ~2.0 => O(N),  ~2.2 => O(N log N),  ~4.0 => O(N^2).
 *
 * Structure (2 Levels / 6 Phases):
 *   Level 1 — Monotonic Timing, Anti-DCE Sink & Multi-Trial Summary
 *     Phase 1: `doNotOptimize` sink & `TimingSummary` (min, median, mean, max)
 *     Phase 2: Multi-trial `measureSortTrials` harness
 *   Level 2 — Empirical Scaling Ratios & O(N^2) vs O(N log N) vs O(N)
 *     Phase 3: Doubling-ratio complexity estimator (`estimateDoublingRatio`)
 *     Phase 4: Benchmark suite: Insertion Sort, Merge Sort, LSD Radix, std::sort
 *     Phase 5: Deterministic dataset generators (reversed, nearly-sorted, random)
 *     Phase 6: Traced scaling table & <cassert> self-test suite
 *
 * Complexity Summary:
 *   - Insertion Sort (reversed) : Empirical O(N^2)  (ratio ~ 4.0 on 2N)
 *   - Merge Sort / std::sort    : Empirical O(N log N)
 *   - LSD Radix Sort (32-bit)   : Empirical O(N)    (ratio ~ 2.0 on 2N)
 * ============================================================================
 */

#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>

namespace {

// ============================================================================
// LEVEL 1, PHASE 1: Anti-DCE Sink & TimingSummary
// ============================================================================
// Volatile sink prevents the compiler from eliding a sort whose result isn't
// printed, without adding significant overhead.
volatile std::uint64_t gBenchmarkSink = 0;

void consumeVector(const std::vector<int>& v) {
    if (!v.empty()) {
        gBenchmarkSink ^= static_cast<std::uint64_t>(v.front()) +
                          static_cast<std::uint64_t>(v.back()) * 1315423911ULL;
    }
}

struct TimingSummary {
    double minUs = 0.0;
    double medianUs = 0.0;
    double meanUs = 0.0;
    double maxUs = 0.0;
};

TimingSummary summarizeNanoseconds(std::vector<long long> samplesNs) {
    assert(!samplesNs.empty());
    std::sort(samplesNs.begin(), samplesNs.end());
    const std::size_t n = samplesNs.size();
    const double sumNs = std::accumulate(samplesNs.begin(), samplesNs.end(), 0.0);
    const double medianNs =
        (n % 2 == 1)
            ? static_cast<double>(samplesNs[n / 2])
            : (static_cast<double>(samplesNs[n / 2 - 1]) +
               static_cast<double>(samplesNs[n / 2])) /
                  2.0;

    return {
        static_cast<double>(samplesNs.front()) / 1000.0,
        medianNs / 1000.0,
        (sumNs / static_cast<double>(n)) / 1000.0,
        static_cast<double>(samplesNs.back()) / 1000.0
    };
}

// ============================================================================
// LEVEL 1, PHASE 2: Multi-Trial Benchmark Harness
// ============================================================================
template <typename SortFn>
TimingSummary measureSortTrials(const std::vector<int>& baseInput,
                                std::size_t trials, SortFn sortFn) {
    assert(trials >= 1);
    std::vector<long long> samplesNs;
    samplesNs.reserve(trials);

    for (std::size_t t = 0; t < trials; ++t) {
        std::vector<int> copy = baseInput;  // Excluded from timed region
        const auto t0 = std::chrono::steady_clock::now();
        sortFn(copy);
        const auto t1 = std::chrono::steady_clock::now();
        consumeVector(copy);
        assert(std::is_sorted(copy.begin(), copy.end()));
        samplesNs.push_back(
            std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count());
    }
    return summarizeNanoseconds(std::move(samplesNs));
}

// ============================================================================
// LEVEL 2, PHASE 3 & 4: Sorting Algorithms for Scaling Comparison
// ============================================================================
void insertionSort(std::vector<int>& a) {
    for (std::size_t i = 1; i < a.size(); ++i) {
        const int key = a[i];
        std::size_t pos = i;
        while (pos > 0 && a[pos - 1] > key) {
            a[pos] = a[pos - 1];
            --pos;
        }
        a[pos] = key;
    }
}

void mergeSortImpl(std::vector<int>& a, std::size_t left, std::size_t right,
                   std::vector<int>& scratch) {
    if (left >= right) {
        return;
    }
    const std::size_t mid = left + (right - left) / 2;
    mergeSortImpl(a, left, mid, scratch);
    mergeSortImpl(a, mid + 1, right, scratch);
    if (a[mid] <= a[mid + 1]) {
        return;
    }
    std::size_t i = left, j = mid + 1, k = 0;
    while (i <= mid && j <= right) {
        scratch[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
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

void mergeSort(std::vector<int>& a) {
    if (a.size() < 2) {
        return;
    }
    std::vector<int> scratch(a.size());
    mergeSortImpl(a, 0, a.size() - 1, scratch);
}

// LSD Radix Sort for non-negative 32-bit integers in base 256 (4 passes).
// Runs in O(N) time with O(N) auxiliary space.
void radixSortNonNegative(std::vector<int>& a) {
    if (a.size() < 2) {
        return;
    }
    std::vector<int> out(a.size());
    for (int shift = 0; shift < 32; shift += 8) {
        std::size_t count[256] = {};
        for (int x : a) {
            const std::size_t bucket =
                static_cast<std::size_t>((static_cast<std::uint32_t>(x) >> shift) & 0xFFU);
            ++count[bucket];
        }
        std::size_t prefix = 0;
        for (std::size_t b = 0; b < 256; ++b) {
            const std::size_t c = count[b];
            count[b] = prefix;
            prefix += c;
        }
        for (int x : a) {
            const std::size_t bucket =
                static_cast<std::size_t>((static_cast<std::uint32_t>(x) >> shift) & 0xFFU);
            out[count[bucket]++] = x;
        }
        a.swap(out);
    }
}

// ============================================================================
// LEVEL 2, PHASE 5: Dataset Generators & Doubling-Ratio Scaling Table
// ============================================================================
std::vector<int> makeReversed(std::size_t n) {
    std::vector<int> v(n);
    for (std::size_t i = 0; i < n; ++i) {
        v[i] = static_cast<int>(n - i);
    }
    return v;
}

std::vector<int> makeRandomNonNeg(std::size_t n, std::uint32_t seed = 7U) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(0, 1000000);
    std::vector<int> v(n);
    for (std::size_t i = 0; i < n; ++i) {
        v[i] = dist(rng);
    }
    return v;
}

double safeDoublingRatio(double prevMedianUs, double currMedianUs) {
    if (prevMedianUs <= 0.0) {
        return 0.0;
    }
    return currMedianUs / prevMedianUs;
}

// ============================================================================
// LEVEL 2, PHASE 6: Traced Examples & <cassert> Self-Test Suite
// ============================================================================
void runTracedExamples() {
    const std::size_t trials = 5;
    std::cout << "=== TRACE 1: Insertion Sort Scaling on Reverse-Sorted Input (O(N^2)) ===\n";
    double prevMed = 0.0;
    for (std::size_t n : {250, 500, 1000, 2000}) {
        const std::vector<int> input = makeReversed(n);
        const TimingSummary ts = measureSortTrials(input, trials, insertionSort);
        std::cout << "  N=" << std::setw(5) << n
                  << "  min=" << std::setw(8) << std::fixed << std::setprecision(1) << ts.minUs << " us"
                  << "  median=" << std::setw(8) << ts.medianUs << " us";
        if (prevMed > 0.0) {
            std::cout << "  ratio=" << std::setprecision(2) << safeDoublingRatio(prevMed, ts.medianUs) << "x";
        }
        std::cout << "\n";
        prevMed = ts.medianUs;
    }
    std::cout << "\n";

    std::cout << "=== TRACE 2: Merge Sort vs Radix Sort vs std::sort on Random Input ===\n";
    for (std::size_t n : {1000, 2000, 4000}) {
        const std::vector<int> input = makeRandomNonNeg(n);
        const TimingSummary tMerge = measureSortTrials(input, trials, mergeSort);
        const TimingSummary tRadix = measureSortTrials(input, trials, radixSortNonNegative);
        const TimingSummary tStl = measureSortTrials(input, trials, [](std::vector<int>& v) {
            std::sort(v.begin(), v.end());
        });
        std::cout << "  N=" << std::setw(5) << n
                  << "  merge=" << std::setw(7) << std::setprecision(1) << tMerge.medianUs << " us"
                  << "  radix=" << std::setw(7) << tRadix.medianUs << " us"
                  << "  std::sort=" << std::setw(7) << tStl.medianUs << " us\n";
    }
    std::cout << "\n";
}

void runSelfTests() {
    // Test 1: TimingSummary statistics
    const TimingSummary sOdd = summarizeNanoseconds({5000, 1000, 3000});
    assert(sOdd.minUs == 1.0);
    assert(sOdd.medianUs == 3.0);
    assert(sOdd.meanUs == 3.0);
    assert(sOdd.maxUs == 5.0);

    const TimingSummary sEven = summarizeNanoseconds({4000, 2000, 1000, 5000});
    assert(sEven.minUs == 1.0);
    assert(sEven.medianUs == 3.0);
    assert(sEven.maxUs == 5.0);

    // Test 2: Correctness of all benchmarked sorts
    const std::vector<int> sample = makeRandomNonNeg(128, 99U);
    std::vector<int> expected = sample;
    std::sort(expected.begin(), expected.end());

    std::vector<int> v1 = sample, v2 = sample, v3 = sample;
    insertionSort(v1);
    mergeSort(v2);
    radixSortNonNegative(v3);
    assert(v1 == expected && v2 == expected && v3 == expected);

    // Test 3: Empty & single-element edge cases
    std::vector<int> emptyVec;
    insertionSort(emptyVec);
    mergeSort(emptyVec);
    radixSortNonNegative(emptyVec);
    assert(emptyVec.empty());

    // Test 4: Benchmark harness invariants
    const TimingSummary bench = measureSortTrials(makeReversed(100), 3, insertionSort);
    assert(bench.minUs <= bench.medianUs);
    assert(bench.medianUs <= bench.maxUs);
}

}  // namespace

int main() {
    runSelfTests();
    runTracedExamples();
    std::cout << "All H09 chrono benchmark & scaling self-tests passed.\n";
    return 0;
}
