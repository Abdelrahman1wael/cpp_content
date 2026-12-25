// ============================================================================
// 01_01. Pointers, Stack vs Heap Memory & Dynamic Buffer Management
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Foundations of Pointers & Memory
//     Phase 1: Addresses (&), Dereferencing (*) & Pointer Arithmetic
//     Phase 2: Pointers to Structs (->) & Pass-by-Address Functions
//     Phase 3: Stack vs Heap (new / delete / new[] / delete[] / nullptr)
//
//   LEVEL 2 — Safe Dynamic Buffers, Deep Copy & Pitfall Prevention
//     Phase 4: Avoiding Memory Leaks, Double-Free & Dangling Pointers
//     Phase 5: Dynamic Buffer Resizing & Deep-Copy Cloning Utilities
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Pointer dereference / swap / arithmetic : O(1) time, O(1) space
//   - Dynamic buffer resize / peak search     : O(N) time, O(N) space
// ============================================================================

#include <cassert>     // assert()
#include <iostream>    // std::cout
#include <string>      // std::string

// ============================================================================
// LEVEL 1 — FOUNDATIONS OF POINTERS & MEMORY
// ============================================================================

// ----------------------------------------------------------------------------
// PHASE 1: Addresses (&), Dereferencing (*) & Pointer Arithmetic
// ----------------------------------------------------------------------------
// A pointer stores a MEMORY ADDRESS rather than a direct value:
//   int x = 42;      // x lives on the stack (say at address 0x1000)
//   int* p = &x;     // p holds 0x1000
//   *p = 99;         // dereference: writes 99 into address 0x1000 (x is now 99!)
//
// Pointer arithmetic scales automatically by `sizeof(T)`:
//   If `arr` starts at 0x2000 and `sizeof(int) == 4`:
//     `p + 0` -> 0x2000 (arr[0])
//     `p + 1` -> 0x2004 (arr[1])
//     `p + 2` -> 0x2008 (arr[2])
// ----------------------------------------------------------------------------

void demonstratePointerBasics() {
    std::cout << "\n--- [Level 1 | Phase 1] Pointers & Arithmetic ---\n";
    int x = 10;
    int* px = &x;
    *px += 5; // x becomes 15

    int arr[3] = {100, 200, 300};
    int* p = arr; // Array decays to pointer to arr[0]
    std::cout << "x=" << x << ", arr[0]=" << *p << ", arr[2]=" << *(p + 2) << "\n";
}

// ----------------------------------------------------------------------------
// PHASE 2: Pointers to Structs (->) & Pass-by-Address
// ----------------------------------------------------------------------------
// `ptr->member` is syntactic sugar for `(*ptr).member`.
// ----------------------------------------------------------------------------

struct UserAccount {
    std::string username;
    int level;
    int points;
};

void swapInts(int* a, int* b) {
    if (!a || !b) return;
    int temp = *a;
    *a = *b;
    *b = temp;
}

// ----------------------------------------------------------------------------
// PHASE 3: Stack vs Heap (new / delete / new[] / delete[])
// ----------------------------------------------------------------------------
//   - Stack memory: Automatic lifetime, fast, fixed scope.
//   - Heap memory (`new` / `new[]`): Manual lifetime, persists until `delete`
//     or `delete[]`. Mismatching `new[]` with `delete` (without `[]`) is UB!
// ----------------------------------------------------------------------------

// ============================================================================
// LEVEL 2 — DYNAMIC BUFFERS, DEEP COPY & PITFALL PREVENTION
// ============================================================================

// Phase 4 & 5A: Find peak value in a raw dynamic array
int findMaxInBuffer(const int* buf, int count) {
    if (!buf || count <= 0) return 0;
    int best = buf[0];
    for (int i = 1; i < count; ++i) {
        if (buf[i] > best) best = buf[i];
    }
    return best;
}

// Phase 5B: Resize a heap-allocated int[] buffer safely without leaking oldBuf
int* resizeIntBuffer(int* oldBuf, int oldSize, int newSize) {
    int* newBuf = new int[newSize]{}; // Zero-initialized
    int copyCount = (oldSize < newSize) ? oldSize : newSize;
    for (int i = 0; i < copyCount; ++i) {
        newBuf[i] = oldBuf[i];
    }
    delete[] oldBuf; // Free old block!
    return newBuf;
}

// Phase 5C: Deep-copy a struct on the heap
UserAccount* cloneAccount(const UserAccount* src) {
    if (!src) return nullptr;
    return new UserAccount{src->username, src->level, src->points};
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of `resizeIntBuffer(buf, 3, 5)`:
//   1. `int* buf = new int[3]{10, 25, 18};`
//      - Heap block A (3 ints): [10, 25, 18]
//   2. `buf = resizeIntBuffer(buf, 3, 5);`
//      - Allocates Heap block B (5 ints, zeroed): [0, 0, 0, 0, 0]
//      - `copyCount = min(3, 5) = 3` -> copies [10, 25, 18] into block B:
//        Block B = [10, 25, 18, 0, 0]
//      - `delete[] oldBuf` frees Heap block A (no memory leak!).
//      - Returns pointer to Heap block B; `buf` now points to block B.
//   3. Caller writes `buf[3] = 42; buf[4] = 30;` -> [10, 25, 18, 42, 30].
//   4. `findMaxInBuffer(buf, 5)` scans indices 0..4 and returns 42.
//   5. `delete[] buf; buf = nullptr;` frees block B and prevents dangling use!
// ============================================================================

void runTracedTests() {
    std::cout << "\n--- [Level 2 | Phase 6] Traced Pointer & Heap Tests ---\n";

    int a = 5, b = 9;
    swapInts(&a, &b);
    assert(a == 9 && b == 5);

    int* buf = new int[3]{10, 25, 18};
    buf = resizeIntBuffer(buf, 3, 5);
    buf[3] = 42;
    buf[4] = 30;
    assert(findMaxInBuffer(buf, 5) == 42);
    delete[] buf;
    buf = nullptr;

    UserAccount orig{"alex", 3, 120};
    UserAccount* copy = cloneAccount(&orig);
    copy->points += 30;
    assert(orig.points == 120); // Original untouched (deep copy!)
    assert(copy->points == 150);
    delete copy;
    copy = nullptr;

    std::cout << "All pointer & memory assertions passed!\n";
}

int main() {
    std::cout << "====================================================\n";
    std::cout << " 01_01: Pointers & Dynamic Memory (2 Levels)\n";
    std::cout << "====================================================\n";

    demonstratePointerBasics();
    runTracedTests();
    return 0;
}
