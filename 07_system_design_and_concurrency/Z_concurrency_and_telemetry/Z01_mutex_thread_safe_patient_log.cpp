// Z01. Thread-Safe Clinical Log (std::mutex & std::lock_guard)
// CerebraCare Context: Safely append wearable sensor events from multiple
//   concurrent limb sensors (left ankle IMU, right ankle IMU) without data races.
// Concepts: std::thread, std::mutex, std::lock_guard
// Complexity: O(1) amortized append under lock.

#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

class ThreadSafeClinicalLog {
private:
    std::mutex mtx;
    std::vector<std::string> entries;
public:
    void addEntry(const std::string& msg) {
        std::lock_guard<std::mutex> lock(mtx);
        entries.push_back(msg);
    }
    size_t size() {
        std::lock_guard<std::mutex> lock(mtx);
        return entries.size();
    }
};

int main() {
    ThreadSafeClinicalLog log;
    auto worker = [&](const std::string& sensorName) {
        for (int i = 0; i < 5; ++i) {
            log.addEntry(sensorName + "-frame-" + std::to_string(i));
        }
    };

    std::thread t1(worker, "Left-IMU");
    std::thread t2(worker, "Right-IMU");
    t1.join();
    t2.join();

    std::cout << "Total thread-safe telemetry frames logged: " << log.size() << "\n";
    return 0;
}
