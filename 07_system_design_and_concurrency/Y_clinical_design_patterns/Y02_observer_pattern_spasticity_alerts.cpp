// Y02. Observer Pattern - Real-Time Spasticity Alert Dispatch
// CerebraCare Context: Notify subscribed clinical dashboards (Physical Therapist,
//   Neurologist, Caregiver App) whenever wearable EMG detects a spasticity spike.
// Concepts: Observer interface, subject subscription list, decoupled notifications
// Complexity: O(K) per alert for K subscribers.

#include <iostream>
#include <memory>
#include <string>
#include <vector>

class AlertObserver {
public:
    virtual ~AlertObserver() = default;
    virtual void onSpasticityAlert(int patientId, int emgUv) = 0;
};

class TherapistDashboard : public AlertObserver {
public:
    void onSpasticityAlert(int patientId, int emgUv) override {
        std::cout << "[PT Dashboard] Patient " << patientId << " EMG=" << emgUv << " uV\n";
    }
};

class CaregiverApp : public AlertObserver {
public:
    void onSpasticityAlert(int patientId, int emgUv) override {
        std::cout << "[Caregiver App] Stretch reminder for Patient " << patientId
                  << " (" << emgUv << " uV)\n";
    }
};

class TelemetryHub {
private:
    std::vector<std::shared_ptr<AlertObserver>> observers;
public:
    void subscribe(std::shared_ptr<AlertObserver> obs) {
        observers.push_back(std::move(obs));
    }
    void publishReading(int patientId, int emgUv) {
        if (emgUv < 170) return;
        for (const auto& obs : observers) obs->onSpasticityAlert(patientId, emgUv);
    }
};

int main() {
    TelemetryHub hub;
    hub.subscribe(std::make_shared<TherapistDashboard>());
    hub.subscribe(std::make_shared<CaregiverApp>());
    hub.publishReading(101, 130); // Normal
    hub.publishReading(101, 195); // Triggers alert
    return 0;
}
