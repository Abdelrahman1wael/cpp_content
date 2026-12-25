/*
 * ============================================================================
 * H05. Merge Sort, Inversion Counting, Bottom-Up & K-Way Merge (C++17)
 * ============================================================================
 *
 * Overview:
 *   Merge Sort is a divide-and-conquer, stable sorting algorithm with a
 *   guaranteed O(N log N) worst-case time complexity and O(N) auxiliary space.
 *   Because its merge step compares elements sequentially, it naturally counts
 *   exact inversions in O(N log N), adapts to pre-sorted runs (Natural Merge
 *   Sort), and generalizes to K-way merging for large external logs.
 *
 * Structure (2 Levels / 6 Phases):
 *   Level 1 — Top-Down Merge Sort & Exact Inversion Counting
 *     Phase 1: Single-scratch-buffer top-down merge sort (no per-call allocs)
 *     Phase 2: O(N log N) inversion counter (`inv += mid - i + 1`)
 *   Level 2 — Iterative, Adaptive & K-Way Merging
 *     Phase 3: Bottom-up iterative merge sort (O(1) recursion stack)
 *     Phase 4: Natural merge sort (detects existing sorted runs -> O(N) best)
 *     Phase 5: K-way merge of sorted streams via min-heap (O(N log K))
 *     Phase 6: Step-by-step traced examples & <cassert> self-test suite
 *
 * Complexity Summary:
 *   - Top-Down / Bottom-Up : Time O(N log N) worst/avg/best, Space O(N)
 *   - Natural Merge Sort   : Time O(N log R) for R runs (O(N) when sorted)
 *   - K-Way Merge          : Time O(N log K) for N total items across K runs
 *   - Stability            : Stable (`left <= right` picks left element first)
 * ============================================================================
 */

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

namespace {

struct TaggedRecord {
    int key;
    int seqId;
    bool operator==(const TaggedRecord& other) const {
        return key == other.key && seqId == other.seqId;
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
// LEVEL 1, PHASE 1: Single-Scratch-Buffer Top-Down Merge Sort
// ============================================================================
// Pre-allocating ONE `scratch` buffer of size N avoids O(N log N) small heap
// allocations. Skipping the merge when `a[mid] <= a[mid + 1]` also makes
// already-sorted inputs fast without breaking O(N log N) worst-case guarantees.
void mergeWithScratch(std::vector<int>& a, std::size_t left, std::size_t mid,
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

void mergeSortTopDownImpl(std::vector<int>& a, std::size_t left,
                          std::size_t right, std::vector<int>& scratch) {
    if (left >= right) {
        return;
    }
    const std::size_t mid = left + (right - left) / 2;
    mergeSortTopDownImpl(a, left, mid, scratch);
    mergeSortTopDownImpl(a, mid + 1, right, scratch);
    if (a[mid] <= a[mid + 1]) {
        return;
    }
    mergeWithScratch(a, left, mid, right, scratch);
}

void mergeSortTopDown(std::vector<int>& a) {
    if (a.size() < 2) {
        return;
    }
    std::vector<int> scratch(a.size());
    mergeSortTopDownImpl(a, 0, a.size() - 1, scratch);
}

// ============================================================================
// LEVEL 1, PHASE 2: O(N log N) Exact Inversion Counter
// ============================================================================
// When `a[i] > a[j]` during the merge of sorted halves [left..mid] and
// [mid+1..right], every remaining element a[i..mid] is strictly greater than
// a[j], contributing `(mid - i + 1)` inversions in O(1) time.
long long mergeAndCount(std::vector<int>& a, std::size_t left, std::size_t mid,
                        std::size_t right, std::vector<int>& scratch) {
    std::size_t i = left;
    std::size_t j = mid + 1;
    std::size_t k = 0;
    long long inversions = 0;

    while (i <= mid && j <= right) {
        if (a[i] <= a[j]) {
            scratch[k++] = a[i++];
        } else {
            inversions += static_cast<long long>(mid - i + 1);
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
    return inversions;
}

long long countInversionsImpl(std::vector<int>& a, std::size_t left,
                              std::size_t right, std::vector<int>& scratch) {
    if (left >= right) {
        return 0;
    }
    const std::size_t mid = left + (right - left) / 2;
    long long inv = countInversionsImpl(a, left, mid, scratch);
    inv += countInversionsImpl(a, mid + 1, right, scratch);
    inv += mergeAndCount(a, left, mid, right, scratch);
    return inv;
}

long long mergeSortCountInversions(std::vector<int>& a) {
    if (a.size() < 2) {
        return 0;
    }
    std::vector<int> scratch(a.size());
    return countInversionsImpl(a, 0, a.size() - 1, scratch);
}

// ============================================================================
// LEVEL 2, PHASE 3: Bottom-Up Iterative Merge Sort (O(1) Call Stack)
// ============================================================================
// Merges subarrays of width 1, 2, 4, 8, ... iteratively without recursion.
void mergeSortBottomUp(std::vector<int>& a) {
    const std::size_t n = a.size();
    if (n < 2) {
        return;
    }
    std::vector<int> scratch(n);

    for (std::size_t width = 1; width < n; width *= 2) {
        for (std::size_t left = 0; left + width < n; left += 2 * width) {
            const std::size_t mid = left + width - 1;
            const std::size_t right = std::min(left + 2 * width - 1, n - 1);
            if (a[mid] > a[mid + 1]) {
                mergeWithScratch(a, left, mid, right, scratch);
            }
        }
    }
}

// ============================================================================
// LEVEL 2, PHASE 4: Natural Merge Sort (Adaptive Run Merging)
// ============================================================================
// Scans the array once to find maximal non-decreasing runs [start, end].
// If there is only 1 run, the array is already sorted -> O(N) total time!
// Otherwise, merges adjacent pairs of runs until a single run spans [0, n - 1].
void mergeSortNatural(std::vector<int>& a) {
    const std::size_t n = a.size();
    if (n < 2) {
        return;
    }

    // Store run start indices; runs are [runs[i], runs[i+1] - 1].
    std::vector<std::size_t> runs;
    runs.push_back(0);
    for (std::size_t i = 1; i < n; ++i) {
        if (a[i] < a[i - 1]) {
            runs.push_back(i);
        }
    }
    runs.push_back(n);

    if (runs.size() <= 2) {
        return;  // Already a single sorted run!
    }

    std::vector<int> scratch(n);
    while (runs.size() > 2) {
        std::vector<std::size_t> nextRuns;
        nextRuns.reserve((runs.size() + 1) / 2 + 1);
        nextRuns.push_back(0);

        std::size_t idx = 0;
        while (idx + 2 < runs.size()) {
            const std::size_t left = runs[idx];
            const std::size_t mid = runs[idx + 1] - 1;
            const std::size_t right = runs[idx + 2] - 1;
            mergeWithScratch(a, left, mid, right, scratch);
            nextRuns.push_back(runs[idx + 2]);
            idx += 2;
        }
        // Carry over odd trailing run if present.
        if (idx + 1 < runs.size()) {
            nextRuns.push_back(runs.back());
        }
        runs = std::move(nextRuns);
    }
}

// Generic stable merge sort for custom structs / comparators.
template <typename T, typename Compare = std::less<T>>
void mergeSortGenericImpl(std::vector<T>& a, std::size_t left, std::size_t right,
                          std::vector<T>& scratch, Compare comp) {
    if (left >= right) {
        return;
    }
    const std::size_t mid = left + (right - left) / 2;
    mergeSortGenericImpl(a, left, mid, scratch, comp);
    mergeSortGenericImpl(a, mid + 1, right, scratch, comp);
    if (!comp(a[mid + 1], a[mid])) {
        return;
    }
    std::size_t i = left;
    std::size_t j = mid + 1;
    std::size_t k = 0;
    while (i <= mid && j <= right) {
        // Using `!comp(a[j], a[i])` preserves stability on equal keys.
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

template <typename T, typename Compare = std::less<T>>
void mergeSortGeneric(std::vector<T>& a, Compare comp = Compare{}) {
    if (a.size() < 2) {
        return;
    }
    std::vector<T> scratch(a.size());
    mergeSortGenericImpl(a, 0, a.size() - 1, scratch, comp);
}

// ============================================================================
// LEVEL 2, PHASE 5: K-Way Merge of Sorted Streams via Min-Heap — O(N log K)
// ============================================================================
// Given K already-sorted runs (e.g., sorted chunks of a large log file),
// merges them into one sorted output in O(N log K) time.
struct HeapNode {
    int value;
    std::size_t streamIdx;
    std::size_t elemIdx;
    bool operator>(const HeapNode& other) const {
        if (value != other.value) {
            return value > other.value;
        }
        return streamIdx > other.streamIdx;
    }
};

std::vector<int> kWayMerge(const std::vector<std::vector<int>>& sortedRuns) {
    std::priority_queue<HeapNode, std::vector<HeapNode>, std::greater<HeapNode>> pq;
    std::size_t totalSize = 0;

    for (std::size_t s = 0; s < sortedRuns.size(); ++s) {
        if (!sortedRuns[s].empty()) {
            pq.push({sortedRuns[s][0], s, 0});
            totalSize += sortedRuns[s].size();
        }
    }

    std::vector<int> result;
    result.reserve(totalSize);

    while (!pq.empty()) {
        const HeapNode cur = pq.top();
        pq.pop();
        result.push_back(cur.value);

        const std::size_t nextElem = cur.elemIdx + 1;
        if (nextElem < sortedRuns[cur.streamIdx].size()) {
            pq.push({sortedRuns[cur.streamIdx][nextElem], cur.streamIdx, nextElem});
        }
    }
    return result;
}

// ============================================================================
// LEVEL 2, PHASE 6: Traced Examples & <cassert> Self-Test Suite
// ============================================================================
void runTracedExamples() {
    std::cout << "=== TRACE 1: Merge Sort + Inversion Count on {84, 72, 90, 68} ===\n";
    std::vector<int> scores = {84, 72, 90, 68};
    std::cout << "  Input : ";
    printVector(scores);
    std::cout << "\n";
    const long long inv = mergeSortCountInversions(scores);
    std::cout << "  Sorted: ";
    printVector(scores);
    std::cout << "  (total inversions = " << inv << ")\n\n";

    std::cout << "=== TRACE 2: Natural Run Detection on {3, 7, 12, 2, 5, 9, 1} ===\n";
    std::vector<int> nat = {3, 7, 12, 2, 5, 9, 1};
    std::cout << "  Runs detected: [3, 7, 12], [2, 5, 9], [1]\n";
    mergeSortNatural(nat);
    std::cout << "  After natural merge: ";
    printVector(nat);
    std::cout << "\n\n";

    std::cout << "=== TRACE 3: 3-Way Merge of Sorted Chunks ===\n";
    const std::vector<std::vector<int>> chunks = {
        {10, 40, 70},
        {20, 50},
        {15, 30, 80}
    };
    const std::vector<int> merged = kWayMerge(chunks);
    std::cout << "  Merged output: ";
    printVector(merged);
    std::cout << "\n\n";
}

void runSelfTests() {
    // Test 1: Inversion count on {84, 72, 90, 68} -> (84,72),(84,68),(72,68),(90,68) => 4
    std::vector<int> s1 = {84, 72, 90, 68};
    assert(mergeSortCountInversions(s1) == 4);
    assert((s1 == std::vector<int>{68, 72, 84, 90}));

    // Test 2: Reverse-sorted array of size 6 -> 6*5/2 = 15 inversions
    std::vector<int> rev = {6, 5, 4, 3, 2, 1};
    assert(mergeSortCountInversions(rev) == 15);
    assert((rev == std::vector<int>{1, 2, 3, 4, 5, 6}));

    // Test 3: Top-Down, Bottom-Up, Natural, and Generic Merge Sort agree
    const std::vector<int> sample = {38, 27, 43, 3, 9, 82, 10, 27, 1, 99, 15};
    std::vector<int> expected = sample;
    std::sort(expected.begin(), expected.end());

    std::vector<int> v1 = sample, v2 = sample, v3 = sample, v4 = sample;
    mergeSortTopDown(v1);
    mergeSortBottomUp(v2);
    mergeSortNatural(v3);
    mergeSortGeneric(v4);

    assert(v1 == expected);
    assert(v2 == expected);
    assert(v3 == expected);
    assert(v4 == expected);

    // Test 4: Empty & single-element edge cases
    std::vector<int> emptyVec;
    assert(mergeSortCountInversions(emptyVec) == 0);
    mergeSortTopDown(emptyVec);
    mergeSortBottomUp(emptyVec);
    mergeSortNatural(emptyVec);
    assert(emptyVec.empty());

    std::vector<int> one = {42};
    assert(mergeSortCountInversions(one) == 0);
    mergeSortNatural(one);
    assert((one == std::vector<int>{42}));

    // Test 5: Stability check with duplicate keys
    std::vector<TaggedRecord> recs = {{5, 0}, {2, 1}, {5, 2}, {1, 3}, {2, 4}, {5, 5}};
    mergeSortGeneric(recs, [](const TaggedRecord& a, const TaggedRecord& b) {
        return a.key < b.key;
    });
    const std::vector<TaggedRecord> expectedRecs = {
        {1, 3}, {2, 1}, {2, 4}, {5, 0}, {5, 2}, {5, 5}
    };
    assert(recs == expectedRecs);

    // Test 6: K-way merge with empty and varying-length streams
    const std::vector<std::vector<int>> streams = {
        {1, 5, 9},
        {},
        {2, 4, 6, 8},
        {3, 7}
    };
    assert((kWayMerge(streams) == std::vector<int>{1, 2, 3, 4, 5, 6, 7, 8, 9}));
}

}  // namespace

int main() {
    runSelfTests();
    runTracedExamples();
    std::cout << "All H05 merge sort & inversion count self-tests passed.\n";
    return 0;
}
