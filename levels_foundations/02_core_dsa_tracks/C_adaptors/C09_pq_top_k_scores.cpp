// ============================================================================
// C09. std::priority_queue — Top-K Variants, Stream Median & Quickselect
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> C Adaptors
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <functional>, <iostream>, <queue>, <unordered_map>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Bounded Min-Heap Mechanics & Online K-th Largest Stream
//     Phase 1: KthLargestStream (O(log K) Online Updates) & Gatekeeper Rule
//     Phase 2: Top-K (id, score) Records with Deterministic Tie-Breaking
//
//   LEVEL 2 — Top-K Frequent, K Closest, Two-Heap Median & nth_element
//     Phase 3: Top-K Frequent Elements (O(N log K) Heap vs O(N) Bucket Sort)
//     Phase 4: K Closest Points to Origin (Exact Integer distSq Max-Heap)
//     Phase 5: Two-Heap Running Median & Offline O(N) std::nth_element
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Online Top-K / K-th Largest : O(N log K) time, O(K) space
//   - Two-Heap Running Median     : O(log N) add, O(1) median
//   - Offline Top-K (nth_element) : O(N) average time
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: ONLINE K-TH LARGEST STREAM
// ============================================================================
// Given an initial stream and subsequent `add(val)` calls, return the K-th
// largest element after each insertion in O(log K) time and O(K) space.
// Invariant: `minHeap_` holds at most `k_` elements — the `k_` largest seen so
// far — so `minHeap_.top()` is ALWAYS the K-th largest!

class KthLargestStream {
public:
    KthLargestStream(size_t k, const std::vector<int>& initial) : k_(k) {
        assert(k > 0);
        for (int x : initial) {
            add(x);
        }
    }

    int add(int val) {
        if (minHeap_.size() < k_) {
            minHeap_.push(val);
        } else if (val > minHeap_.top()) {
            minHeap_.pop();
            minHeap_.push(val);
        }
        return minHeap_.top();
    }

private:
    size_t k_;
    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap_;
};

// ============================================================================
// LEVEL 1 — PHASE 2: TOP-K RECORDS WITH DETERMINISTIC TIE-BREAKING
// ============================================================================
// Goal: Keep the TOP K `(id, score)` records (highest score, tie-break smallest ID).
// Trick: Our bounded heap must evict the WORST record when size > K!
//   So `WorstOnTopCmp(a, b)` returns `true` if `a` is BETTER than `b` (meaning
//   `a` sinks below `b`, so the WORST record floats to `top()` for eviction!).

struct ScoreRecord {
    int id;
    int score;
};

struct WorstOnTopCmp {
    bool operator()(const ScoreRecord& a, const ScoreRecord& b) const {
        if (a.score != b.score) return a.score > b.score; // Higher score sinks
        return a.id < b.id;                               // Smaller id sinks
    }
};

std::vector<ScoreRecord> topKRecords(const std::vector<ScoreRecord>& records,
                                     size_t k) {
    if (k == 0) return {};
    std::priority_queue<ScoreRecord, std::vector<ScoreRecord>, WorstOnTopCmp> heap;

    for (const auto& r : records) {
        heap.push(r);
        if (heap.size() > k) {
            heap.pop(); // Evicts lowest score (or largest id on tie)
        }
    }

    std::vector<ScoreRecord> out;
    out.reserve(heap.size());
    while (!heap.empty()) {
        out.push_back(heap.top());
        heap.pop();
    }
    std::reverse(out.begin(), out.end()); // Best-first order
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 3: TOP-K FREQUENT ELEMENTS (HEAP VS BUCKET SORT)
// ============================================================================

// [MEDIUM-1] O(N log K) Heap Approach:
std::vector<int> topKFrequentHeap(const std::vector<int>& nums, size_t k) {
    if (k == 0 || nums.empty()) return {};
    std::unordered_map<int, int> freq;
    for (int x : nums) ++freq[x];

    using Pair = std::pair<int, int>; // (frequency, value)
    std::priority_queue<Pair, std::vector<Pair>, std::greater<Pair>> minHeap;
    for (const auto& [val, cnt] : freq) {
        minHeap.emplace(cnt, val);
        if (minHeap.size() > k) {
            minHeap.pop();
        }
    }

    std::vector<int> out;
    out.reserve(minHeap.size());
    while (!minHeap.empty()) {
        out.push_back(minHeap.top().second);
        minHeap.pop();
    }
    std::reverse(out.begin(), out.end());
    return out;
}

// [HARD-1] O(N) Bucket-Sort Alternative for Top-K Frequent:
// Because any element's frequency is in `[1 .. N]`, bucket `b[f]` holds all
// values with frequency `f`. Walking buckets from `N` down to `1` collects
// the top `k` frequent elements in strictly O(N) time!
std::vector<int> topKFrequentBucket(const std::vector<int>& nums, size_t k) {
    if (k == 0 || nums.empty()) return {};
    std::unordered_map<int, int> freq;
    for (int x : nums) ++freq[x];

    std::vector<std::vector<int>> buckets(nums.size() + 1);
    for (const auto& [val, cnt] : freq) {
        buckets[static_cast<size_t>(cnt)].push_back(val);
    }

    std::vector<int> out;
    out.reserve(k);
    for (size_t f = nums.size(); f >= 1 && out.size() < k; --f) {
        for (int val : buckets[f]) {
            out.push_back(val);
            if (out.size() == k) break;
        }
    }
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 4: K CLOSEST POINTS TO ORIGIN (BOUNDED MAX-HEAP)
// ============================================================================
// Note: Comparing `x*x + y*y` in `long long` avoids both `std::sqrt()` cost and
// floating-point rounding bugs! To keep the K CLOSEST, use a MAX-HEAP of size K
// so the FARTHEST candidate sits at `top()` ready to be evicted.

struct Point2D {
    int x;
    int y;
    long long distSq() const {
        return static_cast<long long>(x) * x + static_cast<long long>(y) * y;
    }
};

std::vector<Point2D> kClosestPoints(const std::vector<Point2D>& pts, size_t k) {
    if (k == 0) return {};
    auto cmp = [](const Point2D& a, const Point2D& b) {
        return a.distSq() < b.distSq(); // Farthest on top (max-heap)
    };
    std::priority_queue<Point2D, std::vector<Point2D>, decltype(cmp)> maxHeap(cmp);

    for (const auto& p : pts) {
        if (maxHeap.size() < k) {
            maxHeap.push(p);
        } else if (p.distSq() < maxHeap.top().distSq()) {
            maxHeap.pop();
            maxHeap.push(p);
        }
    }

    std::vector<Point2D> out;
    out.reserve(maxHeap.size());
    while (!maxHeap.empty()) {
        out.push_back(maxHeap.top());
        maxHeap.pop();
    }
    std::reverse(out.begin(), out.end());
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 5: TWO-HEAP RUNNING MEDIAN & OFFLINE NTH_ELEMENT
// ============================================================================

// [HARD-2] Two-Heap MedianFinder (LeetCode 295):
//   - `low_`  (max-heap): smaller half (`low_.size() == high_.size()` or `+1`).
//   - `high_` (min-heap): larger half.
// Complexity: O(log N) per `addNum()`, O(1) per `findMedian()`.
class MedianFinder {
public:
    void addNum(int num) {
        low_.push(num);
        high_.push(low_.top());
        low_.pop();
        if (high_.size() > low_.size()) {
            low_.push(high_.top());
            high_.pop();
        }
    }

    double findMedian() const {
        assert(!low_.empty());
        if (low_.size() > high_.size()) {
            return static_cast<double>(low_.top());
        }
        return (static_cast<double>(low_.top()) +
                static_cast<double>(high_.top())) / 2.0;
    }

private:
    std::priority_queue<int> low_;
    std::priority_queue<int, std::vector<int>, std::greater<int>> high_;
};

// [MEDIUM-2] Offline O(N) Top-K using `std::nth_element` (Quickselect):
// When the full array is already in memory, `std::nth_element` partitions the
// top `k` largest elements into `[0..k)` in O(N) average time without a heap!
std::vector<int> topKOfflineNthElement(std::vector<int> nums, size_t k) {
    if (k == 0 || nums.empty()) return {};
    k = std::min(k, nums.size());
    std::nth_element(nums.begin(),
                     nums.begin() + static_cast<std::ptrdiff_t>(k),
                     nums.end(), std::greater<int>{});
    nums.resize(k);
    std::sort(nums.begin(), nums.end(), std::greater<int>{});
    return nums;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced KthLargestStream (k=3, init={4,5,8,2}) ===\n";
    // After init={4, 5, 8, 2}, minHeap holds {4, 5, 8} (top=4).
    //   add(3)  -> 3 <= 4 -> ignored, top=4
    //   add(5)  -> 5 > 4  -> pop 4, push 5 -> {5, 5, 8}, top=5
    //   add(10) -> 10 > 5 -> pop 5, push 10-> {5, 8, 10}, top=5
    //   add(9)  -> 9 > 5  -> pop 5, push 9 -> {8, 9, 10}, top=8
    KthLargestStream stream(3, {4, 5, 8, 2});
    std::cout << "  add(3)=" << stream.add(3)
              << ", add(5)=" << stream.add(5)
              << ", add(10)=" << stream.add(10)
              << ", add(9)=" << stream.add(9) << "\n";

    std::cout << "\n=== Phase 6B: Traced Two-Heap MedianFinder ===\n";
    // add(1): low=[1], high=[] -> med=1.0
    // add(2): low=[1], high=[2] -> med=1.5
    // add(3): low=[1,2], high=[3] -> med=2.0
    MedianFinder mf;
    mf.addNum(1);
    mf.addNum(2);
    std::cout << "  after {1,2}: med=" << mf.findMedian();
    mf.addNum(3);
    std::cout << ", after {1,2,3}: med=" << mf.findMedian() << "\n";
}

void runSelfTests() {
    // Phase 1 tests
    KthLargestStream ks(3, {4, 5, 8, 2});
    assert(ks.add(3) == 4);
    assert(ks.add(5) == 5);
    assert(ks.add(10) == 5);
    assert(ks.add(9) == 8);

    // Phase 2 tests: Top-K records with tie-breaking
    auto topRecs = topKRecords({{3, 90}, {1, 90}, {2, 70}, {4, 95}}, 3);
    assert(topRecs.size() == 3);
    assert(topRecs[0].id == 4 && topRecs[1].id == 1 && topRecs[2].id == 3);

    // Phase 3 tests: Top-K Frequent (Heap & Bucket)
    assert((topKFrequentHeap({1, 1, 1, 2, 2, 3}, 2) == std::vector<int>{1, 2}));
    assert((topKFrequentBucket({1, 1, 1, 2, 2, 3}, 2) == std::vector<int>{1, 2}));

    // Phase 4 tests: K Closest Points
    auto pts = kClosestPoints({{3, 3}, {5, -1}, {-2, 4}}, 2);
    assert(pts.size() == 2 && pts[0].distSq() == 18 && pts[1].distSq() == 20);

    // Phase 5 tests: MedianFinder & nth_element
    MedianFinder mf;
    mf.addNum(1);
    assert(mf.findMedian() == 1.0);
    mf.addNum(2);
    assert(mf.findMedian() == 1.5);
    mf.addNum(3);
    assert(mf.findMedian() == 2.0);

    assert((topKOfflineNthElement({55, 90, 72, 95, 88, 60}, 3) ==
            std::vector<int>{95, 90, 88}));

    std::cout << "\n[PASS] All C09 Top-K & stream-median assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
