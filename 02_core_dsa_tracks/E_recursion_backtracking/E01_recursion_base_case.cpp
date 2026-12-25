// E1. Recursion - Base Case, Countdown & Therapy Rest Intervals (Simple -> Medium -> Hard)
// CerebraCare Context: Model guided rest-timer countdowns, recursive total
//   repetition counting, and recursive fatigue-decay simulation.
// Concepts: Base case, recursive step, tail recursion, accumulator passing
// Target Complexity: O(N) time, O(N) call stack

#include <iostream>
#include <vector>

// [SIMPLE] Print guided rest countdown to 0
void restCountdown(int sec) {
    if (sec <= 0) {
        std::cout << "Go!\n";
        return;
    }
    std::cout << sec << "... ";
    restCountdown(sec - 1);
}

// [MEDIUM] Recursively sum therapy repetitions across N sets
int sumRepetitions(const std::vector<int>& sets, size_t idx = 0) {
    if (idx >= sets.size()) return 0;
    return sets[idx] + sumRepetitions(sets, idx + 1);
}

// [HARD] Simulate recursive fatigue recovery (recovers half remaining fatigue each minute)
int minutesToRecover(int fatigue, int safeThreshold) {
    if (fatigue <= safeThreshold) return 0;
    return 1 + minutesToRecover(fatigue / 2, safeThreshold);
}

int main() {
    std::cout << "Rest timer: ";
    restCountdown(3);

    std::vector<int> reps = {10, 12, 12, 8};
    std::cout << "Total reps: " << sumRepetitions(reps) << "\n";
    std::cout << "Recovery minutes (fatigue 80 -> <=10): " << minutesToRecover(80, 10) << "\n";
    return 0;
}
