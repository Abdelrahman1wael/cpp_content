// R01. Greedy Interval Scheduling - Maximizing Therapy Room Utilization
// CerebraCare Context: Select the maximum number of non-overlapping PT/OT
//   sessions for a single Gait Lab room using earliest-finish-time greedy choice.
// Concepts: Greedy sorting by end time, interval compatibility
// Target Complexity: O(N log N) time, O(1) extra space

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct TherapySlot {
    std::string patient;
    int startHour;
    int endHour;
};

int main() {
    std::vector<TherapySlot> requests = {
        {"Maya", 9, 11}, {"Omar", 10, 12}, {"Nour", 11, 13},
        {"Kareem", 12, 14}, {"Lina", 13, 15}
    };

    std::sort(requests.begin(), requests.end(), [](const TherapySlot& a, const TherapySlot& b) {
        return a.endHour < b.endHour;
    });

    std::cout << "=== Optimal Gait-Lab Room Schedule ===\n";
    int lastEnd = -1;
    int scheduled = 0;
    for (const auto& r : requests) {
        if (r.startHour >= lastEnd) {
            std::cout << "  " << r.patient << " [" << r.startHour << ":00 - " << r.endHour << ":00]\n";
            lastEnd = r.endHour;
            ++scheduled;
        }
    }
    std::cout << "Total sessions scheduled: " << scheduled << "\n";
    return 0;
}
