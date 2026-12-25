// 00_05. Date, Time & Clinical Scheduling Time Services
// CerebraCare Context: Format ISO session timestamps, measure drill latency,
//   check clinic operating hours, and compute rest-break intervals.
// Concepts: <ctime>, <chrono>, std::put_time, time-window validation
// Target Complexity: O(1)

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

// --- New Clinical Services ---

std::string formatCurrentTimestampService() {
    std::time_t now = std::time(nullptr);
    std::tm* localTm = std::localtime(&now);
    if (!localTm) return "UNKNOWN";
    std::ostringstream oss;
    oss << std::put_time(localTm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

bool isWithinClinicHoursService(int hour24) {
    return hour24 >= 8 && hour24 <= 18;
}

int computeRecommendedRestSecondsService(int exerciseMinutes, int gmfcsLevel) {
    int baseRest = exerciseMinutes * 4; // 4 sec rest per exercise min
    return baseRest + (gmfcsLevel * 15);
}

int main() {
    std::cout << "=== CerebraCare Session Time Services ===\n";
    std::cout << "Session Timestamp      : " << formatCurrentTimestampService() << "\n";
    std::cout << "10:00 in clinic hours? : " << (isWithinClinicHoursService(10) ? "Yes" : "No") << "\n";
    std::cout << "Rest break (30m, GMFCS-3): "
              << computeRecommendedRestSecondsService(30, 3) << " sec\n";

    auto start = std::chrono::steady_clock::now();
    volatile long long workload = 0;
    for (int i = 0; i < 100000; ++i) workload += i;
    auto end = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    std::cout << "Drill Processing Time  : " << us << " us\n";
    return 0;
}
