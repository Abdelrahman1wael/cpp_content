// ============================================================================
// 01_06. Rule of Three, Rule of Five (Move Semantics) & Rule of Zero
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | DEEP C++17 KNOWLEDGE GUIDE
//
//   LEVEL 1 — Copy Semantics & The Rule of Three
//     Phase 1: Why Compiler-Generated Shallow Copy Causes Double-Free Crashes
//     Phase 2: Deep-Copy Constructor & Copy-and-Swap Assignment (`operator=`)
//     Phase 3: The Rule of Three (Destructor + Copy Ctor + Copy Assign)
//
//   LEVEL 2 — Move Semantics, Rule of Five & Rule of Zero
//     Phase 4: Lvalues vs Rvalues (`&&`), `std::move` & `noexcept` Move Ctor
//     Phase 5: The Rule of Zero (Prefer `std::vector` / `std::unique_ptr`)
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Deep Copy : O(N) time & O(N) heap allocation
//   - Move      : O(1) pointer steal! Zero heap allocation!
// ============================================================================

#include <algorithm>   // std::copy, std::swap
#include <cassert>     // assert()
#include <iostream>    // std::cout
#include <string>      // std::string
#include <utility>     // std::move, std::exchange
#include <vector>      // std::vector

// ============================================================================
// LEVEL 1 & 2 — MANAGED BUFFER IMPLEMENTING THE RULE OF FIVE
// ============================================================================
//
// RULE OF THREE: If a class manages a raw resource, define:
//   1. Destructor               `~ManagedBuffer()`
//   2. Copy Constructor         `ManagedBuffer(const ManagedBuffer&)`
//   3. Copy Assignment          `ManagedBuffer& operator=(const ManagedBuffer&)`
//
// RULE OF FIVE: Add Move operations for O(1) transfers of temporaries:
//   4. Move Constructor         `ManagedBuffer(ManagedBuffer&&) noexcept`
//   5. Move Assignment          `ManagedBuffer& operator=(ManagedBuffer&&) noexcept`
//
// Note: Marking move operations `noexcept` allows `std::vector` to MOVE
// elements instead of copying them during reallocation!
// ============================================================================

class ManagedBuffer {
private:
    size_t len = 0;
    int* data = nullptr;

public:
    explicit ManagedBuffer(size_t n = 0, int initVal = 0)
        : len(n), data(n > 0 ? new int[n] : nullptr) {
        for (size_t i = 0; i < len; ++i) data[i] = initVal;
    }

    // 1. Destructor
    ~ManagedBuffer() {
        delete[] data;
    }

    // 2. Copy Constructor (Deep Copy — O(N))
    ManagedBuffer(const ManagedBuffer& other)
        : len(other.len), data(other.len > 0 ? new int[other.len] : nullptr) {
        if (data) std::copy(other.data, other.data + len, data);
    }

    // 3. Copy Assignment (Copy-and-Swap Idiom — strong exception safety!)
    ManagedBuffer& operator=(const ManagedBuffer& other) {
        if (this == &other) return *this;
        ManagedBuffer temp(other); // May throw before mutating `this`
        std::swap(len, temp.len);
        std::swap(data, temp.data);
        return *this;
    }

    // 4. Move Constructor (O(1) pointer steal!)
    ManagedBuffer(ManagedBuffer&& other) noexcept
        : len(std::exchange(other.len, 0)),
          data(std::exchange(other.data, nullptr)) {}

    // 5. Move Assignment (O(1) steal + release own old buffer)
    ManagedBuffer& operator=(ManagedBuffer&& other) noexcept {
        if (this == &other) return *this;
        delete[] data;
        len = std::exchange(other.len, 0);
        data = std::exchange(other.data, nullptr);
        return *this;
    }

    size_t size() const { return len; }
    int& operator[](size_t i) { return data[i]; }
    int operator[](size_t i) const { return data[i]; }
    const int* rawPtr() const { return data; }
};

// ============================================================================
// PHASE 5: RULE OF ZERO (PREFERRED IN MODERN C++17)
// ============================================================================
// By using `std::vector<int>` instead of `int*`, the compiler-generated
// destructor, copy, and move operations are ALREADY 100% safe and optimal!
struct RuleOfZeroBuffer {
    std::string label;
    std::vector<int> values;
};

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of Copy vs Move on `ManagedBuffer`:
//   1. `ManagedBuffer a(4, 7);`
//      - `a.data` points to Heap Block X (`[7, 7, 7, 7]`), `a.len == 4`.
//   2. `ManagedBuffer b = a;` (Copy Constructor):
//      - Allocates NEW Heap Block Y (`[7, 7, 7, 7]`), `b.data != a.data`.
//      - Modifying `b[0] = 99` leaves `a[0] == 7` (independent!).
//   3. `const int* origPtr = a.rawPtr();`
//      `ManagedBuffer c = std::move(a);` (Move Constructor):
//      - `c.data` steals `origPtr` (Heap Block X) in O(1) — NO allocation!
//      - `a.data` is set to `nullptr`, `a.len` is set to `0` (valid empty state).
//      - When `a` is destroyed, `delete[] nullptr` is a safe no-op!
// ============================================================================

int main() {
    std::cout << "=== 01_06: Rule of Three, Five & Zero (2 Levels) ===\n";

    ManagedBuffer a(4, 7);
    const int* blockX = a.rawPtr();

    // Deep copy test
    ManagedBuffer b = a;
    assert(b.rawPtr() != blockX);
    b[0] = 99;
    assert(a[0] == 7 && b[0] == 99);

    // Move test (O(1) pointer steal)
    ManagedBuffer c = std::move(a);
    assert(c.rawPtr() == blockX && c.size() == 4 && c[0] == 7);
    assert(a.rawPtr() == nullptr && a.size() == 0);

    // Rule of Zero test
    RuleOfZeroBuffer z1{"Metrics", {1, 2, 3}};
    RuleOfZeroBuffer z2 = std::move(z1);
    assert(z2.values.size() == 3 && z1.values.empty());

    std::cout << "All Rule of Five & Move Semantics assertions passed!\n";
    return 0;
}
