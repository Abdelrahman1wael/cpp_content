// ============================================================================
// 01_07. Operator Overloading & Custom Range-For Iterators
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | DEEP C++17 KNOWLEDGE GUIDE
//
//   LEVEL 1 — Value-Type Operator Overloading
//     Phase 1: Arithmetic (`+`, `+=`) & Comparison (`==`, `!=`, `<`)
//     Phase 2: Stream Insertion (`friend std::ostream& operator<<`)
//     Phase 3: Prefix (`++x`) vs Postfix (`x++`) Increment Semantics
//
//   LEVEL 2 — Subscript Operators & Custom `begin()` / `end()` Iterators
//     Phase 4: Dual `operator[]` (`T&` mutable vs `const T&` read-only)
//     Phase 5: Making a Custom Class Work with C++17 Range-Based `for` Loops
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Vector2D arithmetic / comparison : O(1)
//   - FixedRing3 iteration             : O(1) per step
// ============================================================================

#include <algorithm>   // std::sort
#include <array>       // std::array
#include <cassert>     // assert()
#include <iostream>    // std::cout, std::ostream
#include <sstream>     // std::ostringstream
#include <vector>      // std::vector

// ============================================================================
// LEVEL 1 — VALUE-TYPE OPERATOR OVERLOADING
// ============================================================================

struct Vec2 {
    int x = 0;
    int y = 0;

    Vec2& operator+=(const Vec2& rhs) {
        x += rhs.x;
        y += rhs.y;
        return *this;
    }

    // Prefix ++: increments and returns *this by reference (O(1), no copy!)
    Vec2& operator++() {
        ++x;
        ++y;
        return *this;
    }

    // Postfix ++(int): saves old copy, increments, returns old copy
    Vec2 operator++(int) {
        Vec2 old = *this;
        ++(*this);
        return old;
    }

    bool operator==(const Vec2& rhs) const { return x == rhs.x && y == rhs.y; }
    bool operator!=(const Vec2& rhs) const { return !(*this == rhs); }
    bool operator<(const Vec2& rhs) const {
        return (x != rhs.x) ? (x < rhs.x) : (y < rhs.y);
    }

    friend std::ostream& operator<<(std::ostream& os, const Vec2& v) {
        return os << "(" << v.x << ", " << v.y << ")";
    }
};

// Non-member binary `+` implemented in terms of `+=` (supports symmetry!)
Vec2 operator+(Vec2 lhs, const Vec2& rhs) {
    lhs += rhs;
    return lhs;
}

// ============================================================================
// LEVEL 2 — SUBSCRIPT & CUSTOM RANGE-FOR CONTAINER
// ============================================================================
// Any class that provides `begin()` and `end()` (returning pointers or iterators)
// automatically works with `for (auto x : container)` and STL algorithms!
// ============================================================================

template <typename T, size_t N>
class FixedBuffer {
private:
    std::array<T, N> buf{};

public:
    T& operator[](size_t i) { return buf[i]; }
    const T& operator[](size_t i) const { return buf[i]; }

    auto begin() { return buf.begin(); }
    auto end() { return buf.end(); }
    auto begin() const { return buf.begin(); }
    auto end() const { return buf.end(); }
};

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of `for (int v : fb)` on `FixedBuffer<int, 3>`:
//   Compiler lowers `for (int v : fb)` into:
//     auto it = fb.begin();
//     auto endIt = fb.end();
//     for (; it != endIt; ++it) { int v = *it; ... }
//   Because `FixedBuffer` exposes `begin()` and `end()`, it works seamlessly
//   with range-for loops AND `std::sort(fb.begin(), fb.end())`!
// ============================================================================

int main() {
    std::cout << "=== 01_07: Operator Overloading & Iterators (2 Levels) ===\n";

    Vec2 a{1, 2}, b{3, 4};
    assert((a + b) == (Vec2{4, 6}));

    Vec2 old = a++;
    assert(old == (Vec2{1, 2}) && a == (Vec2{2, 3}));
    assert(++a == (Vec2{3, 4}));

    std::ostringstream oss;
    oss << a;
    assert(oss.str() == "(3, 4)");

    FixedBuffer<int, 3> fb;
    fb[0] = 30; fb[1] = 10; fb[2] = 20;
    std::sort(fb.begin(), fb.end());

    int sum = 0;
    for (int v : fb) sum += v;
    assert(sum == 60 && fb[0] == 10 && fb[2] == 30);

    std::cout << "All operator overloading & iterator assertions passed!\n";
    return 0;
}
