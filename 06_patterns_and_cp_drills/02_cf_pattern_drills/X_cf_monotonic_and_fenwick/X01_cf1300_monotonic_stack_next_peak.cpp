// X01. [CF ~1300] Monotonic Stack - Days Until Next Higher Motor Score
// CerebraCare Problem: For each day's motor score, compute how many days the
//   patient had to wait until achieving a strictly higher score (0 if none).
// Approach: Decreasing monotonic stack storing indices.
// Complexity: O(N) time, O(N) space.

#include <iostream>
#include <stack>
#include <vector>

std::vector<int> daysToHigherScore(const std::vector<int>& scores) {
    std::vector<int> waitDays(scores.size(), 0);
    std::stack<int> st; // indices with decreasing scores
    for (int i = 0; i < static_cast<int>(scores.size()); ++i) {
        while (!st.empty() && scores[i] > scores[st.top()]) {
            int prevIdx = st.top();
            st.pop();
            waitDays[prevIdx] = i - prevIdx;
        }
        st.push(i);
    }
    return waitDays;
}

int main() {
    std::vector<int> scores = {72, 70, 74, 71, 73, 78};
    auto wait = daysToHigherScore(scores);
    std::cout << "Days until higher motor score: ";
    for (int w : wait) std::cout << w << " ";
    std::cout << "\n";
    return 0;
}
