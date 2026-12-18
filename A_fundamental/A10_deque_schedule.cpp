// A10. Deque - Two-Ended Schedule Manager
// CerebraCare Context: Insert urgent warm-ups at the front and routine cooldowns at the back using std::deque.
// Concepts: std::deque, push_front, push_back, pop_front
// Target Complexity: O(1) at both ends

#include <iostream>
#include <deque>
#include <string>

int main() {
    std::deque<std::string> schedule;
    schedule.push_back("MemoryCards");
    schedule.push_back("CooldownStretch");
    schedule.push_front("UrgentMotorWarmup");

    while (!schedule.empty()) {
        std::cout << "Running: " << schedule.front() << "\n";
        schedule.pop_front();
    }
    return 0;
}
