// I04. Linear Queue (FIFO) - Outpatient Clinic Intake
// CerebraCare Context: Process arriving Cerebral Palsy patients for physical
//   therapy evaluations in strict First-In, First-Out arrival order.
// Concepts: Array-backed queue, front/rear indices, enqueue, dequeue
// Target Complexity: O(1) enqueue, O(1) dequeue

#include <iostream>
#include <string>
#include <vector>

class ClinicQueue {
private:
    std::vector<std::string> buffer;
    int frontIdx = 0;
    int rearIdx = -1;
    int count = 0;
    int capacity;

public:
    explicit ClinicQueue(int cap) : buffer(cap), capacity(cap) {}

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == capacity; }

    bool enqueue(const std::string& patient) {
        if (isFull()) return false;
        rearIdx++;
        if (rearIdx >= capacity) return false; // Linear queue limit
        buffer[rearIdx] = patient;
        count++;
        return true;
    }

    bool dequeue(std::string& patient) {
        if (isEmpty()) return false;
        patient = buffer[frontIdx++];
        count--;
        return true;
    }
};

int main() {
    ClinicQueue intake(5);
    intake.enqueue("Maya (PT Eval)");
    intake.enqueue("Omar (Gait Lab)");
    intake.enqueue("Nour (OT Hand)");

    std::string nextPatient;
    while (intake.dequeue(nextPatient)) {
        std::cout << "Calling next patient: " << nextPatient << "\n";
    }
    return 0;
}
