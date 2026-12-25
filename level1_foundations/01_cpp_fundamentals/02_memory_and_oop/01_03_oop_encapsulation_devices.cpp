// ============================================================================
// 01_03. Object-Oriented Programming: Encapsulation, Inheritance & Polymorphism
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Foundations of OOP in C++
//     Phase 1: Abstract Base Classes & Pure Virtual Functions (`= 0`)
//     Phase 2: Virtual Destructors (Preventing Derived-Class Memory Leaks)
//     Phase 3: `override` Keyword & Runtime Dynamic Dispatch (vtable)
//
//   LEVEL 2 — Polymorphic Fleet Manager & Service Operations
//     Phase 4: Storing Heterogeneous Derived Objects via `unique_ptr<Base>`
//     Phase 5: Filtering, Searching & Summarizing a Polymorphic Collection
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Virtual method call : O(1) (single vtable indirection)
//   - Fleet queries       : O(N) over N stored objects
// ============================================================================

#include <cassert>     // assert()
#include <iostream>    // std::cout
#include <memory>      // std::unique_ptr, std::make_unique
#include <string>      // std::string
#include <vector>      // std::vector

// ============================================================================
// LEVEL 1 — FOUNDATIONS OF OOP & POLYMORPHISM
// ============================================================================
//
// GOLDEN RULE OF INHERITANCE:
//   If a class has ANY `virtual` function, ALWAYS give it a `virtual`
//   destructor (`virtual ~Device() = default;`). Otherwise, deleting a derived
//   object through a `Base*` pointer causes undefined behavior / partial cleanup!
// ============================================================================

class HardwareDevice {
protected:
    std::string serialId;

public:
    explicit HardwareDevice(std::string id) : serialId(std::move(id)) {}
    virtual ~HardwareDevice() = default;

    const std::string& id() const { return serialId; }
    virtual std::string category() const = 0; // Pure virtual -> abstract class
    virtual int powerTier() const = 0;        // 1 (low) .. 5 (high)

    void printSpec() const {
        std::cout << "[" << serialId << "] " << category()
                  << " | Tier: " << powerTier() << "/5\n";
    }
};

class EdgeSensor : public HardwareDevice {
public:
    explicit EdgeSensor(std::string id) : HardwareDevice(std::move(id)) {}
    std::string category() const override { return "Edge IoT Sensor"; }
    int powerTier() const override { return 1; }
};

class ComputeGateway : public HardwareDevice {
public:
    explicit ComputeGateway(std::string id) : HardwareDevice(std::move(id)) {}
    std::string category() const override { return "Compute Gateway"; }
    int powerTier() const override { return 3; }
};

class ServerRack : public HardwareDevice {
public:
    explicit ServerRack(std::string id) : HardwareDevice(std::move(id)) {}
    std::string category() const override { return "GPU Server Rack"; }
    int powerTier() const override { return 5; }
};

// ============================================================================
// LEVEL 2 — POLYMORPHIC FLEET MANAGER SERVICE
// ============================================================================

class DeviceFleetManager {
private:
    std::vector<std::unique_ptr<HardwareDevice>> fleet;

public:
    void registerDevice(std::unique_ptr<HardwareDevice> dev) {
        if (dev) fleet.push_back(std::move(dev));
    }

    int countDevicesAtLeastTier(int minTier) const {
        int count = 0;
        for (const auto& d : fleet) {
            if (d->powerTier() >= minTier) ++count; // Virtual dispatch!
        }
        return count;
    }

    const HardwareDevice* findBySerial(const std::string& serial) const {
        for (const auto& d : fleet) {
            if (d->id() == serial) return d.get();
        }
        return nullptr;
    }

    void printAll() const {
        for (const auto& d : fleet) d->printSpec();
    }
};

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of Virtual Dispatch:
//   1. `fleet` holds `unique_ptr<HardwareDevice>` pointing to:
//      - [0] `EdgeSensor("SNS-01")`     (vptr -> EdgeSensor vtable)
//      - [1] `ComputeGateway("GW-02")`  (vptr -> ComputeGateway vtable)
//      - [2] `ServerRack("SRV-03")`     (vptr -> ServerRack vtable)
//   2. `countDevicesAtLeastTier(3)` loops i = 0..2:
//      - i=0: `d->powerTier()` looks up EdgeSensor::powerTier() -> 1 (< 3).
//      - i=1: `d->powerTier()` looks up ComputeGateway::powerTier() -> 3 (>= 3, count=1).
//      - i=2: `d->powerTier()` looks up ServerRack::powerTier() -> 5 (>= 3, count=2).
//   3. Returns 2!
// ============================================================================

void runTracedOopTests() {
    std::cout << "\n--- [Level 2 | Phase 6] Traced OOP & Polymorphism Tests ---\n";

    DeviceFleetManager mgr;
    mgr.registerDevice(std::make_unique<EdgeSensor>("SNS-01"));
    mgr.registerDevice(std::make_unique<ComputeGateway>("GW-02"));
    mgr.registerDevice(std::make_unique<ServerRack>("SRV-03"));

    mgr.printAll();
    assert(mgr.countDevicesAtLeastTier(3) == 2);
    assert(mgr.findBySerial("GW-02")->category() == "Compute Gateway");
    assert(mgr.findBySerial("MISSING") == nullptr);

    std::cout << "All OOP polymorphism assertions passed!\n";
}

int main() {
    std::cout << "====================================================\n";
    std::cout << " 01_03: OOP, Inheritance & Polymorphism (2 Levels)\n";
    std::cout << "====================================================\n";

    runTracedOopTests();
    return 0;
}
