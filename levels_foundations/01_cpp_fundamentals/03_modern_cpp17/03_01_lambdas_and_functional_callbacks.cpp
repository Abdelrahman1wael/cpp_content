// ============================================================================
// 03_01. Modern C++17: Lambdas, Captures & std::function Callbacks
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Foundations of Lambda Expressions
//     Phase 1: Lambda Anatomy `[captures](params) -> ret { body }`
//     Phase 2: Value Capture `[=]` vs Reference Capture `[&]` vs `mutable`
//     Phase 3: Generic Lambdas (`auto` params) & Stateless Function Pointers
//
//   LEVEL 2 — std::function, Event Pipelines & Rule Engines
//     Phase 4: Type Erasure with `std::function<R(Args...)>`
//     Phase 5: Multi-Rule Stream Alert Engine (Register & Evaluate Rules)
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Direct lambda call   : O(1) (zero overhead, fully inlineable)
//   - RuleEngine::evaluate : O(N * R) for N samples and R registered rules
// ============================================================================

#include <cassert>     // assert()
#include <functional>  // std::function
#include <iostream>    // std::cout
#include <string>      // std::string
#include <vector>      // std::vector

// ============================================================================
// LEVEL 1 — FOUNDATIONS OF LAMBDA EXPRESSIONS
// ============================================================================
//
// Under the hood, a lambda is just a compiler-generated anonymous `struct`
// (a functor) with `operator()`!
//   - `[x](int a) { return a + x; }` generates a struct holding `int x;`
//   - `[&x](int a) { x += a; }`      generates a struct holding `int& x;`
//
// PITFALL:
//   NEVER return a lambda that captures a local variable by reference (`[&]`)
//   after that local variable goes out of scope (dangling reference!).
// ============================================================================

void demonstrateLambdaCaptures() {
    std::cout << "\n--- [Level 1 | Phase 1-3] Lambda Captures ---\n";
    int offset = 10;
    int callCount = 0;

    // Captures `offset` by value (snapshot = 10), `callCount` by reference
    auto addOffset = [offset, &callCount](int x) {
        ++callCount;
        return x + offset;
    };

    offset = 999; // Does NOT change `addOffset`'s captured copy (still 10)!
    std::cout << "addOffset(5) = " << addOffset(5) << " (calls=" << callCount << ")\n";
}

// ============================================================================
// LEVEL 2 — std::function & MULTI-RULE ALERT ENGINE
// ============================================================================

class StreamRuleEngine {
private:
    struct Rule {
        std::string name;
        std::function<bool(int)> predicate;
    };
    std::vector<Rule> rules;

public:
    void registerRule(std::string name, std::function<bool(int)> pred) {
        rules.push_back({std::move(name), std::move(pred)});
    }

    int evaluateStream(const std::vector<int>& samples,
                       const std::function<void(const std::string&, int)>& onMatch) const {
        int matches = 0;
        for (int val : samples) {
            for (const auto& r : rules) {
                if (r.predicate(val)) {
                    ++matches;
                    if (onMatch) onMatch(r.name, val);
                }
            }
        }
        return matches;
    }
};

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of `StreamRuleEngine::evaluateStream({95, 30, 185, 210})`:
//   Registered rules:
//     - Rule 0: "HighSpike" (v >= 175)
//     - Rule 1: "LowDrop"   (v <= 40)
//
//   Sample 95  -> HighSpike(false), LowDrop(false) -> matches = 0
//   Sample 30  -> HighSpike(false), LowDrop(true)  -> matches = 1 ("LowDrop", 30)
//   Sample 185 -> HighSpike(true),  LowDrop(false) -> matches = 2 ("HighSpike", 185)
//   Sample 210 -> HighSpike(true),  LowDrop(false) -> matches = 3 ("HighSpike", 210)
//   Total matches returned: 3!
// ============================================================================

void runTracedLambdaTests() {
    std::cout << "\n--- [Level 2 | Phase 6] Traced Lambda & RuleEngine Tests ---\n";

    // Generic lambda (`auto`) works for any type supporting `+`
    auto addAny = [](auto a, auto b) { return a + b; };
    assert(addAny(3, 4) == 7);
    assert(addAny(std::string("Hi "), std::string("C++")) == "Hi C++");

    StreamRuleEngine engine;
    int highLimit = 175;
    int lowLimit = 40;
    engine.registerRule("HighSpike", [highLimit](int v) { return v >= highLimit; });
    engine.registerRule("LowDrop",   [lowLimit](int v)  { return v <= lowLimit; });

    std::vector<std::pair<std::string, int>> triggered;
    int total = engine.evaluateStream({95, 30, 185, 210},
        [&triggered](const std::string& rule, int val) {
            triggered.emplace_back(rule, val);
        });

    assert(total == 3);
    assert(triggered[0].first == "LowDrop" && triggered[0].second == 30);
    assert(triggered[1].first == "HighSpike" && triggered[1].second == 185);
    assert(triggered[2].first == "HighSpike" && triggered[2].second == 210);

    std::cout << "Triggered " << total << " rule matches.\n";
    std::cout << "All lambda & std::function assertions passed!\n";
}

int main() {
    std::cout << "====================================================\n";
    std::cout << " 03_01: Lambdas & std::function Callbacks (2 Levels)\n";
    std::cout << "====================================================\n";

    demonstrateLambdaCaptures();
    runTracedLambdaTests();
    return 0;
}
