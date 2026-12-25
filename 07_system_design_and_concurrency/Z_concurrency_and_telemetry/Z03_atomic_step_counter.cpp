// Z03. Lock-Free Atomic Step Counter (std::atomic)
// CerebraCare Context: Accumulate gait steps concurrently from left and right
//   foot-pod threads without mutex overhead using std::atomic<int>.
// Concepts: <atomic>, fetch_add, memory_order_relaxed
// Complexity: O(1) per atomic increment.

#include <atomic>
#include <iostream>
#include <thread>

int main() {
    std::atomic<int> totalSteps{0};

    auto countLeg = [&](int steps) {
        for (int i = 0; i < steps; ++i) {
            totalSteps.fetch_add(1, std::memory_order_relaxed);
        }
    };

    std::thread leftFoot(countLeg, 250);
    std::thread rightFoot(countLeg, 250);
    leftFoot.join();
    rightFoot.join();

    std::cout << "Atomic total bilateral steps: " << totalSteps.load() << "\n";
    return 0;
}
