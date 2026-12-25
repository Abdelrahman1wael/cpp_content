// PATTERN PD01: RAII Scope Guard & Smart Pointer Ownership Pattern
// When to Use: Guarantee deterministic cleanup of clinical locks, files, or heap
//   objects even when early returns or exceptions occur.
// Complexity: O(1) construction/destruction.

#include <iostream>
#include <memory>
#include <string>

class ScopeGuard {
private:
    std::string resourceName;
public:
    explicit ScopeGuard(std::string name) : resourceName(std::move(name)) {
        std::cout << "[Acquire] " << resourceName << "\n";
    }
    ~ScopeGuard() {
        std::cout << "[Release] " << resourceName << "\n";
    }
    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;
};

int main() {
    ScopeGuard lock("Patient-101-Session");
    auto record = std::make_unique<std::string>("GMFCS-II Gait Record");
    std::cout << "Active: " << *record << "\n";
    return 0; // ScopeGuard & unique_ptr release deterministically in reverse order
}
