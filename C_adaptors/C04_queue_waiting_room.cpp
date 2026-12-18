// C4. Queue - FIFO Therapy Waiting Room
// CerebraCare Context: Manage waiting patients with front(), back(), and temporary-copy listing.
// Concepts: std::queue, FIFO, copy traversal
// Target Complexity: O(1) push/pop, O(N) display

#include <iostream>
#include <queue>
#include <string>

void showQueue(std::queue<std::string> copy) {
    std::cout << "Waiting: ";
    while (!copy.empty()) {
        std::cout << copy.front() << " ";
        copy.pop();
    }
    std::cout << "\n";
}

int main() {
    std::queue<std::string> q;
    q.push("Maya"); q.push("Ali"); q.push("Sara");
    std::cout << "Front: " << q.front() << ", Back: " << q.back() << "\n";
    showQueue(q);
    q.pop();
    std::cout << "Next served: " << q.front() << "\n";
    return 0;
}
