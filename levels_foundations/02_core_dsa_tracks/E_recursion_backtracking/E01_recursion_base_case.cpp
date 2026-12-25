// ============================================================================
// E01. Recursion — Base Cases, Call Stack, Tail Recursion & Divide-and-Conquer
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> E Recursion & Backtracking
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <string>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Base Case, Stack Unwinding & Tail-Recursive Accumulators
//     Phase 1: Pre-Recursion vs Post-Recursion Work (Countdown vs Countup)
//     Phase 2: Linear Array Recursion & Tail-Recursive Accumulator Passing
//
//   LEVEL 2 — Logarithmic Recursion, Divide-and-Conquer & Memoization Bridge
//     Phase 3: Logarithmic Halving (`stepsToThreshold`) & Binary Exponentiation
//     Phase 4: Divide-and-Conquer Sum (O(log N) Stack Depth) & Binary Search
//     Phase 5: Exponential Blowup vs Memoization + Tower of Hanoi
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Linear recursion / Tail recursion : O(N) time, O(N) stack (O(1) with TCO)
//   - Halving / Binary Exponentiation     : O(log N) time & stack
//   - Divide-and-Conquer Sum            : O(N) time, O(log N) stack depth!
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: PRE-RECURSION VS POST-RECURSION WORK
// ============================================================================
// Every valid recursive function has TWO essential parts:
//   1. BASE CASE: stops the recursion (forgetting it causes Stack Overflow!).
//   2. RECURSIVE STEP: reduces the problem strictly closer to the base case.
//
// Notice how placement of work relative to the recursive call flips order:
//   - Work BEFORE call -> executes while PUSHING frames (top-down: N..1)
//   - Work AFTER call  -> executes while UNWINDING frames (bottom-up: 1..N)

// [SIMPLE-1] Collect countdown `n, n-1, ..., 1` (pre-recursion).
void collectCountdown(int n, std::vector<int>& out) {
    if (n <= 0) return;          // Base case
    out.push_back(n);            // Work BEFORE recursive call
    collectCountdown(n - 1, out);
}

// [SIMPLE-2] Collect countup `1, 2, ..., n` (post-recursion / unwinding).
void collectCountup(int n, std::vector<int>& out) {
    if (n <= 0) return;          // Base case
    collectCountup(n - 1, out);
    out.push_back(n);            // Work AFTER recursive call (on unwind!)
}

// ============================================================================
// LEVEL 1 — PHASE 2: LINEAR ARRAY RECURSION & TAIL-CALL ACCUMULATORS
// ============================================================================

// [SIMPLE-3] Non-tail recursive sum (`a[idx] + sum(idx + 1)` must wait for child).
long long sumArrayRec(const std::vector<int>& a, size_t idx = 0) {
    if (idx >= a.size()) return 0;
    return a[idx] + sumArrayRec(a, idx + 1);
}

// [MEDIUM-1] Tail-Recursive Sum with Accumulator:
// The recursive call is the VERY LAST operation (`return sumArrayTail(...)`).
// With `-O2`, modern compilers reuse the current stack frame (Tail-Call
// Optimization -> O(1) stack space!).
long long sumArrayTail(const std::vector<int>& a, size_t idx = 0,
                       long long acc = 0) {
    if (idx >= a.size()) return acc;
    return sumArrayTail(a, idx + 1, acc + a[idx]);
}

// [MEDIUM-2] Recursive array predicates: `isSorted` and `isPalindrome`.
bool isSortedRec(const std::vector<int>& a, size_t idx = 0) {
    if (idx + 1 >= a.size()) return true;
    if (a[idx] > a[idx + 1]) return false;
    return isSortedRec(a, idx + 1);
}

bool isPalindromeRec(const std::string& s, size_t lo, size_t hi) {
    if (lo >= hi) return true;
    if (s[lo] != s[hi]) return false;
    return isPalindromeRec(s, lo + 1, hi - 1);
}

// ============================================================================
// LEVEL 2 — PHASE 3: LOGARITHMIC HALVING & BINARY EXPONENTIATION
// ============================================================================

// [MEDIUM-3] Count halving steps until `value <= threshold` (O(log V) time).
int stepsToThreshold(int value, int threshold) {
    if (value <= threshold) return 0;
    return 1 + stepsToThreshold(value / 2, threshold);
}

// [HARD-1] Recursive Binary Exponentiation (`base^exp` in O(log exp) time):
//   - If `exp == 0`: return 1.
//   - Compute `half = fastPow(base, exp / 2)` ONCE (never call twice, or it
//     degrades to O(exp)!).
//   - Return `half * half` if even, or `half * half * base` if odd.
long long fastPow(long long base, long long exp) {
    if (exp == 0) return 1;
    long long half = fastPow(base, exp / 2);
    long long sq = half * half;
    return (exp % 2 == 0) ? sq : (sq * base);
}

// ============================================================================
// LEVEL 2 — PHASE 4: DIVIDE-AND-CONQUER (O(LOG N) STACK DEPTH!)
// ============================================================================
// Why prefer Divide-and-Conquer over linear `idx + 1` for large N = 10^6?
//   Linear recursion uses `N = 10^6` stack frames -> CRASHES (Stack Overflow)!
//   Splitting `[lo .. hi]` in half uses at most `log2(N) ~ 20` stack frames!

long long sumDivideAndConquer(const std::vector<int>& a, size_t lo, size_t hi) {
    if (lo > hi) return 0;
    if (lo == hi) return a[lo];
    size_t mid = lo + (hi - lo) / 2;
    return sumDivideAndConquer(a, lo, mid) +
           sumDivideAndConquer(a, mid + 1, hi);
}

int binarySearchRec(const std::vector<int>& sorted, int target, int lo, int hi) {
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    int val = sorted[static_cast<size_t>(mid)];
    if (val == target) return mid;
    if (val < target) return binarySearchRec(sorted, target, mid + 1, hi);
    return binarySearchRec(sorted, target, lo, mid - 1);
}

// ============================================================================
// LEVEL 2 — PHASE 5: MEMOIZATION BRIDGE & TOWER OF HANOI
// ============================================================================

// [HARD-2] Naive O(2^N) vs Memoized O(N) Fibonacci (with call-counter proof):
long long fibNaiveWithCount(int n, long long& callCount) {
    ++callCount;
    if (n <= 1) return n;
    return fibNaiveWithCount(n - 1, callCount) +
           fibNaiveWithCount(n - 2, callCount);
}

long long fibMemoHelper(int n, std::vector<long long>& memo,
                        long long& callCount) {
    ++callCount;
    if (n <= 1) return n;
    if (memo[static_cast<size_t>(n)] != -1) {
        return memo[static_cast<size_t>(n)];
    }
    memo[static_cast<size_t>(n)] =
        fibMemoHelper(n - 1, memo, callCount) +
        fibMemoHelper(n - 2, memo, callCount);
    return memo[static_cast<size_t>(n)];
}

long long fibMemoized(int n, long long& callCount) {
    std::vector<long long> memo(static_cast<size_t>(n) + 1, -1);
    return fibMemoHelper(n, memo, callCount);
}

// [HARD-3] Tower of Hanoi: move `n` disks from `from` to `to` via `aux`
// in `2^n - 1` moves.
void towerOfHanoi(int n, char from, char to, char aux,
                  std::vector<std::string>& moves) {
    if (n <= 0) return;
    towerOfHanoi(n - 1, from, aux, to, moves);
    moves.push_back(std::string(1, from) + "->" + std::string(1, to));
    towerOfHanoi(n - 1, aux, to, from, moves);
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `fastPow(2, 10)` ===\n";
    //   fastPow(2, 10) -> half=fastPow(2, 5)=32 -> 32*32 = 1024
    //   fastPow(2, 5)  -> half=fastPow(2, 2)=4  -> 4*4*2 = 32
    //   fastPow(2, 2)  -> half=fastPow(2, 1)=2  -> 2*2 = 4
    //   fastPow(2, 1)  -> half=fastPow(2, 0)=1  -> 1*1*2 = 2
    std::cout << "  fastPow(2, 10) = " << fastPow(2, 10) << "\n";

    std::cout << "\n=== Phase 6B: Naive vs Memoized Call Count (n=20) ===\n";
    long long naiveCalls = 0;
    long long memoCalls = 0;
    long long f1 = fibNaiveWithCount(20, naiveCalls);
    long long f2 = fibMemoized(20, memoCalls);
    std::cout << "  fib(20)=" << f1 << " | naive calls=" << naiveCalls
              << " vs memo calls=" << memoCalls << "\n";
    assert(f1 == f2 && memoCalls < 50 && naiveCalls > 20000);
}

void runSelfTests() {
    // Phase 1 tests
    std::vector<int> down, up;
    collectCountdown(4, down);
    collectCountup(4, up);
    assert((down == std::vector<int>{4, 3, 2, 1}));
    assert((up == std::vector<int>{1, 2, 3, 4}));

    // Phase 2 tests
    std::vector<int> reps = {10, 12, 12, 8};
    assert(sumArrayRec(reps) == 42 && sumArrayTail(reps) == 42);
    assert(isSortedRec({1, 2, 2, 5}));
    assert(!isSortedRec({1, 3, 2}));
    assert(isPalindromeRec("radar", 0, 4));
    assert(!isPalindromeRec("robot", 0, 4));

    // Phase 3 tests
    assert(stepsToThreshold(80, 10) == 3); // 80 -> 40 -> 20 -> 10
    assert(fastPow(2, 10) == 1024 && fastPow(3, 5) == 243 && fastPow(7, 0) == 1);

    // Phase 4 tests
    assert(sumDivideAndConquer(reps, 0, reps.size() - 1) == 42);
    std::vector<int> sorted = {2, 5, 8, 12, 16, 23};
    assert(binarySearchRec(sorted, 12, 0, 5) == 3);
    assert(binarySearchRec(sorted, 99, 0, 5) == -1);

    // Phase 5 tests: Tower of Hanoi (3 disks = 7 moves)
    std::vector<std::string> hanoiMoves;
    towerOfHanoi(3, 'A', 'C', 'B', hanoiMoves);
    assert(hanoiMoves.size() == 7);
    assert(hanoiMoves.front() == "A->C" && hanoiMoves.back() == "A->C");

    std::cout << "\n[PASS] All E01 recursion assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
