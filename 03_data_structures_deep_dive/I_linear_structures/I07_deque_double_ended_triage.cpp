// I06. Double-Ended Queue (Deque) - Urgent & Routine Triage
// CerebraCare Context: Support inserting urgent spasticity flare-ups at the front
//   and routine follow-up visits at the back of the therapist's schedule.
// Concepts: std::deque, push_front, push_back, pop_front, pop_back
// Target Complexity: O(1) amortized insertion/deletion at both ends

#include <deque>
#include <iostream>
#include <string>

int main() {
    std::deque<std::string> triage;

    triage.push_back("Routine: Maya - Gait Review");
    triage.push_back("Routine: Omar - Stretch Plan");
    triage.push_front("URGENT: Kareem - Acute Spasm Check");

    std::cout << "=== Therapist Triage Queue ===\n";
    while (!triage.empty()) {
        std::cout << "Serving -> " << triage.front() << "\n";
        triage.pop_front();
    }
    return 0;
}
