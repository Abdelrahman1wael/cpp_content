// ============================================================================
// C03. std::stack — Route Navigation, Call-Stack Simulation & Log Profiling
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> C Adaptors
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <sstream>, <stack>, <string>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Route Navigation Stack, Root Guards & Breadcrumbs
//     Phase 1: NavigationStack (push, replaceTop, goBack, popToRoot, popUntil)
//     Phase 2: Non-Destructive Breadcrumb Rendering & Duplicate Guard
//
//   LEVEL 2 — Explicit Call-Stack Simulation, Profiling & Stack Reductions
//     Phase 3: Simulating Recursion Explicitly (`CallFrame` Stack)
//     Phase 4: Exclusive CPU Time Profiler from Start/End Call Logs (O(N))
//     Phase 5: Adjacent Duplicate Removal & Asteroid Collision Reduction
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - push / replace / goBack     : O(1)
//   - Exclusive Time / Collisions : O(N) time, O(N) space
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <stack>
#include <string>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: NAVIGATION STACK, ROOT GUARD & BREADCRUMBS
// ============================================================================
// A UI/Router navigation stack always keeps at least 1 root route (e.g. "Home")
// so `goBack()` never leaves the user on an empty screen (`size() > 1` guard).

class NavigationStack {
public:
    explicit NavigationStack(std::string rootRoute = "Home") {
        stack_.push(std::move(rootRoute));
    }

    // [SIMPLE-1] Push a new route; optionally suppress immediate self-repush.
    bool visit(const std::string& route, bool ignoreIfSameAsTop = true) {
        if (ignoreIfSameAsTop && stack_.top() == route) {
            return false;
        }
        stack_.push(route);
        return true;
    }

    // [SIMPLE-2] Replace current route in-place (e.g., login redirect).
    void replaceTop(std::string route) {
        assert(!stack_.empty());
        stack_.top() = std::move(route);
    }

    // [SIMPLE-3] Pop back one screen if not at root.
    bool goBack() {
        if (stack_.size() <= 1) return false;
        stack_.pop();
        return true;
    }

    // [MEDIUM-1] Pop all screens back to root; returns count popped.
    size_t popToRoot() {
        size_t popped = 0;
        while (stack_.size() > 1) {
            stack_.pop();
            ++popped;
        }
        return popped;
    }

    // [MEDIUM-2] Pop until `targetRoute` is on top (atomic: if `targetRoute`
    // is not in the stack, leaves stack unchanged and returns false!).
    bool popUntil(const std::string& targetRoute) {
        std::stack<std::string> copy = stack_;
        while (copy.size() > 1 && copy.top() != targetRoute) {
            copy.pop();
        }
        if (copy.top() != targetRoute) return false;
        stack_ = std::move(copy);
        return true;
    }

    // [MEDIUM-3] Render breadcrumb `"Home > Catalog > Item"` without mutating.
    std::string breadcrumb() const {
        std::stack<std::string> copy = stack_;
        std::vector<std::string> rev;
        rev.reserve(copy.size());
        while (!copy.empty()) {
            rev.push_back(copy.top());
            copy.pop();
        }
        std::string trail;
        for (auto it = rev.rbegin(); it != rev.rend(); ++it) {
            if (!trail.empty()) trail += " > ";
            trail += *it;
        }
        return trail;
    }

    const std::string& current() const { return stack_.top(); }
    size_t depth() const { return stack_.size(); }

private:
    std::stack<std::string> stack_;
};

// ============================================================================
// LEVEL 2 — PHASE 3: EXPLICIT CALL-STACK SIMULATION (CALLFRAME)
// ============================================================================
// Every recursive function uses the OS call stack implicitly. When recursion
// depth might exceed stack limits (~10^5 frames), you can translate ANY
// recursion into a heap-backed `std::stack<Frame>`!
//
// Example: Post-order / bottom-up Fibonacci or Factorial using explicit frames:
//   - Stage 0: First entry -> push child frame(s) if not base case, set stage=1.
//   - Stage 1: Resumed after child returned -> combine `retVal` and pop!

long long factorialViaExplicitStack(int n) {
    assert(n >= 0);
    struct Frame {
        int n;
        int stage;
    };
    std::stack<Frame> callStack;
    callStack.push({n, 0});
    long long retVal = 1;

    while (!callStack.empty()) {
        Frame& top = callStack.top();
        if (top.n <= 1) {
            retVal = 1;
            callStack.pop();
        } else if (top.stage == 0) {
            top.stage = 1;
            callStack.push({top.n - 1, 0}); // "Recurse"
        } else {
            retVal *= top.n;               // "Post-recursion combine"
            callStack.pop();
        }
    }
    return retVal;
}

// ============================================================================
// LEVEL 2 — PHASE 4: EXCLUSIVE CPU TIME PROFILER (CALL-STACK LOGS, HARD)
// ============================================================================
// Classic Profiler Problem (LeetCode 636):
//   Given `n` functions (IDs `0..n-1`) running on a single-threaded CPU and
//   sorted logs `"id:start:timestamp"` / `"id:end:timestamp"`:
//     - A `start` at `t` begins at the start of tick `t`.
//     - An `end` at `t` finishes at the END of tick `t` (so `[t, t]` = 1 unit!).
//   Compute each function's EXCLUSIVE time (excluding time spent in callees).
//
// Stack Invariant:
//   - Maintain `std::stack<int> active` of currently executing function IDs and
//     `prevTime` marking the start of the current unbilled slice.
//   - On `"start"` at `t`: if `!active.empty()`, credit `t - prevTime` to
//     `active.top()`; push new `id`; set `prevTime = t`.
//   - On `"end"` at `t`: credit `t - prevTime + 1` to `active.top()`; pop;
//     set `prevTime = t + 1`!
// Complexity: O(L) time, O(N) stack space.

std::vector<int> exclusiveFunctionTimes(int n, const std::vector<std::string>& logs) {
    std::vector<int> exclusive(static_cast<size_t>(n), 0);
    std::stack<int> active;
    int prevTime = 0;

    for (const std::string& entry : logs) {
        size_t c1 = entry.find(':');
        size_t c2 = entry.find(':', c1 + 1);
        int id = std::stoi(entry.substr(0, c1));
        std::string kind = entry.substr(c1 + 1, c2 - c1 - 1);
        int ts = std::stoi(entry.substr(c2 + 1));

        if (kind == "start") {
            if (!active.empty()) {
                exclusive[static_cast<size_t>(active.top())] += (ts - prevTime);
            }
            active.push(id);
            prevTime = ts;
        } else {
            assert(!active.empty() && active.top() == id);
            exclusive[static_cast<size_t>(id)] += (ts - prevTime + 1);
            active.pop();
            prevTime = ts + 1;
        }
    }
    return exclusive;
}

// ============================================================================
// LEVEL 2 — PHASE 5: STACK-BASED REDUCTIONS (ADJACENT & COLLISIONS)
// ============================================================================

// [MEDIUM-4] Repeatedly remove all adjacent equal characters (e.g. `"abbaca"` -> `"ca"`).
std::string removeAdjacentDuplicates(const std::string& s) {
    std::string st; // std::string itself works as a char stack!
    for (char ch : s) {
        if (!st.empty() && st.back() == ch) {
            st.pop_back();
        } else {
            st.push_back(ch);
        }
    }
    return st;
}

// [HARD-1] Asteroid Collision Simulation (LeetCode 735) in O(N) time:
//   - Positive `x > 0` moves RIGHT; negative `x < 0` moves LEFT.
//   - A collision ONLY happens when `st.back() > 0` (moving right) and
//     `cur < 0` (moving left)!
//   - While colliding:
//       * If `st.back() < -cur`: top explodes (`pop`), keep checking `cur`.
//       * If `st.back() == -cur`: BOTH explode (`pop`), `cur` destroyed.
//       * If `st.back() > -cur`: `cur` explodes.
std::vector<int> resolveCollisions(const std::vector<int>& asteroids) {
    std::vector<int> st;
    for (int a : asteroids) {
        bool alive = true;
        while (alive && a < 0 && !st.empty() && st.back() > 0) {
            if (st.back() < -a) {
                st.pop_back();
            } else if (st.back() == -a) {
                st.pop_back();
                alive = false;
            } else {
                alive = false;
            }
        }
        if (alive) st.push_back(a);
    }
    return st;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced NavigationStack ===\n";
    NavigationStack nav("Home");
    nav.visit("Catalog");
    nav.visit("Details");
    nav.visit("Reviews");
    std::cout << "  Trail: " << nav.breadcrumb() << "\n";
    nav.popUntil("Catalog");
    std::cout << "  After popUntil(\"Catalog\"): " << nav.breadcrumb() << "\n";

    std::cout << "\n=== Phase 6B: Traced Exclusive CPU Time ===\n";
    // Logs: "0:start:0", "1:start:2", "1:end:5", "0:end:6"
    //   0:start:0 -> active=[0], prev=0
    //   1:start:2 -> exc[0] += 2-0 = 2; active=[0,1], prev=2
    //   1:end:5   -> exc[1] += 5-2+1 = 4; active=[0], prev=6
    //   0:end:6   -> exc[0] += 6-6+1 = 1 (total 3); active=[], prev=7
    // Result: [3, 4]
    auto times = exclusiveFunctionTimes(
        2, {"0:start:0", "1:start:2", "1:end:5", "0:end:6"});
    std::cout << "  Exclusive times: fn0=" << times[0]
              << ", fn1=" << times[1] << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests: NavigationStack
    NavigationStack nav("Home");
    assert(!nav.goBack()); // Root guard
    assert(nav.visit("Profile"));
    assert(!nav.visit("Profile")); // Ignored duplicate top
    assert(nav.visit("Settings"));
    assert(nav.breadcrumb() == "Home > Profile > Settings");
    assert(!nav.popUntil("NonExistent")); // Atomic: unchanged!
    assert(nav.depth() == 3);
    assert(nav.popUntil("Profile") && nav.current() == "Profile");
    nav.replaceTop("Dashboard");
    assert(nav.current() == "Dashboard");
    assert(nav.popToRoot() == 1 && nav.current() == "Home");

    // Phase 3 tests: Explicit call-stack simulation
    assert(factorialViaExplicitStack(0) == 1);
    assert(factorialViaExplicitStack(5) == 120);
    assert(factorialViaExplicitStack(10) == 3628800);

    // Phase 4 tests: Exclusive CPU time
    assert((exclusiveFunctionTimes(
                2, {"0:start:0", "1:start:2", "1:end:5", "0:end:6"}) ==
            std::vector<int>{3, 4}));
    assert((exclusiveFunctionTimes(
                1, {"0:start:0", "0:start:2", "0:end:5", "0:start:6",
                    "0:end:6", "0:end:7"}) == std::vector<int>{8}));

    // Phase 5 tests: Adjacent duplicates & asteroid collisions
    assert(removeAdjacentDuplicates("abbaca") == "ca");
    assert((resolveCollisions({5, 10, -5}) == std::vector<int>{5, 10}));
    assert((resolveCollisions({8, -8}) == std::vector<int>{}));
    assert((resolveCollisions({10, 2, -5}) == std::vector<int>{10}));
    assert((resolveCollisions({-2, -1, 1, 2}) == std::vector<int>{-2, -1, 1, 2}));

    std::cout << "\n[PASS] All C03 navigation & call-stack assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
