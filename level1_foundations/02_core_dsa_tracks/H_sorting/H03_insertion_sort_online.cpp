/*
 * ============================================================================
 * H03. Insertion Sort & Online Sorted-Stream Insertion (C++17)
 * ============================================================================
 *
 * Overview:
 *   Insertion sort builds a sorted prefix [0, i) one element at a time by
 *   taking `key = a[i]` and shifting larger elements one position right until
 *   the insertion slot is found. Because it only shifts as far as needed,
 *   insertion sort runs in O(N + K) time (where K is the inversion count),
 *   making it ideal for online updates, nearly-sorted arrays, and small
 *   subarrays inside hybrid sorts like Introsort and Timsort.
 *
 * Structure (2 Levels / 6 Phases):
 *   Level 1 — Online Insertion & Full Insertion Sort
 *     Phase 1: Online single-element insertion into a sorted vector
 *     Phase 2: Full insertion sort with shift/comparison telemetry (O(N + K))
 *   Level 2 — Optimizations, Shell Sort & Online Stream Maintainer
 *     Phase 3: Binary insertion sort (`std::upper_bound` -> O(N log N) compares)
 *     Phase 4: Shell sort (gapped insertion sort for long-distance moves)
 *     Phase 5: Generic stable insertion sort & `OnlineSortedStream` class
 *     Phase 6: Step-by-step traced examples & <cassert> self-test suite
 *
 * Complexity Summary:
 *   - Online single insert : O(N) worst/avg shifts, O(1) if >= current max
 *   - Insertion sort       : O(N + K) time (O(N) best, O(N^2) worst), O(1) space
 *   - Binary insertion     : O(N log N) comparisons, O(N^2) shifts, stable
 *   - Stability            : Stable when shifting strictly on `a[j] > key`
 * ============================================================================
 */

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace {

struct InsertionStats {
    std::size_t comparisons = 0;
    std::size_t shifts = 0;
};

struct TaggedItem {
    int key;
    int seqId;
    bool operator==(const TaggedItem& other) const {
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
// LEVEL 1, PHASE 1: Online Single-Element Insertion into a Sorted Vector
// ============================================================================
// Precondition: `sorted` is already sorted in non-decreasing order.
// Inserts `value` in-place while maintaining sorted order (and stability: equal
// elements stay to the left because we stop when `sorted[i] <= value`).
// Returns the index where `value` was placed.
std::size_t insertSortedOnline(std::vector<int>& sorted, int value) {
    sorted.push_back(value);
    std::size_t pos = sorted.size() - 1;
    while (pos > 0 && sorted[pos - 1] > value) {
        sorted[pos] = sorted[pos - 1];
        --pos;
    }
    sorted[pos] = value;
    return pos;
}

// ============================================================================
// LEVEL 1, PHASE 2: Full Insertion Sort with Telemetry — O(N + K)
// ============================================================================
// Shifts `a[j]` right while `a[j] > key`. Using `>` (not `>=`) preserves
// stability and ensures O(N) time with 0 shifts on already-sorted input.
InsertionStats insertionSortWithStats(std::vector<int>& a) {
    InsertionStats stats;
    const std::size_t n = a.size();
    for (std::size_t i = 1; i < n; ++i) {
        const int key = a[i];
        std::size_t pos = i;
        while (pos > 0) {
            ++stats.comparisons;
            if (a[pos - 1] > key) {
                a[pos] = a[pos - 1];
                ++stats.shifts;
                --pos;
            } else {
                break;
            }
        }
        a[pos] = key;
    }
    return stats;
}

// ============================================================================
// LEVEL 2, PHASE 3: Binary Insertion Sort — O(N log N) Comparisons
// ============================================================================
// Uses `std::upper_bound` on the already-sorted prefix [0, i) to locate the
// insertion point in O(log i) comparisons. Using `upper_bound` (first element
// strictly > key) preserves stability for duplicate keys!
// Shifts are still O(N^2) in the worst case, but comparison count drops sharply.
InsertionStats binaryInsertionSort(std::vector<int>& a) {
    InsertionStats stats;
    const std::size_t n = a.size();
    for (std::size_t i = 1; i < n; ++i) {
        const int key = a[i];
        // Manual binary search to count comparisons explicitly (same as upper_bound).
        std::size_t lo = 0;
        std::size_t hi = i;
        while (lo < hi) {
            const std::size_t mid = lo + (hi - lo) / 2;
            ++stats.comparisons;
            if (a[mid] <= key) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        // Shift [lo, i) one step right.
        for (std::size_t j = i; j > lo; --j) {
            a[j] = a[j - 1];
            ++stats.shifts;
        }
        a[lo] = key;
    }
    return stats;
}

// ============================================================================
// LEVEL 2, PHASE 4: Shell Sort (Diminishing-Increment Insertion Sort)
// ============================================================================
// Standard insertion sort only moves elements 1 step at a time. Shell sort
// runs gapped insertion sort for a decreasing sequence of gaps (here Knuth's
// 1, 4, 13, 40, 121, ...), finishing with gap = 1 (standard insertion sort on
// a nearly-sorted array). Note: Shell sort is NOT stable due to long jumps.
void shellSortKnuth(std::vector<int>& a) {
    const std::size_t n = a.size();
    if (n < 2) {
        return;
    }

    std::size_t gap = 1;
    while (gap < n / 3) {
        gap = 3 * gap + 1;
    }

    while (gap >= 1) {
        for (std::size_t i = gap; i < n; ++i) {
            const int key = a[i];
            std::size_t pos = i;
            while (pos >= gap && a[pos - gap] > key) {
                a[pos] = a[pos - gap];
                pos -= gap;
            }
            a[pos] = key;
        }
        gap /= 3;
    }
}

// ============================================================================
// LEVEL 2, PHASE 5: Generic Stable Insertion Sort & OnlineSortedStream
// ============================================================================
template <typename T, typename Compare = std::less<T>>
void insertionSortGeneric(std::vector<T>& a, Compare comp = Compare{}) {
    const std::size_t n = a.size();
    for (std::size_t i = 1; i < n; ++i) {
        T key = std::move(a[i]);
        std::size_t pos = i;
        while (pos > 0 && comp(key, a[pos - 1])) {
            a[pos] = std::move(a[pos - 1]);
            --pos;
        }
        a[pos] = std::move(key);
    }
}

// Maintains an online sorted sequence using binary search + vector insert.
// Good for moderate N where O(1) random-access quantiles/median are needed.
class OnlineSortedStream {
public:
    void insert(int value) {
        auto it = std::upper_bound(data_.begin(), data_.end(), value);
        data_.insert(it, value);
    }

    std::size_t size() const { return data_.size(); }
    bool empty() const { return data_.empty(); }

    double median() const {
        assert(!data_.empty());
        const std::size_t n = data_.size();
        if (n % 2 == 1) {
            return static_cast<double>(data_[n / 2]);
        }
        return (static_cast<double>(data_[n / 2 - 1]) +
                static_cast<double>(data_[n / 2])) /
               2.0;
    }

    const std::vector<int>& data() const { return data_; }

private:
    std::vector<int> data_;
};

// ============================================================================
// LEVEL 2, PHASE 6: Traced Examples & <cassert> Self-Test Suite
// ============================================================================
void runTracedExamples() {
    std::cout << "=== TRACE 1: Online Single Insertion into Sorted Vector ===\n";
    std::vector<int> online = {50, 65, 80, 95};
    std::cout << "  Before: ";
    printVector(online);
    std::cout << "\n";
    const std::size_t insertedAt = insertSortedOnline(online, 72);
    std::cout << "  Insert 72 -> placed at index " << insertedAt << ": ";
    printVector(online);
    std::cout << "\n\n";

    std::cout << "=== TRACE 2: Pass-by-Pass Insertion Sort ===\n";
    std::vector<int> arr = {12, 11, 13, 5, 6};
    std::cout << "  Start : ";
    printVector(arr);
    std::cout << "\n";
    for (std::size_t i = 1; i < arr.size(); ++i) {
        const int key = arr[i];
        std::size_t pos = i;
        std::size_t shifts = 0;
        while (pos > 0 && arr[pos - 1] > key) {
            arr[pos] = arr[pos - 1];
            --pos;
            ++shifts;
        }
        arr[pos] = key;
        std::cout << "  i=" << i << " (key=" << key << ", placed=" << pos
                  << ", shifts=" << shifts << "): ";
        printVector(arr);
        std::cout << "\n";
    }
    std::cout << "\n";

    std::cout << "=== TRACE 3: Linear vs. Binary Insertion Comparisons ===\n";
    std::vector<int> a = {9, 7, 5, 3, 1, 8, 6, 4, 2, 0};
    std::vector<int> b = a;
    const InsertionStats lin = insertionSortWithStats(a);
    const InsertionStats bin = binaryInsertionSort(b);
    std::cout << "  Linear Insertion : comparisons=" << lin.comparisons
              << ", shifts=" << lin.shifts << "\n";
    std::cout << "  Binary Insertion : comparisons=" << bin.comparisons
              << ", shifts=" << bin.shifts << "\n\n";
}

void runSelfTests() {
    // Test 1: Online insertion at beginning, middle, end, and duplicates
    std::vector<int> online = {50, 65, 80, 95};
    assert(insertSortedOnline(online, 72) == 2);
    assert(insertSortedOnline(online, 10) == 0);
    assert(insertSortedOnline(online, 100) == 6);
    assert(insertSortedOnline(online, 72) == 4);  // Placed after existing 72
    assert((online == std::vector<int>{10, 50, 65, 72, 72, 80, 95, 100}));

    // Test 2: Already sorted input -> 0 shifts, N - 1 comparisons
    std::vector<int> sorted = {1, 2, 3, 4, 5};
    const InsertionStats sortedStats = insertionSortWithStats(sorted);
    assert(sortedStats.shifts == 0);
    assert(sortedStats.comparisons == 4);

    // Test 3: Linear, Binary, Shell, and Generic Insertion Sort all agree
    const std::vector<int> sample = {42, 17, 89, 17, 3, 64, 25, 8, 99, 12};
    std::vector<int> expected = sample;
    std::sort(expected.begin(), expected.end());

    std::vector<int> v1 = sample, v2 = sample, v3 = sample, v4 = sample;
    insertionSortWithStats(v1);
    binaryInsertionSort(v2);
    shellSortKnuth(v3);
    insertionSortGeneric(v4);

    assert(v1 == expected);
    assert(v2 == expected);
    assert(v3 == expected);
    assert(v4 == expected);

    // Test 4: Stability verification with duplicate keys
    std::vector<TaggedItem> items = {{5, 0}, {2, 1}, {5, 2}, {2, 3}, {1, 4}, {5, 5}};
    insertionSortGeneric(items, [](const TaggedItem& a, const TaggedItem& b) {
        return a.key < b.key;
    });
    const std::vector<TaggedItem> expectedItems = {
        {1, 4}, {2, 1}, {2, 3}, {5, 0}, {5, 2}, {5, 5}
    };
    assert(items == expectedItems);

    // Test 5: OnlineSortedStream median updates
    OnlineSortedStream stream;
    stream.insert(10);
    assert(stream.median() == 10.0);
    stream.insert(30);
    assert(stream.median() == 20.0);
    stream.insert(20);
    assert(stream.median() == 20.0);
    stream.insert(40);
    assert(stream.median() == 25.0);
}

}  // namespace

int main() {
    runSelfTests();
    runTracedExamples();
    std::cout << "All H03 insertion sort self-tests passed.\n";
    return 0;
}
