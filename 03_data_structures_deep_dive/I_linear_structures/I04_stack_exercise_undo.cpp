// I03. Stack (LIFO) - Exercise Step Undo & Posture State History
// CerebraCare Context: Track therapist-guided posture/exercise adjustments in
//   Last-In, First-Out order so any step can be rolled back safely.
// Concepts: Fixed-capacity stack class, push, pop, top, underflow/overflow guards
// Target Complexity: O(1) push, pop, peek; O(N) display

#include <iostream>
#include <string>
#include <vector>

class ExerciseHistoryStack {
private:
    std::vector<std::string> data;
    size_t capacity;

public:
    explicit ExerciseHistoryStack(size_t cap) : capacity(cap) {}

    bool isEmpty() const { return data.empty(); }
    bool isFull() const { return data.size() >= capacity; }

    bool push(const std::string& step) {
        if (isFull()) {
            std::cout << "History full; cannot log '" << step << "'\n";
            return false;
        }
        data.push_back(step);
        return true;
    }

    bool pop(std::string& removed) {
        if (isEmpty()) return false;
        removed = data.back();
        data.pop_back();
        return true;
    }

    std::string peek() const {
        return isEmpty() ? "NONE" : data.back();
    }
};

int main() {
    ExerciseHistoryStack history(5);
    history.push("Ankle-Foot Orthosis Fitted");
    history.push("Parallel Bars Height +2cm");
    history.push("Treadmill Speed 1.2 km/h");

    std::cout << "Current active state: " << history.peek() << "\n";

    std::string undone;
    if (history.pop(undone)) {
        std::cout << "Undid adjustment    : " << undone << "\n";
    }
    std::cout << "Reverted active state: " << history.peek() << "\n";
    return 0;
}
