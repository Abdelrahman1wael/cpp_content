// 01_03. OOP, Inheritance, Polymorphism & Device Fleet Services
// CerebraCare Context: Model a polymorphic hierarchy of Cerebral Palsy assistive
//   devices (AFOBrace, PosteriorWalker, RoboticGaitTrainer) and a Fleet Service.
// Concepts: Virtual methods, override, unique_ptr polymorphism, fleet service
// Target Complexity: O(N) over N devices in fleet

#include <iostream>
#include <memory>
#include <string>
#include <vector>

class TherapyDevice {
protected:
    std::string serialId;
public:
    explicit TherapyDevice(std::string id) : serialId(std::move(id)) {}
    virtual ~TherapyDevice() = default;

    const std::string& id() const { return serialId; }
    virtual std::string category() const = 0;
    virtual int supportLevel() const = 0;

    void printSpec() const {
        std::cout << "[" << serialId << "] " << category()
                  << " | Support Level: " << supportLevel() << "/5\n";
    }
};

class AFOBrace : public TherapyDevice {
public:
    explicit AFOBrace(std::string id) : TherapyDevice(std::move(id)) {}
    std::string category() const override { return "Ankle-Foot Orthosis (AFO)"; }
    int supportLevel() const override { return 2; }
};

class PosteriorWalker : public TherapyDevice {
public:
    explicit PosteriorWalker(std::string id) : TherapyDevice(std::move(id)) {}
    std::string category() const override { return "Posterior Gait Walker"; }
    int supportLevel() const override { return 4; }
};

class RoboticGaitTrainer : public TherapyDevice {
public:
    explicit RoboticGaitTrainer(std::string id) : TherapyDevice(std::move(id)) {}
    std::string category() const override { return "Robotic Gait Trainer"; }
    int supportLevel() const override { return 5; }
};

// --- New Clinical Services ---

class DeviceFleetService {
private:
    std::vector<std::unique_ptr<TherapyDevice>> fleet;
public:
    void addDevice(std::unique_ptr<TherapyDevice> dev) {
        fleet.push_back(std::move(dev));
    }

    int countHighSupportDevices(int minLevel) const {
        int count = 0;
        for (const auto& d : fleet) {
            if (d->supportLevel() >= minLevel) ++count;
        }
        return count;
    }

    const TherapyDevice* findBySerialId(const std::string& serial) const {
        for (const auto& d : fleet) {
            if (d->id() == serial) return d.get();
        }
        return nullptr;
    }

    void printFleet() const {
        for (const auto& d : fleet) d->printSpec();
    }
};

int main() {
    DeviceFleetService service;
    service.addDevice(std::make_unique<AFOBrace>("DEV-AFO-01"));
    service.addDevice(std::make_unique<PosteriorWalker>("DEV-WLK-09"));
    service.addDevice(std::make_unique<RoboticGaitTrainer>("DEV-ROB-03"));

    service.printFleet();
    std::cout << "High-support devices (>=4): " << service.countHighSupportDevices(4) << "\n";
    if (const auto* found = service.findBySerialId("DEV-ROB-03")) {
        std::cout << "Located serial DEV-ROB-03: " << found->category() << "\n";
    }
    return 0;
}
