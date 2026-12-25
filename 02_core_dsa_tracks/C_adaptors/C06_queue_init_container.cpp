// C6. Queue - Initialized from Deque
// CerebraCare Context: Construct std::queue directly from an existing std::deque of scheduled IDs.
// Concepts: std::queue constructor from underlying container
// Target Complexity: O(N) init

#include <iostream>
#include <queue>
#include <deque>

int main() {
    std::deque<int> initial = {10, 20, 30};
    std::queue<int, std::deque<int>> q(initial);
    while (!q.empty()) {
        std::cout << q.front() << " ";
        q.pop();
    }
    std::cout << "\n";
    return 0;
}
