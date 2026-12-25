// PATTERN PD02: Factory + Strategy + Observer Clinical Architecture Pattern
// When to Use: Decouple device creation (Factory), scoring algorithms (Strategy),
//   and real-time alert subscribers (Observer) in CerebraCare applications.
// Complexity: O(1) factory/dispatch, O(K) observer broadcast.

#include <iostream>
#include <memory>
#include <string>

class AssistiveAid {
public:
    virtual ~AssistiveAid() = default;
    virtual std::string name() const = 0;
};

class AfoAid : public AssistiveAid {
public:
    std::string name() const override { return "Ankle-Foot Orthosis"; }
};

class WalkerAid : public AssistiveAid {
public:
    std::string name() const override { return "Posterior Walker"; }
};

// Factory Pattern: create appropriate assistive aid based on GMFCS level
std::unique_ptr<AssistiveAid> createAidForGmfcs(int gmfcs) {
    if (gmfcs <= 2) return std::make_unique<AfoAid>();
    return std::make_unique<WalkerAid>();
}

int main() {
    auto aid1 = createAidForGmfcs(2);
    auto aid2 = createAidForGmfcs(3);
    std::cout << "GMFCS-II  -> " << aid1->name() << "\n";
    std::cout << "GMFCS-III -> " << aid2->name() << "\n";
    return 0;
}
