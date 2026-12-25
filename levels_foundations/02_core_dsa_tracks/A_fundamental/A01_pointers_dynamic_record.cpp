// ============================================================================
// A01. Pointers — Dynamic Records, Const Correctness & Memory Lifecycle
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> A Fundamental
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <memory>, <string>, <vector>)
//
// WHAT THIS FILE COVERS:
//   1. Pointer Fundamentals: &, *, ->, nullptr, sizeof(T*), pointer arithmetic
//   2. Const Correctness: const T*, T* const, const T* const (read right-to-left)
//   3. Heap Allocation Lifecycle: new / delete, new[] / delete[], dangling ptrs
//   4. [SIMPLE]   Heap record creation, null-safe mutation, pointer swapping
//   5. [MEDIUM]   Deep copy vs shallow copy, non-owning views, cohort averages
//   6. [HARD]     Multi-criteria pointer selection & two-pointer array partition
//   7. [HARD]     Manual RAII wrapper (Rule of 3/5) vs std::unique_ptr bridge
//   8. Step-by-step traced walkthroughs & leak-free <cassert> self-test suite
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

struct Record {
    int id;
    std::string name;
    int priority; // 1 (lowest) .. 5 (highest)
    int score;    // 0 .. 100
};

// ============================================================================
// SECTION 1: POINTER FUNDAMENTALS, ARITHMETIC & CONST CORRECTNESS
// ============================================================================
// A pointer stores a memory address (typically 8 bytes on 64-bit systems,
// regardless of whether it points to a 1-byte char or a 100-byte struct).
//
// Key operators:
//   &x       -> Address-of: yields a pointer `T*` to variable `x`.
//   *p       -> Dereference: accesses the `T` object at address `p`.
//   p->field -> Shorthand for `(*p).field` when `p` points to a struct/class.
//   nullptr  -> Type-safe null pointer literal (std::nullptr_t). Always prefer
//               `nullptr` over `NULL` or `0`.
//
// Pointer arithmetic on contiguous arrays:
//   If `int* ptr = arr;` and `sizeof(int) == 4`, then `ptr + 1` advances the
//   raw byte address by `1 * sizeof(int) = 4` bytes, NOT 1 byte!
//   `*(arr + i)` is identical to `arr[i]`.
//
// Reading `const` declarations RIGHT-TO-LEFT:
//   const int* p1       -> p1 is a pointer to a const int (data read-only)
//   int* const p2       -> p2 is a const pointer to a mutable int (addr fixed)
//   const int* const p3 -> p3 is a const pointer to a const int (both fixed)

void demonstratePointerFundamentals() {
    std::cout << "=== 1. Pointer Fundamentals & Const Correctness ===\n";

    int value = 42;
    int other = 99;

    // 1a. Address-of & dereference
    int* ptr = &value;
    *ptr += 8; // value is now 50
    std::cout << "  value=" << value << ", *ptr=" << *ptr
              << ", sizeof(ptr)=" << sizeof(ptr) << " bytes\n";

    // 1b. Pointer to const (can rebind pointer, cannot mutate target)
    const int* readOnlyView = &value;
    // *readOnlyView = 10; // COMPILE ERROR: target is const
    readOnlyView = &other; // OK: pointer itself is not const
    std::cout << "  readOnlyView now points to other=" << *readOnlyView << "\n";

    // 1c. Const pointer (cannot rebind pointer, can mutate target)
    int* const fixedSlot = &value;
    *fixedSlot = 75; // OK: target is mutable
    // fixedSlot = &other; // COMPILE ERROR: pointer itself is const
    std::cout << "  fixedSlot mutated value=" << value << "\n";

    // 1d. Pointer arithmetic across a stack array
    int scores[4] = {10, 20, 30, 40};
    int* walk = scores; // decays to &scores[0]
    std::cout << "  array via pointer arithmetic: ";
    for (int i = 0; i < 4; ++i) {
        std::cout << *(walk + i) << " ";
    }
    std::cout << "\n";

    // 1e. Null pointer safety check
    int* maybeNull = nullptr;
    if (maybeNull == nullptr) {
        std::cout << "  maybeNull is safely nullptr (never dereference!)\n";
    }
}

// ============================================================================
// SECTION 2: SIMPLE HEAP OPERATIONS (SINGLE OBJECT LIFECYCLE)
// ============================================================================
// Heap memory allocated with `new T{...}` persists until explicitly released
// with `delete p;`. Failing to call `delete` causes a memory leak; using `p`
// after `delete p` is a dangling-pointer bug (Undefined Behavior).
// Best practice when manually deleting: immediately set `p = nullptr;`.

// [SIMPLE-1] Allocate a single Record on the heap.
// Complexity: O(1) allocation + string copy.
Record* createRecord(int id, const std::string& name, int priority, int score) {
    return new Record{
        id,
        name,
        std::clamp(priority, 1, 5),
        std::clamp(score, 0, 100)
    };
}

// [SIMPLE-2] Update score safely via pointer (null-guard prevents crash).
// Complexity: O(1).
void applyScoreDelta(Record* r, int delta) {
    if (!r) return;
    r->score = std::clamp(r->score + delta, 0, 100);
}

// [SIMPLE-3] Swap two Record* pointers via reference-to-pointer (Record*&).
// Passing `Record*` by value would only swap local copies! Passing `Record*&`
// swaps the caller's actual pointer variables in O(1) without copying Records.
void swapRecordPointers(Record*& a, Record*& b) {
    Record* tmp = a;
    a = b;
    b = tmp;
}

// [SIMPLE-4] Destroy a single heap Record and null out the caller's pointer.
void destroyRecord(Record*& r) {
    delete r;
    r = nullptr; // Prevents dangling pointer / accidental double-delete
}

// ============================================================================
// SECTION 3: MEDIUM PATTERNS (DEEP COPY, NON-OWNING VIEWS, AGGREGATION)
// ============================================================================
// SHALLOW COPY vs DEEP COPY:
//   - Shallow copy: `Record* b = a;` copies only the 8-byte address. Both `a`
//     and `b` point to the SAME heap object; mutating `b->score` mutates `a`,
//     and deleting both causes a double-free crash!
//   - Deep copy: allocates a brand-new `Record` on the heap with copied fields.

// [MEDIUM-1] Deep-copy a Record snapshot so edits do not affect the original.
// Complexity: O(1) (plus string size).
Record* cloneRecordSnapshot(const Record* src) {
    if (!src) return nullptr;
    return new Record{
        src->id,
        src->name + " (Snapshot)",
        src->priority,
        src->score
    };
}

// [MEDIUM-2] Compute average score across a pointer-based collection.
// Uses `const Record*` to guarantee the function cannot mutate any Record.
// Complexity: O(N) time, O(1) extra space.
double averageScore(const std::vector<Record*>& records) {
    double sum = 0.0;
    int count = 0;
    for (const Record* r : records) {
        if (r != nullptr) {
            sum += r->score;
            ++count;
        }
    }
    return count > 0 ? (sum / count) : 0.0;
}

// [MEDIUM-3] Return a non-owning filtered view (`std::vector<const Record*>`).
// Important ownership rule: callers MUST NOT `delete` pointers from this view
// because the primary container owns the heap allocations.
std::vector<const Record*> filterByMinScore(const std::vector<Record*>& records,
                                            int minScore) {
    std::vector<const Record*> view;
    for (const Record* r : records) {
        if (r && r->score >= minScore) {
            view.push_back(r);
        }
    }
    return view;
}

// ============================================================================
// SECTION 4: HARD PATTERNS (MULTI-CRITERIA SCAN, PARTITION, RAII)
// ============================================================================

// [HARD-1] Find highest-priority record (highest `priority`, tie-break lowest
// `score`, then lowest `id`). Returns nullptr if no non-null records exist.
// Complexity: O(N) time, O(1) space.
Record* findHighestPriorityRecord(const std::vector<Record*>& records) {
    Record* best = nullptr;
    for (Record* r : records) {
        if (!r) continue;
        if (!best ||
            r->priority > best->priority ||
            (r->priority == best->priority && r->score < best->score) ||
            (r->priority == best->priority && r->score == best->score && r->id < best->id)) {
            best = r;
        }
    }
    return best;
}

// [HARD-2] Two-pointer in-place partition on a vector of `Record*`:
// Moves all non-null records with `score >= threshold` to the front, and all
// others (or nullptrs) to the back, swapping only 8-byte pointers in O(N).
// Returns the count of elements in the left (passing) partition.
size_t partitionByScoreThreshold(std::vector<Record*>& records, int threshold) {
    size_t left = 0;
    size_t right = records.size();
    while (left < right) {
        if (records[left] && records[left]->score >= threshold) {
            ++left;
        } else {
            --right;
            swapRecordPointers(records[left], records[right]);
        }
    }
    return left;
}

// [HARD-3] Release every heap-allocated Record in a cohort and clear it safely.
void freeRecordCohort(std::vector<Record*>& cohort) {
    for (Record*& r : cohort) {
        destroyRecord(r);
    }
    cohort.clear();
}

// [HARD-4] Mini RAII Ownership Class (Why Modern C++ Prefers RAII):
// Raw `new[]` / `delete[]` is error-prone when exceptions or early returns
// occur. Wrapping a dynamic array in a class whose destructor calls `delete[]`
// guarantees deterministic cleanup. To prevent double-free, we either delete
// copy operations or implement deep copy + move semantics (Rule of 5).
class ScopedIntBuffer {
public:
    explicit ScopedIntBuffer(size_t n, int initVal = 0)
        : size_(n), data_(n > 0 ? new int[n] : nullptr) {
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = initVal;
        }
    }

    ~ScopedIntBuffer() {
        delete[] data_; // Must use delete[] to match new[]!
    }

    // Deep-copy constructor
    ScopedIntBuffer(const ScopedIntBuffer& other)
        : size_(other.size_), data_(other.size_ > 0 ? new int[other.size_] : nullptr) {
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    // Copy-and-swap assignment
    ScopedIntBuffer& operator=(ScopedIntBuffer other) noexcept {
        swap(*this, other);
        return *this;
    }

    // Move constructor
    ScopedIntBuffer(ScopedIntBuffer&& other) noexcept
        : size_(other.size_), data_(other.data_) {
        other.size_ = 0;
        other.data_ = nullptr;
    }

    friend void swap(ScopedIntBuffer& a, ScopedIntBuffer& b) noexcept {
        std::swap(a.size_, b.size_);
        std::swap(a.data_, b.data_);
    }

    int& operator[](size_t idx) { return data_[idx]; }
    const int& operator[](size_t idx) const { return data_[idx]; }
    size_t size() const { return size_; }

private:
    size_t size_;
    int* data_;
};

// ============================================================================
// SECTION 5: STEP-BY-STEP TRACED WALKTHROUGHS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== 2. Traced Example A: Shallow Alias vs Deep Snapshot ===\n";
    // Step 1: Allocate r1 -> heap address H1 = {101, "Alpha", priority=2, score=78}
    // Step 2: applyScoreDelta(r1, +5) -> H1.score becomes 83
    // Step 3: Record* alias = r1;     -> alias ALSO points to H1 (shallow!)
    // Step 4: Record* snap = cloneRecordSnapshot(r1);
    //         -> allocates H2 = {101, "Alpha (Snapshot)", priority=2, score=83}
    // Step 5: applyScoreDelta(r1, -10) -> H1.score becomes 73,
    //         alias->score is 73 (same object), snap->score stays 83 (isolated!)
    Record* r1 = createRecord(101, "Alpha", 2, 78);
    applyScoreDelta(r1, 5);
    Record* alias = r1;
    Record* snap = cloneRecordSnapshot(r1);
    applyScoreDelta(r1, -10);

    std::cout << "  r1->score=" << r1->score
              << ", alias->score=" << alias->score
              << ", snap->score=" << snap->score << "\n";
    destroyRecord(r1);
    alias = nullptr; // r1 was deleted, so alias must never be dereferenced again
    destroyRecord(snap);

    std::cout << "\n=== 3. Traced Example B: Two-Pointer Partition (threshold=70) ===\n";
    // Initial pointers:
    //   [0]=50, [1]=85, [2]=60, [3]=90
    // Trace (left=0, right=4):
    //   Iter 1: left=0 (score 50 < 70) -> right=3, swap([0],[3]) -> [90, 85, 60, 50]
    //   Iter 2: left=0 (score 90 >= 70) -> left=1
    //   Iter 3: left=1 (score 85 >= 70) -> left=2
    //   Iter 4: left=2 (score 60 < 70) -> right=2, swap([2],[2]) -> [90, 85, 60, 50]
    //   Loop stops (left == right == 2). Left partition [0..2) has {90, 85}.
    std::vector<Record*> cohort = {
        createRecord(1, "R1", 2, 50),
        createRecord(2, "R2", 3, 85),
        createRecord(3, "R3", 1, 60),
        createRecord(4, "R4", 4, 90)
    };
    size_t passCount = partitionByScoreThreshold(cohort, 70);
    std::cout << "  passCount=" << passCount << " -> passing scores: ";
    for (size_t i = 0; i < passCount; ++i) {
        std::cout << cohort[i]->score << " ";
    }
    std::cout << "\n";
    freeRecordCohort(cohort);

    std::cout << "\n=== 4. Traced Example C: Modern C++ std::unique_ptr Bridge ===\n";
    // In production C++17, prefer std::unique_ptr<Record> over raw `new`/`delete`:
    auto smartRec = std::make_unique<Record>(Record{201, "Smart", 5, 95});
    applyScoreDelta(smartRec.get(), 3); // `.get()` lends a non-owning raw pointer
    std::cout << "  unique_ptr Record: " << smartRec->name
              << " -> " << smartRec->score << " (auto-freed at scope exit)\n";
}

// ============================================================================
// SECTION 6: SELF-TESTS (<cassert>)
// ============================================================================

void runSelfTests() {
    // Test 1: createRecord clamping & null-safe applyScoreDelta
    Record* r = createRecord(10, "Test", 9, 150);
    assert(r != nullptr);
    assert(r->priority == 5);
    assert(r->score == 100);
    applyScoreDelta(r, -25);
    assert(r->score == 75);
    applyScoreDelta(nullptr, 10); // must not crash
    destroyRecord(r);
    assert(r == nullptr);

    // Test 2: swapRecordPointers
    Record* a = createRecord(1, "A", 1, 40);
    Record* b = createRecord(2, "B", 2, 80);
    swapRecordPointers(a, b);
    assert(a->id == 2 && b->id == 1);
    destroyRecord(a);
    destroyRecord(b);

    // Test 3: Deep copy isolation
    Record* orig = createRecord(101, "Base", 2, 78);
    Record* snap = cloneRecordSnapshot(orig);
    applyScoreDelta(orig, 12);
    assert(orig->score == 90);
    assert(snap->score == 78);
    assert(snap->name == "Base (Snapshot)");
    destroyRecord(orig);
    destroyRecord(snap);

    // Test 4: averageScore, filterByMinScore, findHighestPriorityRecord
    std::vector<Record*> cohort = {
        createRecord(101, "Maya", 2, 78),
        createRecord(102, "Omar", 4, 64),
        createRecord(103, "Kareem", 4, 52),
        nullptr
    };
    assert(averageScore(cohort) > 64.6 && averageScore(cohort) < 64.7);

    auto highScores = filterByMinScore(cohort, 64);
    assert(highScores.size() == 2);

    Record* urgent = findHighestPriorityRecord(cohort);
    assert(urgent != nullptr && urgent->id == 103); // priority 4, lowest score 52

    // Test 5: partitionByScoreThreshold
    size_t passing = partitionByScoreThreshold(cohort, 64);
    assert(passing == 2);
    for (size_t i = 0; i < passing; ++i) {
        assert(cohort[i] && cohort[i]->score >= 64);
    }
    freeRecordCohort(cohort);
    assert(cohort.empty());

    // Test 6: ScopedIntBuffer (Rule of 5 deep copy & move)
    ScopedIntBuffer buf1(3, 7);
    buf1[1] = 42;
    ScopedIntBuffer buf2 = buf1; // deep copy
    buf2[1] = 99;
    assert(buf1[1] == 42 && buf2[1] == 99);
    ScopedIntBuffer buf3 = std::move(buf2);
    assert(buf3.size() == 3 && buf3[1] == 99 && buf2.size() == 0);

    std::cout << "\n[PASS] All pointer & memory-lifecycle self-tests passed!\n";
}

int main() {
    demonstratePointerFundamentals();
    runTracedExamples();
    runSelfTests();
    return 0;
}
