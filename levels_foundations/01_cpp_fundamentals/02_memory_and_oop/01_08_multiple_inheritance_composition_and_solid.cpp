// ============================================================================
// 01_08. Composition vs Inheritance, Virtual Base & SOLID Principles
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | DEEP C++17 KNOWLEDGE GUIDE
//
//   LEVEL 1 — Composition, Interfaces & Diamond Problem
//     Phase 1: Composition ("Has-A") vs Inheritance ("Is-A")
//     Phase 2: Interface Segregation (`ISerializable`, `ILoggable`) & `final`
//     Phase 3: The Diamond Inheritance Problem & `virtual` Base Classes
//
//   LEVEL 2 — SOLID Architecture in Practice
//     Phase 4: Dependency Inversion (Depend on Abstractions, Not Concretes)
//     Phase 5: Open/Closed Notification Pipeline (`INotifier` + `AlertService`)
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Virtual base dispatch / DIP service : O(1) per call
// ============================================================================

#include <cassert>     // assert()
#include <iostream>    // std::cout
#include <memory>      // std::unique_ptr, std::make_unique
#include <string>      // std::string
#include <vector>      // std::vector

// ============================================================================
// LEVEL 1 — DIAMOND INHERITANCE & VIRTUAL BASE CLASSES
// ============================================================================
//
// Without `virtual` inheritance:
//   class A { int id; };
//   class B : public A {};
//   class C : public A {};
//   class D : public B, public C {}; // D has TWO copies of `A::id` -> AMBIGUOUS!
//
// With `virtual public A`:
//   B and C SHARE a single `A` subobject inside `D`!
// ============================================================================

struct BaseEntity {
    int id = 0;
    explicit BaseEntity(int i = 0) : id(i) {}
    virtual ~BaseEntity() = default;
};

struct ReaderMixin : virtual public BaseEntity {
    bool canRead() const { return true; }
};

struct WriterMixin : virtual public BaseEntity {
    bool canWrite() const { return true; }
};

struct ReadWriteHandle final : public ReaderMixin, public WriterMixin {
    explicit ReadWriteHandle(int entityId) : BaseEntity(entityId) {}
};

// ============================================================================
// LEVEL 2 — DEPENDENCY INVERSION & OPEN/CLOSED PRINCIPLE (SOLID)
// ============================================================================

class INotifier {
public:
    virtual ~INotifier() = default;
    virtual void send(const std::string& msg) = 0;
};

class MemoryNotifier : public INotifier {
public:
    std::vector<std::string> sent;
    void send(const std::string& msg) override { sent.push_back(msg); }
};

// High-level AlertService depends ONLY on the `INotifier` abstraction!
class AlertService {
private:
    INotifier& notifier;
public:
    explicit AlertService(INotifier& n) : notifier(n) {}
    void notifyOnThreshold(int value, int limit) {
        if (value > limit) {
            notifier.send("Threshold exceeded: " + std::to_string(value));
        }
    }
};

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of `ReadWriteHandle(42)`:
//   1. `ReadWriteHandle` inherits `ReaderMixin` and `WriterMixin`, both using
//      `virtual public BaseEntity`.
//   2. The most-derived class (`ReadWriteHandle`) initializes `BaseEntity(42)` ONCE.
//   3. `h.id` is unambiguous and equals `42`, while `sizeof(h)` contains only
//      ONE `BaseEntity::id`!
// ============================================================================

int main() {
    std::cout << "=== 01_08: Diamond Virtual Base & SOLID (2 Levels) ===\n";

    ReadWriteHandle handle(42);
    assert(handle.id == 42 && handle.canRead() && handle.canWrite());

    MemoryNotifier mockNotifier;
    AlertService service(mockNotifier);
    service.notifyOnThreshold(50, 80);  // Below limit -> no alert
    service.notifyOnThreshold(95, 80);  // Above limit -> 1 alert
    assert(mockNotifier.sent.size() == 1);
    assert(mockNotifier.sent[0] == "Threshold exceeded: 95");

    std::cout << "All diamond inheritance & SOLID assertions passed!\n";
    return 0;
}
