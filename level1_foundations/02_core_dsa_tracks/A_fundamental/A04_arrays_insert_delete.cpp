// ============================================================================
// A04. Arrays — Insertion, Deletion, Shifting Mechanics & Amortization
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> A Fundamental
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Shifting Mechanics & O(1) vs O(N) Operations
//     Phase 1: Right-Shift on Insert (Single & Batch K-Element Shift)
//     Phase 2: Left-Shift on Delete, O(1) Swap-and-Pop & Iterator Invalidation
//
//   LEVEL 2 — Sorted Maintenance, Compaction & Dynamic Resizing
//     Phase 3: Sorted Insertion (std::lower_bound) & Unique Sorted Insert
//     Phase 4: Multi-Element Removal (Erase-Remove Idiom vs O(N^2) Pitfall)
//     Phase 5: Backward In-Place Sorted Merge & Amortized O(1) DynamicArray
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Insert/Delete at index (order preserved) : O(N) shifts
//   - Insert/Delete at back (amortized)         : O(1)
//   - Unordered delete (swap-and-pop)           : O(1)
//   - Multi-element compaction (Erase-Remove)   : O(N)
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: RIGHT-SHIFT ON INSERT (SINGLE & BATCH)
// ============================================================================
// Why must right-shifting iterate BACKWARD (`i = n - 1` down to `idx + 1`)?
//   Suppose `a = [10, 20, 30, _]` and we want to insert `99` at `idx = 1`.
//   - WRONG (forward): `a[2] = a[1]` overwrites `30` with `20` before `30` moves!
//   - RIGHT (backward): move `a[2]->a[3]`, then `a[1]->a[2]`, then write `a[1]=99`.

// [SIMPLE-1] Insert a single value at `idx` by shifting `[idx..n-1]` right.
// Complexity: O(N - idx) shifts (O(N) worst case at idx == 0, O(1) at back).
bool insertAt(std::vector<int>& a, size_t idx, int value) {
    if (idx > a.size()) return false;
    a.push_back(0); // Grow by 1 slot at the end
    for (size_t i = a.size() - 1; i > idx; --i) {
        a[i] = a[i - 1];
    }
    a[idx] = value;
    return true;
}

// [MEDIUM-1] Batch insert `count` copies (or a range) at `idx` in ONE pass:
// Calling `insertAt` `k` times would cost O(k * N) shifts.
// Growing by `k` once and shifting `[idx..oldN-1]` right by `k` positions
// costs only O(N + k) total!
bool insertBatchAt(std::vector<int>& a, size_t idx,
                   const std::vector<int>& block) {
    if (idx > a.size()) return false;
    if (block.empty()) return true;

    const size_t oldN = a.size();
    const size_t k = block.size();
    a.resize(oldN + k);

    // Shift existing tail [idx .. oldN - 1] right by k slots (backward!)
    for (size_t i = oldN; i > idx; --i) {
        a[i - 1 + k] = a[i - 1];
    }
    for (size_t j = 0; j < k; ++j) {
        a[idx + j] = block[j];
    }
    return true;
}

// ============================================================================
// LEVEL 1 — PHASE 2: LEFT-SHIFT DELETE, SWAP-AND-POP & INVALIDATION
// ============================================================================
// Left-shifting iterates FORWARD (`i = idx` up to `n - 2`) because `a[idx]` is
// being discarded, so overwriting `a[i]` with `a[i + 1]` is safe.
//
// ITERATOR INVALIDATION RULE FOR `std::vector`:
//   - `push_back` / `insert`: if capacity reallocates, ALL iterators, pointers,
//     and references into the vector are invalidated. Even without reallocation,
//     iterators at/after the insertion point are invalidated.
//   - `erase`: invalidates iterators and references at and after the erased
//     element (including `end()`).

// [SIMPLE-2] Erase element at `idx` while preserving order (O(N - idx) shifts).
bool eraseAt(std::vector<int>& a, size_t idx) {
    if (idx >= a.size()) return false;
    for (size_t i = idx; i + 1 < a.size(); ++i) {
        a[i] = a[i + 1];
    }
    a.pop_back();
    return true;
}

// [MEDIUM-2] Unordered O(1) Erase ("Swap-and-Pop"):
// When relative order of elements does NOT matter (e.g., active entity pool,
// particle list, unordered bag), overwrite `a[idx]` with `a.back()` and pop!
// Complexity: O(1) time, O(1) space — zero shifting!
bool eraseUnorderedAt(std::vector<int>& a, size_t idx) {
    if (idx >= a.size()) return false;
    a[idx] = a.back();
    a.pop_back();
    return true;
}

// ============================================================================
// LEVEL 2 — PHASE 3: MAINTAINING SORTED ORDER ON INSERT & DELETE
// ============================================================================

// [MEDIUM-3] Insert `value` into an already-sorted vector, keeping it sorted.
// Step 1: Binary search via `std::lower_bound` in O(log N) comparisons.
// Step 2: `vector::insert` shifts the suffix right in O(N) moves.
void insertSorted(std::vector<int>& sorted, int value) {
    auto it = std::lower_bound(sorted.begin(), sorted.end(), value);
    sorted.insert(it, value);
}

// [MEDIUM-4] Insert `value` only if it is NOT already present in `sorted`.
// Returns `true` if inserted, `false` if duplicate was skipped.
bool insertUniqueSorted(std::vector<int>& sorted, int value) {
    auto it = std::lower_bound(sorted.begin(), sorted.end(), value);
    if (it != sorted.end() && *it == value) {
        return false; // Already present
    }
    sorted.insert(it, value);
    return true;
}

// [MEDIUM-5] Binary-search + erase a value from a sorted vector.
bool eraseSortedValue(std::vector<int>& sorted, int value) {
    auto it = std::lower_bound(sorted.begin(), sorted.end(), value);
    if (it == sorted.end() || *it != value) {
        return false;
    }
    sorted.erase(it);
    return true;
}

// ============================================================================
// LEVEL 2 — PHASE 4: MULTI-ELEMENT REMOVAL (ERASE-REMOVE IDIOM)
// ============================================================================
// ANTI-PATTERN (O(N^2)):
//   Calling `eraseAt(a, i)` inside a loop every time `a[i] == target` shifts
//   the entire suffix repeatedly -> O(N^2) total work!
//
// SOLUTION (O(N) Two-Pointer Compaction / STL Erase-Remove Idiom):
//   Scan with `read` and copy kept elements to `write`, then `resize(write)`
//   once at the end. Every element is moved at most ONCE.

// [HARD-1] Manual two-pointer compaction (exact mechanics of `std::remove`).
size_t removeValueLinear(std::vector<int>& a, int target) {
    size_t write = 0;
    for (size_t read = 0; read < a.size(); ++read) {
        if (a[read] != target) {
            a[write++] = a[read];
        }
    }
    const size_t removed = a.size() - write;
    a.resize(write);
    return removed;
}

// [HARD-2] Idiomatic C++17 Erase-Remove with predicate:
// Removes all elements outside `[low, high]` in O(N) time, O(1) space.
void eraseOutsideRange(std::vector<int>& a, int low, int high) {
    a.erase(
        std::remove_if(a.begin(), a.end(),
                       [low, high](int x) { return x < low || x > high; }),
        a.end()
    );
}

// ============================================================================
// LEVEL 2 — PHASE 5: BACKWARD IN-PLACE MERGE & AMORTIZED DYNAMIC ARRAY
// ============================================================================

// [HARD-3] In-Place Merge of Two Sorted Arrays (LeetCode 88 Pattern):
// Given sorted `a` of logical length `m` (with total buffer size `m + n`, where
// the last `n` slots are unused padding) and sorted `b` of length `n`,
// merge `b` into `a` in O(m + n) time and O(1) extra space.
//
// Key insight: Merge from the BACK (`m + n - 1` down to `0`)! Merging from the
// front would overwrite unread elements of `a`; merging from the back writes
// only into guaranteed-free or already-consumed slots.
void mergeSortedInPlace(std::vector<int>& a, size_t m,
                        const std::vector<int>& b, size_t n) {
    assert(a.size() >= m + n && b.size() >= n);
    size_t i = m;
    size_t j = n;
    size_t write = m + n;

    while (j > 0) {
        if (i > 0 && a[i - 1] > b[j - 1]) {
            a[--write] = a[--i];
        } else {
            a[--write] = b[--j];
        }
    }
}

// [HARD-4] Mini DynamicArray illustrating Amortized O(1) pushBack:
// Doubling capacity on overflow means resizing from 1 -> 2 -> 4 -> ... -> N
// copies at most `1 + 2 + 4 + ... + N/2 < N` elements total across N pushes,
// so average cost per `pushBack` is O(1) ("amortized constant time").
class DynamicArray {
public:
    DynamicArray() : data_(nullptr), size_(0), capacity_(0) {}

    ~DynamicArray() { delete[] data_; }

    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    void pushBack(int val) {
        if (size_ == capacity_) {
            grow(capacity_ == 0 ? 2 : capacity_ * 2);
        }
        data_[size_++] = val;
    }

    bool insertAt(size_t idx, int val) {
        if (idx > size_) return false;
        if (size_ == capacity_) {
            grow(capacity_ == 0 ? 2 : capacity_ * 2);
        }
        for (size_t i = size_; i > idx; --i) {
            data_[i] = data_[i - 1];
        }
        data_[idx] = val;
        ++size_;
        return true;
    }

    bool eraseAt(size_t idx) {
        if (idx >= size_) return false;
        for (size_t i = idx; i + 1 < size_; ++i) {
            data_[i] = data_[i + 1];
        }
        --size_;
        return true;
    }

    int operator[](size_t idx) const { return data_[idx]; }
    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }

private:
    void grow(size_t newCap) {
        int* next = new int[newCap];
        for (size_t i = 0; i < size_; ++i) {
            next[i] = data_[i];
        }
        delete[] data_;
        data_ = next;
        capacity_ = newCap;
    }

    int* data_;
    size_t size_;
    size_t capacity_;
};

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced Example — Right-Shift Insert ===\n";
    // `insertAt({10, 20, 30}, 1, 99)`:
    //   1. push_back(0)  -> {10, 20, 30, 0}
    //   2. i=3: a[3]=a[2]-> {10, 20, 30, 30}
    //   3. i=2: a[2]=a[1]-> {10, 20, 20, 30}
    //   4. a[1] = 99     -> {10, 99, 20, 30}
    std::vector<int> v = {10, 20, 30};
    insertAt(v, 1, 99);
    std::cout << "  After insertAt(1, 99): ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced Example — Backward In-Place Merge ===\n";
    // a = [1, 4, 7, 0, 0, 0] (m=3), b = [2, 5, 6] (n=3)
    // Trace (write starts at 6, i=3, j=3):
    //   a[2]=7 > b[2]=6 -> a[5]=7, i=2
    //   a[1]=4 < b[2]=6 -> a[4]=6, j=2
    //   a[1]=4 < b[1]=5 -> a[3]=5, j=1
    //   a[1]=4 > b[0]=2 -> a[2]=4, i=1
    //   a[0]=1 < b[0]=2 -> a[1]=2, j=0
    //   j == 0 -> loop stops! Remaining a[0]=1 is already in place!
    // Result: [1, 2, 4, 5, 6, 7]
    std::vector<int> a = {1, 4, 7, 0, 0, 0};
    std::vector<int> b = {2, 5, 6};
    mergeSortedInPlace(a, 3, b, 3);
    std::cout << "  Merged in-place: ";
    for (int x : a) std::cout << x << " ";
    std::cout << "\n";
}

void runSelfTests() {
    // Phase 1 tests: single & batch insert
    std::vector<int> v = {10, 20, 30};
    assert(insertAt(v, 1, 99) && (v == std::vector<int>{10, 99, 20, 30}));
    assert(!insertAt(v, 10, 5)); // Out of bounds
    assert(insertBatchAt(v, 2, {7, 8}) &&
           (v == std::vector<int>{10, 99, 7, 8, 20, 30}));

    // Phase 2 tests: ordered erase vs O(1) swap-and-pop
    assert(eraseAt(v, 2) && (v == std::vector<int>{10, 99, 8, 20, 30}));
    assert(!eraseAt(v, 99));
    std::vector<int> bag = {10, 20, 30, 40};
    assert(eraseUnorderedAt(bag, 1) && (bag == std::vector<int>{10, 40, 30}));

    // Phase 3 tests: sorted insert / unique / erase
    std::vector<int> s = {10, 20, 40};
    insertSorted(s, 30);
    assert((s == std::vector<int>{10, 20, 30, 40}));
    assert(!insertUniqueSorted(s, 30)); // Duplicate rejected
    assert(insertUniqueSorted(s, 25));
    assert(eraseSortedValue(s, 20));
    assert(!eraseSortedValue(s, 999));
    assert((s == std::vector<int>{10, 25, 30, 40}));

    // Phase 4 tests: O(N) compaction & Erase-Remove
    std::vector<int> rem = {3, 1, 3, 2, 3, 4};
    assert(removeValueLinear(rem, 3) == 3);
    assert((rem == std::vector<int>{1, 2, 4}));

    std::vector<int> rng = {5, 12, 20, 35, 8, 15};
    eraseOutsideRange(rng, 10, 25);
    assert((rng == std::vector<int>{12, 20, 15}));

    // Phase 5 tests: backward merge & DynamicArray
    std::vector<int> mA = {1, 4, 7, 0, 0, 0};
    mergeSortedInPlace(mA, 3, {2, 5, 6}, 3);
    assert((mA == std::vector<int>{1, 2, 4, 5, 6, 7}));

    DynamicArray da;
    da.pushBack(10);
    da.pushBack(30);
    assert(da.insertAt(1, 20));
    assert(da.size() == 3 && da[0] == 10 && da[1] == 20 && da[2] == 30);
    assert(da.eraseAt(1));
    assert(da.size() == 2 && da[0] == 10 && da[1] == 30);

    std::cout << "\n[PASS] All A04 shifting & compaction assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
