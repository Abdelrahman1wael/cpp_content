// C4. Queue - Waiting Room Simulation & Wait-Time Problem Solving (Simple -> Medium -> Hard)
// Problem Solving: Simulate FIFO outpatient PT arrivals, compute total wait time
//   across N patients with variable service durations, and find max queue length.
// Complexity: O(N) time, O(N) space.

#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

// [SIMPLE] Serve all queued patients in FIFO order
std::vector<int> serveFifo(std::queue<int> q) {
    std::vector<int> order;
    while (!q.empty()) {
        order.push_back(q.front());
        q.pop();
    }
    return order;
}

// [MEDIUM] Compute total cumulative waiting time for patients with durations d[i]
long long totalWaitTime(const std::vector<int>& durations) {
    long long elapsed = 0, totalWait = 0;
    for (int d : durations) {
        totalWait += elapsed;
        elapsed += d;
    }
    return totalWait;
}

// [HARD] Max simultaneous patients in waiting room given arrival & finish times
int maxWaitingRoomOccupancy(const std::vector<int>& arrival, const std::vector<int>& duration) {
    std::queue<int> finishTimes;
    int maxOcc = 0;
    for (size_t i = 0; i < arrival.size(); ++i) {
        while (!finishTimes.empty() && finishTimes.front() <= arrival[i]) {
            finishTimes.pop();
        }
        finishTimes.push(arrival[i] + duration[i]);
        maxOcc = std::max(maxOcc, static_cast<int>(finishTimes.size()));
    }
    return maxOcc;
}

int main() {
    assert(totalWaitTime({10, 20, 15}) == 40); // 0 + 10 + 30
    assert(maxWaitingRoomOccupancy({0, 5, 10, 35}, {20, 20, 20, 10}) == 3);
    std::cout << "C04 passed all queue problem-solving tests.\n";
    return 0;
}
