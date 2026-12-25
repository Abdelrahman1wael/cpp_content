// 01_02. Smart Pointers & Protocol Registry Ownership Services
// CerebraCare Context: Automatically manage PatientProfile ownership (unique_ptr),
//   share RehabProtocols (shared_ptr), and observe without owning (weak_ptr).
// Concepts: std::unique_ptr, std::shared_ptr, std::weak_ptr, std::move, RAII
// Target Complexity: O(1) ownership transfer and reference-counted sharing

#include <iostream>
#include <memory>
#include <string>
#include <vector>

struct RehabProtocol {
    std::string title;
    int weeklySessions;
    RehabProtocol(std::string t, int s) : title(std::move(t)), weeklySessions(s) {}
};

struct PatientProfile {
    int id;
    std::string name;
    std::shared_ptr<RehabProtocol> protocol;
};

// --- New Clinical Services ---

class ProtocolRegistryService {
private:
    std::vector<std::weak_ptr<RehabProtocol>> tracked;
public:
    void registerProtocol(const std::shared_ptr<RehabProtocol>& proto) {
        tracked.push_back(proto);
    }

    int activeProtocolCount() const {
        int active = 0;
        for (const auto& wp : tracked) {
            if (!wp.expired()) ++active;
        }
        return active;
    }
};

std::unique_ptr<PatientProfile> transferPatientToClinicService(
    std::unique_ptr<PatientProfile> patient,
    std::shared_ptr<RehabProtocol> newProtocol) {
    if (patient) patient->protocol = std::move(newProtocol);
    return patient;
}

int main() {
    ProtocolRegistryService registry;
    auto gaitPlan = std::make_shared<RehabProtocol>("GMFCS-II Gait & Balance", 4);
    auto otPlan   = std::make_shared<RehabProtocol>("Fine-Motor Hand OT", 3);
    registry.registerProtocol(gaitPlan);
    registry.registerProtocol(otPlan);

    auto p1 = std::make_unique<PatientProfile>(PatientProfile{101, "Maya", gaitPlan});
    p1 = transferPatientToClinicService(std::move(p1), otPlan);

    std::cout << p1->name << " reassigned to: " << p1->protocol->title << "\n";
    std::cout << "Active tracked protocols: " << registry.activeProtocolCount() << "\n";
    return 0;
}
