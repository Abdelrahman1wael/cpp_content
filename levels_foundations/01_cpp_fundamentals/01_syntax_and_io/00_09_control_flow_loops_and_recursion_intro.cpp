// ============================================================================
// 00_09. Deep Dive: Control Flow, Loops, Loop Invariants & Recursion Mechanics
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | DEEP C++17 KNOWLEDGE GUIDE
//
//   LEVEL 1 — Branching, Loops & Classic Pitfalls
//     Phase 1: C++17 `if (init; cond)`, Ternary `?:` Pitfalls & `[[fallthrough]]`
//     Phase 2: Range-for (`auto` vs `const auto&` vs `auto&`), `while` vs `do-while`
//     Phase 3: Classic Loop Bugs (Unsigned Underflow, Off-by-One, Invalidation)
//
//   LEVEL 2 — Loop Invariants, Matrix Exits & Call-Stack Recursion
//     Phase 4: Proving Correctness with Loop Invariants & Clean Multi-Loop Exit
//     Phase 5: Call-Stack Frames, Base Cases, Tail Recursion & Iterative Conversion
//     Phase 6: Step-by-Step Comment-Traced Examples & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Loop invariant max / search : O(N) time, O(1) space
//   - Recursive factorial(N)      : O(N) time, O(N) stack space (iterative = O(1) space!)
//   - Euclidean GCD(a, b)         : O(log(min(a, b))) time, O(1) space
// ============================================================================

#include <cassert>     // assert()
#include <iostream>    // std::cout
#include <string>      // std::string
#include <unordered_map>
#include <vector>      // std::vector

// ============================================================================
// LEVEL 1 — BRANCHING, LOOPS & CLASSIC PITFALLS
// ============================================================================

// ----------------------------------------------------------------------------
// PHASE 1: C++17 `if (init; cond)`, Ternary `?:` & `switch [[fallthrough]]`
// ----------------------------------------------------------------------------
// 1. C++17 `if (init; cond)`:
//    Limits the scope of temporary lookup variables to the `if`/`else` block!
//      if (auto it = map.find(key); it != map.end()) { ... }
//    `it` does NOT leak into the outer scope!
//
// 2. Ternary `cond ? exprA : exprB`:
//    BOTH `exprA` and `exprB` MUST be convertible to a common type.
//    `cond ? 1 : "no"` fails to compile!
//
// 3. `switch` fallthrough:
//    In C++17, if you INTENTIONALLY omit `break` between cases, mark it with
//    `[[fallthrough]];` so `-Wimplicit-fallthrough` knows it's intentional!
// ----------------------------------------------------------------------------

int accessLevelForRole(int roleCode) {
    int permissions = 0;
    switch (roleCode) {
        case 3: // Admin gets Tier 3 + Tier 2 + Tier 1
            permissions += 4;
            [[fallthrough]];
        case 2: // Editor gets Tier 2 + Tier 1
            permissions += 2;
            [[fallthrough]];
        case 1: // Viewer gets Tier 1
            permissions += 1;
            break;
        default:
            permissions = 0;
            break;
    }
    return permissions; // Role 3 -> 7, Role 2 -> 3, Role 1 -> 1
}

std::string lookupWithIfInit(const std::unordered_map<int, std::string>& table, int key) {
    if (auto it = table.find(key); it != table.end()) {
        return it->second;
    } else {
        return "MISSING"; // `it` is still in scope in `else`, destroyed right after `}`!
    }
}

// ----------------------------------------------------------------------------
// PHASE 2: Range-for (`auto` vs `const auto&` vs `auto&`)
// ----------------------------------------------------------------------------
//   - `for (auto x : vec)`        -> COPIES every element (slow for strings/vectors!)
//   - `for (const auto& x : vec)` -> ZERO-COPY read-only reference (default choice!)
//   - `for (auto& x : vec)`       -> ZERO-COPY mutable reference (modifies in place!)
// ----------------------------------------------------------------------------

void scaleAllInPlace(std::vector<int>& nums, int factor) {
    for (int& x : nums) {
        x *= factor;
    }
}

// ----------------------------------------------------------------------------
// PHASE 3: Classic Loop Bugs (Especially Unsigned `size_t` Underflow!)
// ----------------------------------------------------------------------------
// BUGGY REVERSE LOOP:
//   for (size_t i = v.size() - 1; i >= 0; --i) { ... } // INFINITE LOOP!
//   Why? `size_t` is UNSIGNED! When `i == 0` and `--i` executes, `i` wraps
//   around to `18446744073709551615` (`SIZE_MAX`), which is ALWAYS `>= 0`!
//
// SAFE REVERSE LOOP PATTERN (using `i > 0` and indexing `i - 1`):
//   for (size_t i = v.size(); i > 0; --i) {
//       use(v[i - 1]); // Visits N-1, N-2, ..., 0, then stops cleanly when i == 0!
//   }
// ----------------------------------------------------------------------------

std::vector<int> reverseCopySafeUnsigned(const std::vector<int>& v) {
    std::vector<int> out;
    out.reserve(v.size());
    for (size_t i = v.size(); i > 0; --i) {
        out.push_back(v[i - 1]);
    }
    return out;
}

// ============================================================================
// LEVEL 2 — LOOP INVARIANTS, MATRIX EXITS & CALL-STACK RECURSION
// ============================================================================

// ----------------------------------------------------------------------------
// PHASE 4: Loop Invariants & Clean Nested-Loop Exits
// ----------------------------------------------------------------------------
// A LOOP INVARIANT is a condition that holds:
//   1. Initialization : True BEFORE the first iteration.
//   2. Maintenance    : If true before iteration i, remains true after iteration i.
//   3. Termination    : When the loop ends, the invariant proves the final answer!
//
// Example (`maxInNonEmpty`):
//   Invariant before index `i`: `best` equals the maximum of `v[0 .. i-1]`.
// ----------------------------------------------------------------------------

int maxInNonEmpty(const std::vector<int>& v) {
    assert(!v.empty());
    int best = v[0]; // Initialization: max of v[0..0] is v[0]
    for (size_t i = 1; i < v.size(); ++i) {
        if (v[i] > best) best = v[i]; // Maintenance: best is max of v[0..i]
    }
    return best; // Termination (i == v.size()): best is max of v[0..N-1]!
}

bool findInMatrix(const std::vector<std::vector<int>>& mat, int target,
                  int& outRow, int& outCol) {
    for (int r = 0; r < static_cast<int>(mat.size()); ++r) {
        for (int c = 0; c < static_cast<int>(mat[r].size()); ++c) {
            if (mat[r][c] == target) {
                outRow = r;
                outCol = c;
                return true; // Exits BOTH loops immediately without flags or goto!
            }
        }
    }
    return false;
}

// ----------------------------------------------------------------------------
// PHASE 5: Call-Stack Mechanics — Recursion vs Iteration
// ----------------------------------------------------------------------------
// Every recursive call pushes a new STACK FRAME (return address + local vars)
// onto the call stack (typically 1–8 MB limit!).
//   - Deep recursion (e.g., N = 1,000,000) -> STACK OVERFLOW!
//   - Tail recursion (`return helper(n - 1, acc * n);`) has the recursive call
//     as the VERY LAST operation, so `-O2` can optimize it to an O(1)-space loop.
//   - Iterative loops ALWAYS use O(1) stack space.
// ----------------------------------------------------------------------------

long long factorialRecursive(int n) {
    if (n <= 1) return 1; // Base case: stops recursion!
    return static_cast<long long>(n) * factorialRecursive(n - 1);
}

long long factorialTail(int n, long long acc = 1) {
    if (n <= 1) return acc;
    return factorialTail(n - 1, acc * n);
}

long long factorialIterative(int n) {
    long long res = 1;
    for (int i = 2; i <= n; ++i) res *= i;
    return res;
}

int gcdIterative(int a, int b) {
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLES & SELF-TESTS
// ============================================================================
//
// TRACE 1 — Call-Stack Frames for `factorialRecursive(4)`:
//   Push frame: factorialRecursive(4) -> waits for 4 * factorialRecursive(3)
//     Push frame: factorialRecursive(3) -> waits for 3 * factorialRecursive(2)
//       Push frame: factorialRecursive(2) -> waits for 2 * factorialRecursive(1)
//         Push frame: factorialRecursive(1) -> BASE CASE! Returns 1.
//       Pop frame(2): computes 2 * 1 = 2, returns 2.
//     Pop frame(3): computes 3 * 2 = 6, returns 6.
//   Pop frame(4): computes 4 * 6 = 24, returns 24!
//
// TRACE 2 — `gcdIterative(48, 18)` Loop Invariant (`gcd(a, b)` stays constant):
//   - Start: a = 48, b = 18  [gcd(48, 18) = 6]
//   - Iter 1: r = 48 % 18 = 12 -> a = 18, b = 12  [gcd(18, 12) = 6]
//   - Iter 2: r = 18 % 12 = 6  -> a = 12, b = 6   [gcd(12, 6)  = 6]
//   - Iter 3: r = 12 % 6  = 0  -> a = 6,  b = 0   [gcd(6, 0)   = 6] -> returns 6!
// ============================================================================

int main() {
    std::cout << "=== 00_09: Deep Control Flow, Loops & Recursion (2 Levels) ===\n";

    // Level 1 checks
    assert(accessLevelForRole(3) == 7);
    assert(accessLevelForRole(2) == 3);
    assert(accessLevelForRole(1) == 1);

    std::unordered_map<int, std::string> roles = {{10, "Admin"}, {20, "User"}};
    assert(lookupWithIfInit(roles, 10) == "Admin");
    assert(lookupWithIfInit(roles, 99) == "MISSING");

    std::vector<int> nums = {1, 2, 3};
    scaleAllInPlace(nums, 10);
    assert((nums == std::vector<int>{10, 20, 30}));
    assert((reverseCopySafeUnsigned(nums) == std::vector<int>{30, 20, 10}));

    // Level 2 checks
    assert(maxInNonEmpty({14, 92, 37, 88}) == 92);
    int r = -1, c = -1;
    assert(findInMatrix({{1, 2}, {3, 4}}, 3, r, c) && r == 1 && c == 0);
    assert(factorialRecursive(5) == 120);
    assert(factorialTail(5) == 120);
    assert(factorialIterative(5) == 120);
    assert(gcdIterative(48, 18) == 6);

    std::cout << "All deep control-flow, invariant & recursion assertions passed!\n";
    return 0;
}
