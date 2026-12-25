// ============================================================================
// D02. Frequency Histograms — Binning, O(K) Percentiles, H-Index & Rel-Sort
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> D Prefix & Suffix
// Standard: C++17 (<algorithm>, <array>, <cassert>, <cstddef>, <iomanip>, <iostream>, <sstream>, <string>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Discrete & Binned Histograms + Scaled Rendering
//     Phase 1: Bounded Score Histogram & Scaled ASCII Bar Renderer
//     Phase 2: Equal-Width Binned Histogram (`[lo..hi)` Buckets)
//
//   LEVEL 2 — Histogram Statistics, O(N) H-Index & Relative Sort
//     Phase 3: Streaming Mean, Median & Percentile in O(K) (10^9-Sample Safe!)
//     Phase 4: O(N) H-Index via Capped Frequency Bucketing
//     Phase 5: Relative Sort Array in O(N + K) Time
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Histogram median / percentile : O(K) where K = domain size (O(1) for [0..100])
//   - H-Index / Relative Sort       : O(N + K) time
// ============================================================================

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: DISCRETE HISTOGRAM & SCALED ASCII RENDERER
// ============================================================================

// [SIMPLE-1] Build histogram for scores in `[0..maxScore]`.
std::vector<int> buildScoreHistogram(const std::vector<int>& scores, int maxScore) {
    assert(maxScore >= 0);
    std::vector<int> freq(static_cast<size_t>(maxScore) + 1, 0);
    for (int s : scores) {
        if (s >= 0 && s <= maxScore) {
            ++freq[static_cast<size_t>(s)];
        }
    }
    return freq;
}

// [SIMPLE-2] Render histogram rows `[minScore..maxScore]`, scaling bars to fit
// `maxBarWidth` if the peak count exceeds `maxBarWidth`.
std::string renderHistogram(const std::vector<int>& freq, int minScore,
                            int maxScore, int maxBarWidth = 20) {
    int peak = 0;
    for (int s = minScore; s <= maxScore; ++s) {
        if (s >= 0 && s < static_cast<int>(freq.size())) {
            peak = std::max(peak, freq[static_cast<size_t>(s)]);
        }
    }
    std::ostringstream oss;
    for (int s = minScore; s <= maxScore; ++s) {
        int cnt = (s >= 0 && s < static_cast<int>(freq.size()))
                      ? freq[static_cast<size_t>(s)]
                      : 0;
        int stars = (peak > maxBarWidth && peak > 0)
                        ? (cnt * maxBarWidth) / peak
                        : cnt;
        oss << s << ": " << std::string(static_cast<size_t>(stars), '*')
            << " (" << cnt << ")\n";
    }
    return oss.str();
}

// ============================================================================
// LEVEL 1 — PHASE 2: EQUAL-WIDTH BINNED HISTOGRAM
// ============================================================================
// Useful when raw values span `[0..100]` and we want 5-bucket or 10-bucket
// summaries (e.g., `[0..19], [20..39], ..., [80..100]`).

class BinnedHistogram {
public:
    BinnedHistogram(int minVal, int binWidth, size_t numBins)
        : minVal_(minVal), binWidth_(binWidth), bins_(numBins, 0) {
        assert(binWidth > 0 && numBins > 0);
    }

    void add(int value) {
        if (value < minVal_) return;
        size_t idx = static_cast<size_t>((value - minVal_) / binWidth_);
        if (idx >= bins_.size()) idx = bins_.size() - 1; // Clamp top bin
        ++bins_[idx];
    }

    int binCount(size_t binIdx) const {
        assert(binIdx < bins_.size());
        return bins_[binIdx];
    }

    size_t numBins() const { return bins_.size(); }

private:
    int minVal_;
    int binWidth_;
    std::vector<int> bins_;
};

// ============================================================================
// LEVEL 2 — PHASE 3: O(K) MEDIAN & PERCENTILES ON MASSIVE STREAMS
// ============================================================================
// Suppose a sensor emits 10^9 integer samples in `[0 .. 255]`.
// Storing all 10^9 samples in a `std::vector` would take 4 GB of RAM!
// Storing a 256-bucket `std::array<long long, 256>` takes ONLY 2 KB of RAM,
// inserts in O(1), and computes exact `min`, `max`, `mean`, `median`, and ANY
// `percentile` in O(256) = O(1) time regardless of stream length!
// (Classic LeetCode 1093: "Statistics from a Large Sample".)

class BoundedHistogramStats {
public:
    static constexpr int MAX_VAL = 255;

    void addSample(int x, long long count = 1) {
        assert(x >= 0 && x <= MAX_VAL && count >= 0);
        freq_[static_cast<size_t>(x)] += count;
        totalCount_ += count;
        totalSum_ += static_cast<long long>(x) * count;
    }

    int minSample() const {
        assert(totalCount_ > 0);
        for (int v = 0; v <= MAX_VAL; ++v) {
            if (freq_[static_cast<size_t>(v)] > 0) return v;
        }
        return 0;
    }

    int maxSample() const {
        assert(totalCount_ > 0);
        for (int v = MAX_VAL; v >= 0; --v) {
            if (freq_[static_cast<size_t>(v)] > 0) return v;
        }
        return 0;
    }

    double mean() const {
        assert(totalCount_ > 0);
        return static_cast<double>(totalSum_) / static_cast<double>(totalCount_);
    }

    // Find the 1-indexed `k`-th smallest value across the histogram in O(256).
    int kthValue(long long k) const {
        assert(k >= 1 && k <= totalCount_);
        long long seen = 0;
        for (int v = 0; v <= MAX_VAL; ++v) {
            seen += freq_[static_cast<size_t>(v)];
            if (seen >= k) return v;
        }
        return MAX_VAL;
    }

    double median() const {
        assert(totalCount_ > 0);
        if (totalCount_ % 2 == 1) {
            return static_cast<double>(kthValue(totalCount_ / 2 + 1));
        }
        int left = kthValue(totalCount_ / 2);
        int right = kthValue(totalCount_ / 2 + 1);
        return (static_cast<double>(left) + static_cast<double>(right)) / 2.0;
    }

    long long count() const { return totalCount_; }

private:
    std::array<long long, MAX_VAL + 1> freq_{};
    long long totalCount_ = 0;
    long long totalSum_ = 0;
};

// ============================================================================
// LEVEL 2 — PHASE 4: O(N) H-INDEX VIA CAPPED FREQUENCY BUCKETING
// ============================================================================
// Definition: A researcher has H-index `h` if at least `h` papers have `>= h`
// citations each (maximizing `h`).
// Why O(N) without sorting?
//   `h` can NEVER exceed `N = citations.size()`. So any paper with `c >= N`
//   citations can be clamped into bucket `buckets[N]`!
//   Then scan `h` from `N` down to `0`, accumulating `papers += buckets[h]`:
//   the first `h` where `papers >= h` is the exact H-index!

int computeHIndex(const std::vector<int>& citations) {
    const int n = static_cast<int>(citations.size());
    std::vector<int> buckets(static_cast<size_t>(n) + 1, 0);
    for (int c : citations) {
        int clamped = std::min(std::max(c, 0), n);
        ++buckets[static_cast<size_t>(clamped)];
    }

    int papers = 0;
    for (int h = n; h >= 0; --h) {
        papers += buckets[static_cast<size_t>(h)];
        if (papers >= h) return h;
    }
    return 0;
}

// ============================================================================
// LEVEL 2 — PHASE 5: RELATIVE SORT ARRAY IN O(N + K)
// ============================================================================
// Given `arr` (values in `[0..1000]`) and `order` (distinct elements):
// Sort `arr` so elements in `order` appear in `order`'s sequence, and all
// remaining elements appear at the end in ascending order!

std::vector<int> relativeSortBounded(const std::vector<int>& arr,
                                     const std::vector<int>& order,
                                     int maxVal = 1000) {
    std::vector<int> freq(static_cast<size_t>(maxVal) + 1, 0);
    for (int x : arr) {
        assert(x >= 0 && x <= maxVal);
        ++freq[static_cast<size_t>(x)];
    }

    std::vector<int> out;
    out.reserve(arr.size());
    for (int target : order) {
        while (freq[static_cast<size_t>(target)] > 0) {
            out.push_back(target);
            --freq[static_cast<size_t>(target)];
        }
    }
    for (int v = 0; v <= maxVal; ++v) {
        while (freq[static_cast<size_t>(v)] > 0) {
            out.push_back(v);
            --freq[static_cast<size_t>(v)];
        }
    }
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced Score Histogram ===\n";
    auto freq = buildScoreHistogram({5, 8, 6, 8, 9, 8, 7, 6}, 10);
    std::cout << renderHistogram(freq, 5, 10);

    std::cout << "\n=== Phase 6B: Traced H-Index ({3, 0, 6, 1, 5}, N=5) ===\n";
    // Buckets [0..5]: b[0]=1, b[1]=1, b[2]=0, b[3]=1, b[4]=0, b[5]=2 (5 & 6)
    // Scan downward:
    //   h=5: papers=2 (< 5)
    //   h=4: papers=2 (< 4)
    //   h=3: papers=2+1=3 (>= 3) -> H-Index = 3!
    std::cout << "  H-Index({3, 0, 6, 1, 5}) = "
              << computeHIndex({3, 0, 6, 1, 5}) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    auto freq = buildScoreHistogram({5, 8, 6, 8, 9, 8, 7, 6}, 10);
    assert(freq[8] == 3 && freq[6] == 2 && freq[10] == 0);

    BinnedHistogram bh(0, 20, 5); // [0..19], [20..39], [40..59], [60..79], [80+]
    for (int x : {5, 18, 22, 65, 99, 120}) bh.add(x);
    assert(bh.binCount(0) == 2 && bh.binCount(1) == 1 &&
           bh.binCount(3) == 1 && bh.binCount(4) == 2);

    // Phase 3 tests: BoundedHistogramStats (even & odd counts)
    BoundedHistogramStats st;
    st.addSample(10, 2);
    st.addSample(20, 1);
    st.addSample(30, 1);
    // Sorted samples: [10, 10, 20, 30] -> mean=17.5, median=(10+20)/2=15.0
    assert(st.minSample() == 10 && st.maxSample() == 30);
    assert(st.mean() == 17.5 && st.median() == 15.0);
    st.addSample(40, 1); // [10, 10, 20, 30, 40] -> median=20.0
    assert(st.median() == 20.0);

    // Phase 4 tests: H-Index
    assert(computeHIndex({3, 0, 6, 1, 5}) == 3);
    assert(computeHIndex({1, 3, 1}) == 1);
    assert(computeHIndex({0, 0}) == 0);

    // Phase 5 tests: Relative Sort
    assert((relativeSortBounded({2, 3, 1, 3, 2, 4, 6, 7, 9, 2, 19},
                                {2, 1, 4, 3, 9, 6}) ==
            std::vector<int>{2, 2, 2, 1, 4, 3, 3, 9, 6, 7, 19}));

    std::cout << "\n[PASS] All D02 histogram assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
