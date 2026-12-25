// C9. Priority Queue - Top-K Best Performances
// CerebraCare Context: Maintain a bounded min-heap of size K to find the top K highest scores.
// Concepts: Bounded min-heap pattern
// Target Complexity: O(N log K) time, O(K) space

#include <iostream>
#include <queue>
#include <vector>
#include <functional>

int main() {
    std::vector<int> stream = {55, 90, 72, 95, 88, 60};
    int K = 3;
    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;
    for (int s : stream) {
        minHeap.push(s);
        if (static_cast<int>(minHeap.size()) > K) minHeap.pop();
    }
    std::cout << "Top " << K << " scores: ";
    while (!minHeap.empty()) {
        std::cout << minHeap.top() << " ";
        minHeap.pop();
    }
    std::cout << "\n";
    return 0;
}
