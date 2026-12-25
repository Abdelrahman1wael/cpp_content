// PATTERN PC03: Greedy Interval Sort & Top-K Priority-Queue Pattern
// When to Use:
//   - Interval Sort: Scheduling non-overlapping sessions (sort by end time).
//   - Min-Heap Top-K: Streaming top-K highest scores in O(N log K) time.
// Complexity: Interval O(N log N); Top-K O(N log K).

#include <algorithm>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

// Pattern A: Greedy Non-Overlapping Interval Count
int maxNonOverlapping(std::vector<std::pair<int, int>> intervals) {
    std::sort(intervals.begin(), intervals.end(), [](const auto& a, const auto& b) {
        return a.second < b.second;
    });
    int count = 0, lastEnd = -1;
    for (const auto& [start, end] : intervals) {
        if (start >= lastEnd) {
            ++count;
            lastEnd = end;
        }
    }
    return count;
}

// Pattern B: Min-Heap Top-K Extractor
std::vector<int> topKElements(const std::vector<int>& stream, size_t k) {
    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;
    for (int x : stream) {
        minHeap.push(x);
        if (minHeap.size() > k) minHeap.pop();
    }
    std::vector<int> res;
    while (!minHeap.empty()) {
        res.push_back(minHeap.top());
        minHeap.pop();
    }
    return res;
}

int main() {
    std::cout << "Max non-overlapping rooms: "
              << maxNonOverlapping({{9, 11}, {10, 12}, {11, 13}}) << "\n";
    auto top2 = topKElements({70, 92, 81, 88, 75}, 2);
    std::cout << "Top-2 scores: " << top2[0] << ", " << top2[1] << "\n";
    return 0;
}
