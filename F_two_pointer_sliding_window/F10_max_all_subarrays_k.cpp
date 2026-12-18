// F10. Sliding Window + Deque - Max of All Size-K Windows
// CerebraCare Context: Output the highest score in every sliding window of size K in O(N) time.
// Concepts: Monotonic decreasing deque
// Target Complexity: O(N) time, O(K) space

#include <iostream>
#include <vector>
#include <deque>

int main() {
    std::vector<int> scores = {5, 9, 6, 8, 7, 10};
    int K = 3;
    std::deque<int> dq;
    for (int i = 0; i < static_cast<int>(scores.size()); ++i) {
        if (!dq.empty() && dq.front() <= i - K) dq.pop_front();
        while (!dq.empty() && scores[dq.back()] <= scores[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= K - 1) std::cout << scores[dq.front()] << " ";
    }
    std::cout << "\n";
    return 0;
}
