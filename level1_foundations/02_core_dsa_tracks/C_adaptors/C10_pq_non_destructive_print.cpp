// ============================================================================
// C10. Priority Queue — Non-Destructive Inspection, Heap Primitives & HeapSort
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> C Adaptors
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <functional>, <iostream>, <queue>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Non-Destructive Inspection (Copy-Drain vs Protected `c`)
//     Phase 1: Heap Partial-Order Property & Copy-Drain (O(N log N))
//     Phase 2: InspectablePQ Accessing `protected: Container c` (O(N) / O(1) Space)
//
//   LEVEL 2 — STL <algorithm> Heap Primitives & In-Place HeapSort
//     Phase 3: make_heap, push_heap, pop_heap, sort_heap & is_heap
//     Phase 4: MutableVectorHeap (In-Place Sift-Up / Sift-Down & Key Update)
//     Phase 5: Manual In-Place HeapSort (O(N log N) Time, O(1) Extra Space)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Copy-drain sorted snapshot : O(N log N) time, O(N) space
//   - Protected `c` scan / sum   : O(N) time, O(1) extra space
//   - Manual in-place HeapSort   : O(N log N) time, O(1) extra space
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: COPY-DRAIN SORTED SNAPSHOT (GENERIC TEMPLATE)
// ============================================================================
// Why doesn't `std::priority_queue` offer `.begin()` / `.end()` iterators?
//   Because the underlying array is a BINARY HEAP, NOT a sorted array!
//   In a max-heap array `h`:
//     - `h[0]` is the maximum.
//     - For index `i`: `left = 2*i + 1`, `right = 2*i + 2`, `parent = (i - 1) / 2`.
//     - Only `h[parent] >= h[child]` holds; siblings have NO ordering!
//   To view elements in sorted priority order without destroying the live PQ,
//   pass a copy by value and drain it (`O(N log N)` time, `O(N)` space).

template <typename PQ>
auto drainSortedSnapshot(PQ copy) {
    using ElemT = typename PQ::value_type;
    std::vector<ElemT> out;
    out.reserve(copy.size());
    while (!copy.empty()) {
        out.push_back(copy.top());
        copy.pop();
    }
    return out;
}

// ============================================================================
// LEVEL 1 — PHASE 2: INSPECTABLE PQ VIA PROTECTED `c` (O(1) SPACE)
// ============================================================================
// When you do NOT need sorted order — e.g. checking `contains(x)`, computing
// `sum()`, or calling `clear()` — copying and draining N elements wastes
// O(N log N) time and O(N) memory. Subclassing `std::priority_queue` exposes
// `this->c` (the underlying `std::vector`) in O(N) time and O(1) extra space!

template <typename T, typename Cmp = std::less<T>>
class InspectablePQ : public std::priority_queue<T, std::vector<T>, Cmp> {
public:
    using Base = std::priority_queue<T, std::vector<T>, Cmp>;
    using Base::Base;

    const std::vector<T>& rawHeapArray() const { return this->c; }

    bool contains(const T& val) const {
        return std::find(this->c.begin(), this->c.end(), val) != this->c.end();
    }

    long long sumAll() const {
        long long total = 0;
        for (const T& x : this->c) total += x;
        return total;
    }

    void clear() { this->c.clear(); }
};

// ============================================================================
// LEVEL 2 — PHASE 3: <ALGORITHM> HEAP PRIMITIVES
// ============================================================================
// Everything `std::priority_queue` does internally is built on 4 free functions
// from `<algorithm>` operating on a random-access range `[begin, end)`:
//   1. `std::make_heap(b, e)` -> Floyd's bottom-up heapify in O(N) time!
//   2. `v.push_back(x); std::push_heap(b, e);` -> Sifts `v.back()` up in O(log N).
//   3. `std::pop_heap(b, e); v.pop_back();`    -> Swaps `v[0]` with `v.back()`,
//                                                 sifts new `v[0]` down in O(log N).
//   4. `std::sort_heap(b, e)` -> Repeatedly calls `pop_heap` to sort in-place
//                                in O(N log N) time, O(1) space!

void demonstrateHeapPrimitives() {
    std::cout << "=== Phase 3: <algorithm> Heap Primitives ===\n";
    std::vector<int> v = {3, 10, 6, 1, 8};

    std::make_heap(v.begin(), v.end()); // O(N)
    assert(std::is_heap(v.begin(), v.end()) && v.front() == 10);

    v.push_back(15);
    std::push_heap(v.begin(), v.end()); // O(log N)
    assert(v.front() == 15);

    std::pop_heap(v.begin(), v.end());  // Moves 15 to v.back()
    assert(v.back() == 15);
    v.pop_back();
    assert(v.front() == 10);

    std::sort_heap(v.begin(), v.end()); // Sorts ascending in-place!
    assert((v == std::vector<int>{1, 3, 6, 8, 10}));
    std::cout << "  sort_heap result: ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";
}

// ============================================================================
// LEVEL 2 — PHASE 4: MUTABLE BINARY HEAP (IN-PLACE SIFT-UP / SIFT-DOWN)
// ============================================================================
// Implementing `siftUp` and `siftDown` directly on `std::vector<int>` gives
// full control over key updates and non-destructive inspection.

class MutableMaxHeap {
public:
    void push(int val) {
        h_.push_back(val);
        siftUp(h_.size() - 1);
    }

    int top() const {
        assert(!h_.empty());
        return h_[0];
    }

    void pop() {
        assert(!h_.empty());
        h_[0] = h_.back();
        h_.pop_back();
        if (!h_.empty()) siftDown(0);
    }

    // Update value at heap index `idx` and restore heap invariant in O(log N)
    void updateAt(size_t idx, int newVal) {
        assert(idx < h_.size());
        int oldVal = h_[idx];
        h_[idx] = newVal;
        if (newVal > oldVal) {
            siftUp(idx);
        } else if (newVal < oldVal) {
            siftDown(idx);
        }
    }

    const std::vector<int>& raw() const { return h_; }
    bool empty() const { return h_.empty(); }
    size_t size() const { return h_.size(); }

private:
    std::vector<int> h_;

    void siftUp(size_t idx) {
        while (idx > 0) {
            size_t parent = (idx - 1) / 2;
            if (h_[parent] >= h_[idx]) break;
            std::swap(h_[parent], h_[idx]);
            idx = parent;
        }
    }

    void siftDown(size_t idx) {
        const size_t n = h_.size();
        while (true) {
            size_t left = 2 * idx + 1;
            size_t right = 2 * idx + 2;
            size_t largest = idx;
            if (left < n && h_[left] > h_[largest]) largest = left;
            if (right < n && h_[right] > h_[largest]) largest = right;
            if (largest == idx) break;
            std::swap(h_[idx], h_[largest]);
            idx = largest;
        }
    }
};

// ============================================================================
// LEVEL 2 — PHASE 5: MANUAL IN-PLACE HEAPSORT (O(N LOG N), O(1) SPACE)
// ============================================================================
// HeapSort has TWO phases, both in-place:
//   Phase A (Build Max-Heap in O(N)):
//     Sift down every non-leaf index from `(n / 2) - 1` down to `0`.
//   Phase B (Extract Max Repeatedly in O(N log N)):
//     For `end = n - 1` down to `1`:
//       Swap `a[0]` (max) with `a[end]`, then sift down `0` within `[0..end)`.

void siftDownRange(std::vector<int>& a, size_t idx, size_t heapSize) {
    while (true) {
        size_t left = 2 * idx + 1;
        size_t right = 2 * idx + 2;
        size_t largest = idx;
        if (left < heapSize && a[left] > a[largest]) largest = left;
        if (right < heapSize && a[right] > a[largest]) largest = right;
        if (largest == idx) break;
        std::swap(a[idx], a[largest]);
        idx = largest;
    }
}

void manualHeapSort(std::vector<int>& a) {
    const size_t n = a.size();
    if (n <= 1) return;

    // Phase A: Bottom-up heapify in O(N)
    for (size_t i = n / 2; i > 0; --i) {
        siftDownRange(a, i - 1, n);
    }
    // Phase B: Extract max to end and shrink heap boundary
    for (size_t end = n - 1; end > 0; --end) {
        std::swap(a[0], a[end]);
        siftDownRange(a, 0, end);
    }
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== Phase 6A: Traced Non-Destructive Copy-Drain ===\n";
    // Live PQ holds {3, 10, 6} -> max-heap array: [10, 3, 6]
    // Calling `drainSortedSnapshot(pq)` copies the vector, pops 10, 6, 3:
    //   Snapshot: [10, 6, 3]
    //   Live `pq.size()` is STILL 3!
    std::priority_queue<int> pq;
    pq.push(3);
    pq.push(10);
    pq.push(6);

    auto sorted = drainSortedSnapshot(pq);
    std::cout << "  Sorted snapshot: ";
    for (int x : sorted) std::cout << x << " ";
    std::cout << "| Live PQ size still: " << pq.size() << "\n";

    std::cout << "\n=== Phase 6B: Traced Manual HeapSort ===\n";
    // Input: [4, 10, 3, 5, 1]
    //   1. Build Max-Heap -> [10, 5, 3, 4, 1]
    //   2. Swap(10, 1) & sift(heapSize=4) -> [5, 4, 3, 1 | 10]
    //   3. Swap(5, 1)  & sift(heapSize=3) -> [4, 1, 3 | 5, 10]
    //   4. Swap(4, 3)  & sift(heapSize=2) -> [3, 1 | 4, 5, 10]
    //   5. Swap(3, 1)                     -> [1, 3, 4, 5, 10]
    std::vector<int> hs = {4, 10, 3, 5, 1};
    manualHeapSort(hs);
    std::cout << "  HeapSorted: ";
    for (int x : hs) std::cout << x << " ";
    std::cout << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    InspectablePQ<int> ipq;
    ipq.push(3);
    ipq.push(10);
    ipq.push(6);
    assert((drainSortedSnapshot(ipq) == std::vector<int>{10, 6, 3}));
    assert(ipq.size() == 3); // Unchanged!
    assert(ipq.contains(6) && !ipq.contains(99));
    assert(ipq.sumAll() == 19);
    ipq.clear();
    assert(ipq.empty());

    // Min-heap generic drainSortedSnapshot check
    std::priority_queue<int, std::vector<int>, std::greater<int>> minPq;
    minPq.push(3); minPq.push(10); minPq.push(6);
    assert((drainSortedSnapshot(minPq) == std::vector<int>{3, 6, 10}));

    // Phase 3 tests
    demonstrateHeapPrimitives();

    // Phase 4 tests: MutableMaxHeap
    MutableMaxHeap mh;
    mh.push(10);
    mh.push(20);
    mh.push(5);
    assert(mh.top() == 20);
    mh.updateAt(2, 50); // Promote index 2 to new max!
    assert(mh.top() == 50);
    mh.pop();
    assert(mh.top() == 20);

    // Phase 5 tests: manualHeapSort
    std::vector<int> arr = {4, 10, 3, 5, 1, 9, 2};
    manualHeapSort(arr);
    assert((arr == std::vector<int>{1, 2, 3, 4, 5, 9, 10}));

    std::cout << "\n[PASS] All C10 non-destructive PQ & heap assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
