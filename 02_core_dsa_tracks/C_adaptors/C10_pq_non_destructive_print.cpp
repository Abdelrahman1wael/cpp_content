// C10. Priority Queue - Non-Destructive Priority Print
// CerebraCare Context: Display all activities in priority order using a temporary copy.
// Concepts: Priority queue copy traversal
// Target Complexity: O(N log N) print

#include <iostream>
#include <queue>

void printOrder(std::priority_queue<int> copy) {
    while (!copy.empty()) {
        std::cout << copy.top() << " ";
        copy.pop();
    }
    std::cout << "\n";
}

int main() {
    std::priority_queue<int> pq;
    pq.push(3); pq.push(10); pq.push(6);
    printOrder(pq);
    std::cout << "Live PQ size still: " << pq.size() << "\n";
    return 0;
}
