// ============================================================================
// 00_06. Enums (enum class), Structs, Methods & Data Modeling in C++17
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Foundations of User-Defined Types
//     Phase 1: Unscoped `enum` Pitfalls vs Type-Safe `enum class`
//     Phase 2: Aggregate `struct`, Default Member Initializers & Methods (`const`)
//     Phase 3: Constructors, `explicit`, & Structured Bindings (`auto [a, b]`)
//
//   LEVEL 2 — Applied Data Modeling, Sorting & Aggregation Services
//     Phase 4: Custom Comparators & Multi-Key Sorting on Structs
//     Phase 5: Generic Task / Ticket Registry Service (Filter, Group, Summarize)
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Single struct method / classification : O(1) time, O(1) space
//   - Sorting N structs                    : O(N log N) time
//   - Grouping / aggregating N structs     : O(N log K) for K categories
// ============================================================================

#include <algorithm>   // std::sort, std::clamp
#include <cassert>     // assert()
#include <iostream>    // std::cout
#include <map>         // std::map
#include <string>      // std::string
#include <vector>      // std::vector

// ============================================================================
// LEVEL 1 — FOUNDATIONS OF USER-DEFINED TYPES
// ============================================================================

// ----------------------------------------------------------------------------
// PHASE 1: Unscoped `enum` Pitfalls vs Type-Safe `enum class`
// ----------------------------------------------------------------------------
// Old C-style `enum Color { Red, Green };` has TWO major problems:
//   1. Name pollution: `Red` leaks into the enclosing scope (collides easily).
//   2. Implicit int conversion: `if (Red == 0)` compiles silently, hiding bugs!
//
// Modern C++11+ `enum class`:
//   - Scoped: Must write `Priority::High` (no name collisions).
//   - Strongly typed: Does NOT implicitly convert to `int`!
//   - Underlying type can be specified: `enum class Priority : uint8_t { ... };`
// ----------------------------------------------------------------------------

enum class TaskCategory { Backend, Frontend, Testing, DevOps };

std::string categoryToString(TaskCategory cat) {
    switch (cat) {
        case TaskCategory::Backend:  return "Backend";
        case TaskCategory::Frontend: return "Frontend";
        case TaskCategory::Testing:  return "Testing";
        case TaskCategory::DevOps:   return "DevOps";
    }
    return "Unknown";
}

// ----------------------------------------------------------------------------
// PHASE 2 & 3: Structs, Default Member Initializers & `const` Methods
// ----------------------------------------------------------------------------
// In C++, `struct` and `class` are identical EXCEPT default access:
//   - `struct`: members & inheritance are `public` by default (great for data).
//   - `class` : members & inheritance are `private` by default (great for invariants).
//
// Always mark read-only methods as `const` (e.g., `bool isHighPriority() const`)
// so they can be called on `const TaskRecord&` references!
// ----------------------------------------------------------------------------

struct TaskRecord {
    int id = 0;
    std::string title = "Untitled";
    TaskCategory category = TaskCategory::Backend;
    int priority = 1;       // 1 (low) .. 5 (critical)
    int progressScore = 0;  // 0 .. 100

    // Read-only (`const`) methods: safe to call on const references
    bool isUrgent() const { return priority >= 4; }
    bool isCompleted() const { return progressScore >= 100; }

    // Mutating method: clamps progress safely into [0, 100]
    void addProgress(int delta) {
        progressScore = std::clamp(progressScore + delta, 0, 100);
    }

    void printSummary() const {
        std::cout << "ID " << id << " | " << title
                  << " | Cat: " << categoryToString(category)
                  << " | P" << priority
                  << " | Progress: " << progressScore << "%"
                  << (isUrgent() ? " [URGENT]" : "") << "\n";
    }
};

void demonstrateEnumAndStructBasics() {
    std::cout << "\n--- [Level 1 | Phase 1-3] enum class & struct Basics ---\n";
    TaskRecord t{101, "Build Auth API", TaskCategory::Backend, 5, 80};
    t.addProgress(15);
    t.printSummary();
}

// ============================================================================
// LEVEL 2 — APPLIED DATA MODELING, SORTING & AGGREGATION SERVICES
// ============================================================================

// ----------------------------------------------------------------------------
// PHASE 4: Multi-Key Sorting on Structs
// ----------------------------------------------------------------------------
// How to sort structs cleanly without duplicating logic:
//   1. Primary key: `priority` DESCENDING (higher priority first).
//   2. Tie-breaker 1: `progressScore` ASCENDING (least finished first).
//   3. Tie-breaker 2: `id` ASCENDING (deterministic total order).
// ----------------------------------------------------------------------------

void sortTasksByUrgency(std::vector<TaskRecord>& tasks) {
    std::sort(tasks.begin(), tasks.end(), [](const TaskRecord& a, const TaskRecord& b) {
        if (a.priority != b.priority) return a.priority > b.priority;
        if (a.progressScore != b.progressScore) return a.progressScore < b.progressScore;
        return a.id < b.id;
    });
}

// ----------------------------------------------------------------------------
// PHASE 5: Task Registry Service (Filter, Group & Summarize)
// ----------------------------------------------------------------------------

class TaskRegistryService {
private:
    std::vector<TaskRecord> records;

public:
    void add(TaskRecord rec) { records.push_back(std::move(rec)); }

    int countUrgent() const {
        int cnt = 0;
        for (const auto& r : records) {
            if (r.isUrgent()) ++cnt;
        }
        return cnt;
    }

    std::string recommendFocus(const TaskRecord& r) const {
        if (r.category == TaskCategory::Backend)  return "API & Database Optimization";
        if (r.category == TaskCategory::Frontend) return "UI Polish & Accessibility";
        if (r.category == TaskCategory::Testing)  return "Unit & Integration Coverage";
        return "CI/CD & Monitoring";
    }

    std::map<std::string, double> averageProgressByCategory() const {
        std::map<std::string, std::pair<long long, int>> acc;
        for (const auto& r : records) {
            std::string key = categoryToString(r.category);
            acc[key].first += r.progressScore;
            acc[key].second += 1;
        }
        std::map<std::string, double> out;
        for (const auto& [cat, pair] : acc) {
            out[cat] = static_cast<double>(pair.first) / pair.second;
        }
        return out;
    }

    std::vector<TaskRecord> sortedUrgentQueue() const {
        auto copy = records;
        sortTasksByUrgency(copy);
        return copy;
    }
};

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Let's trace `sortTasksByUrgency` on 3 tasks:
//   A = {id: 1, priority: 3, progress: 80}
//   B = {id: 2, priority: 5, progress: 90}
//   C = {id: 3, priority: 5, progress: 40}
//
// Comparison 1 (B vs C):
//   - B.priority (5) == C.priority (5) -> tie!
//   - Compare progressScore ascending: C.progress (40) < B.progress (90) -> C comes BEFORE B!
//
// Comparison 2 (C vs A, B vs A):
//   - Priority 5 > Priority 3 -> both C and B come BEFORE A!
//
// Final sorted order: [C (P5, 40%), B (P5, 90%), A (P3, 80%)].
//
// Now trace `averageProgressByCategory`:
//   - Backend tasks: {progress 80, progress 60} -> sum=140, count=2 -> avg = 70.0%.
//   - Testing tasks: {progress 90}              -> sum=90,  count=1 -> avg = 90.0%.
// ============================================================================

void runTracedTests() {
    std::cout << "\n--- [Level 2 | Phase 6] Traced Struct & Service Tests ---\n";

    // 1. Progress clamping & const method checks
    TaskRecord sample{10, "Cache Layer", TaskCategory::Backend, 4, 95};
    sample.addProgress(20);
    assert(sample.progressScore == 100);
    assert(sample.isCompleted() == true);
    assert(sample.isUrgent() == true);

    // 2. Multi-key sort trace verification
    std::vector<TaskRecord> q = {
        {1, "Task A", TaskCategory::Backend, 3, 80},
        {2, "Task B", TaskCategory::Testing, 5, 90},
        {3, "Task C", TaskCategory::Backend, 5, 40}
    };
    sortTasksByUrgency(q);
    assert(q[0].id == 3 && q[1].id == 2 && q[2].id == 1);

    // 3. TaskRegistryService aggregation checks
    TaskRegistryService svc;
    svc.add({1, "API",    TaskCategory::Backend, 4, 80});
    svc.add({2, "Schema", TaskCategory::Backend, 2, 60});
    svc.add({3, "Tests",  TaskCategory::Testing, 5, 90});

    assert(svc.countUrgent() == 2);
    auto avgs = svc.averageProgressByCategory();
    assert(avgs["Backend"] == 70.0);
    assert(avgs["Testing"] == 90.0);

    std::cout << "Category averages:\n";
    for (const auto& [cat, avg] : avgs) {
        std::cout << "  " << cat << ": " << avg << "%\n";
    }
    std::cout << "All enum & struct assertions passed!\n";
}

int main() {
    std::cout << "====================================================\n";
    std::cout << " 00_06: Enums, Structs & Data Modeling (2 Levels)\n";
    std::cout << "====================================================\n";

    demonstrateEnumAndStructBasics();
    runTracedTests();
    return 0;
}
