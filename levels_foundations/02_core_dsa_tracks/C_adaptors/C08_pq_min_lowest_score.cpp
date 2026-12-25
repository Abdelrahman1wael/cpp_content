// ============================================================================
// C08. std::priority_queue — Min-Heap, K-Way Merge, Huffman & Dijkstra
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> C Adaptors
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <functional>, <iostream>, <limits>, <queue>, <string>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Min-Heap Comparators, Negation Pitfall & Bottom-K
//     Phase 1: std::greater<>, `a.score > b.score` & Why `-INT_MIN` Overflows
//     Phase 2: Multi-Criteria Min-Heap & Bottom-K Smallest (Size-K Max-Heap)
//
//   LEVEL 2 — Classic Min-Heap Algorithms
//     Phase 3: K-Way Sorted Array Merge in O(N log K)
//     Phase 4: Optimal Rope/File Merge (Huffman Cost) & Min Meeting Rooms
//     Phase 5: Dijkstra's Shortest Path in O((V + E) log V)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - push / pop             : O(log N)
//   - mergeKSortedArrays     : O(N log K) where N = total elements
//   - dijkstraShortestPaths  : O((V + E) log V)
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: MIN-HEAP COMPARATORS & BOTTOM-K
// ============================================================================
// For a Min-Heap in `std::priority_queue`:
//   - Built-in types: `std::priority_queue<int, std::vector<int>, std::greater<int>>`
//   - Custom structs: `cmp(a, b)` returns `a.score > b.score` (larger score
//     has LOWER priority so smallest score floats to `top()`).
//   - Note on the `-x` trick: pushing `-x` into a default max-heap avoids
//     writing `std::greater<>`, BUT fails on `INT_MIN` (`-INT_MIN` is signed
//     integer overflow UB!). Using `std::greater<>` is always safer and cleaner.

struct ScoreEntry {
    std::string name;
    int score;
};

struct LowestScoreFirst {
    bool operator()(const ScoreEntry& a, const ScoreEntry& b) const {
        if (a.score != b.score) return a.score > b.score; // Smaller score on top
        return a.name > b.name;                           // Tie-break: A before Z
    }
};

// [SIMPLE-1] Return the `k` smallest elements (ascending) in O(N log K) time
// using a max-heap of size `k`.
std::vector<int> bottomKSmallest(const std::vector<int>& nums, size_t k) {
    if (k == 0) return {};
    std::priority_queue<int> maxHeap;
    for (int x : nums) {
        if (maxHeap.size() < k) {
            maxHeap.push(x);
        } else if (x < maxHeap.top()) {
            maxHeap.pop();
            maxHeap.push(x);
        }
    }
    std::vector<int> out;
    out.reserve(maxHeap.size());
    while (!maxHeap.empty()) {
        out.push_back(maxHeap.top());
        maxHeap.pop();
    }
    std::reverse(out.begin(), out.end());
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 3: K-WAY SORTED ARRAY MERGE IN O(N LOG K)
// ============================================================================
// Given `k` already-sorted arrays totaling `N` elements:
//   - Push the first element `(val, arrIdx, elemIdx)` of each non-empty array
//     into a min-heap (size <= K).
//   - Repeatedly pop the global minimum, append to output, and push the next
//     element from that same array (if `elemIdx + 1 < arrays[arrIdx].size()`).
// Complexity: O(N log K) time, O(K) heap space.

std::vector<int> mergeKSortedArrays(const std::vector<std::vector<int>>& arrays) {
    struct Cursor {
        int val;
        size_t arrIdx;
        size_t elemIdx;
        bool operator>(const Cursor& o) const { return val > o.val; }
    };

    std::priority_queue<Cursor, std::vector<Cursor>, std::greater<Cursor>> minHeap;
    size_t totalSize = 0;
    for (size_t i = 0; i < arrays.size(); ++i) {
        totalSize += arrays[i].size();
        if (!arrays[i].empty()) {
            minHeap.push({arrays[i][0], i, 0});
        }
    }

    std::vector<int> merged;
    merged.reserve(totalSize);
    while (!minHeap.empty()) {
        Cursor c = minHeap.top();
        minHeap.pop();
        merged.push_back(c.val);
        if (c.elemIdx + 1 < arrays[c.arrIdx].size()) {
            minHeap.push({arrays[c.arrIdx][c.elemIdx + 1], c.arrIdx, c.elemIdx + 1});
        }
    }
    return merged;
}

// ============================================================================
// LEVEL 2 — PHASE 4: OPTIMAL MERGE COST (HUFFMAN) & MEETING ROOMS II
// ============================================================================

// [MEDIUM-1] Connect Ropes / Optimal File Merge Cost:
// Merging two ropes of lengths `a` and `b` costs `a + b`.
// Always merging the TWO SHORTEST ropes minimizes total cost (Huffman greedy)!
// Complexity: O(N log N) time, O(N) space.
long long minConnectCost(const std::vector<int>& lengths) {
    if (lengths.size() <= 1) return 0;
    std::priority_queue<long long, std::vector<long long>, std::greater<long long>>
        minHeap(lengths.begin(), lengths.end());

    long long totalCost = 0;
    while (minHeap.size() > 1) {
        long long a = minHeap.top(); minHeap.pop();
        long long b = minHeap.top(); minHeap.pop();
        long long merged = a + b;
        totalCost += merged;
        minHeap.push(merged);
    }
    return totalCost;
}

// [HARD-1] Minimum Conference Rooms Required (Meeting Rooms II):
// Given intervals `[start, end)`, sort by `start` ascending.
// Maintain a min-heap of active room END TIMES:
//   - If the earliest-finishing room ends `<= current.start`, reuse it (`pop`).
//   - Push `current.end` into the min-heap.
//   - Heap size at the end (or peak) is the minimum rooms needed!
int minRoomsRequired(std::vector<std::pair<int, int>> intervals) {
    if (intervals.empty()) return 0;
    std::sort(intervals.begin(), intervals.end());

    std::priority_queue<int, std::vector<int>, std::greater<int>> endTimes;
    for (const auto& [start, end] : intervals) {
        if (!endTimes.empty() && endTimes.top() <= start) {
            endTimes.pop(); // Room became free -> reuse it
        }
        endTimes.push(end);
    }
    return static_cast<int>(endTimes.size());
}

// ============================================================================
// LEVEL 2 — PHASE 5: DIJKSTRA'S SHORTEST PATH (NON-NEGATIVE WEIGHTS)
// ============================================================================
// Classic Single-Source Shortest Path in O((V + E) log V) time:
//   - Min-heap stores `(distance, vertex)`.
//   - On pop `(d, u)`: if `d > dist[u]`, this is a stale entry from an older
//     relaxation -> skip immediately!
//   - For every edge `u --(w >= 0)--> v`: if `d + w < dist[v]`, update
//     `dist[v]` and push `(dist[v], v)`.

struct WeightedEdge {
    int to;
    int weight; // Must be >= 0
};

std::vector<long long> dijkstraShortestPaths(
    int n, const std::vector<std::vector<WeightedEdge>>& adj, int src) {
    const long long INF = std::numeric_limits<long long>::max() / 4;
    std::vector<long long> dist(static_cast<size_t>(n), INF);

    using State = std::pair<long long, int>; // (dist, node)
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;

    dist[static_cast<size_t>(src)] = 0;
    pq.emplace(0, src);

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[static_cast<size_t>(u)]) continue; // Skip stale entry

        for (const auto& e : adj[static_cast<size_t>(u)]) {
            assert(e.weight >= 0);
            long long nd = d + e.weight;
            if (nd < dist[static_cast<size_t>(e.to)]) {
                dist[static_cast<size_t>(e.to)] = nd;
                pq.emplace(nd, e.to);
            }
        }
    }
    return dist;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `minConnectCost({4, 3, 2, 6})` ===\n";
    // Min-heap initially: [2, 3, 4, 6]
    //   1. Pop 2 & 3 -> merge=5 (cost += 5 -> 5),  push 5 -> [4, 5, 6]
    //   2. Pop 4 & 5 -> merge=9 (cost += 9 -> 14), push 9 -> [6, 9]
    //   3. Pop 6 & 9 -> merge=15(cost += 15-> 29), push 15-> [15]
    // Total optimal cost = 29!
    std::cout << "  Optimal connect cost = " << minConnectCost({4, 3, 2, 6}) << "\n";

    std::cout << "\n=== Phase 6B: Traced Dijkstra (4 nodes) ===\n";
    // 0--(4)-->1, 0--(1)-->2, 2--(2)-->1, 1--(1)-->3, 2--(5)-->3
    //   Pop (0, 0): relax 1->4, 2->1
    //   Pop (1, 2): relax 1->min(4, 1+2)=3, 3->6
    //   Pop (3, 1): relax 3->min(6, 3+1)=4
    //   Pop (4, 1): stale (4 > dist[1]=3) -> skip!
    //   Pop (4, 3): done -> dist = [0, 3, 1, 4]
    std::vector<std::vector<WeightedEdge>> adj(4);
    adj[0] = {{1, 4}, {2, 1}};
    adj[1] = {{3, 1}};
    adj[2] = {{1, 2}, {3, 5}};
    auto d = dijkstraShortestPaths(4, adj, 0);
    std::cout << "  dist[0..3]: " << d[0] << " " << d[1] << " "
              << d[2] << " " << d[3] << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    std::priority_queue<ScoreEntry, std::vector<ScoreEntry>, LowestScoreFirst> pq;
    pq.push({"Maze", 85});
    pq.push({"FingerTap", 42});
    pq.push({"Balance", 42});
    pq.push({"Memory", 68});
    assert(pq.top().name == "Balance" && pq.top().score == 42);
    assert((bottomKSmallest({9, 2, 7, 1, 5, 3}, 3) == std::vector<int>{1, 2, 3}));

    // Phase 3 tests: K-way merge
    auto merged = mergeKSortedArrays({{1, 4, 5}, {1, 3, 4}, {2, 6}});
    assert((merged == std::vector<int>{1, 1, 2, 3, 4, 4, 5, 6}));

    // Phase 4 tests: Connect ropes & Meeting Rooms II
    assert(minConnectCost({4, 3, 2, 6}) == 29);
    assert(minConnectCost({10}) == 0);
    assert(minRoomsRequired({{0, 30}, {5, 10}, {15, 20}}) == 2);
    assert(minRoomsRequired({{7, 10}, {2, 4}}) == 1);

    // Phase 5 tests: Dijkstra
    std::vector<std::vector<WeightedEdge>> adj(4);
    adj[0] = {{1, 4}, {2, 1}};
    adj[1] = {{3, 1}};
    adj[2] = {{1, 2}, {3, 5}};
    assert((dijkstraShortestPaths(4, adj, 0) == std::vector<long long>{0, 3, 1, 4}));

    std::cout << "\n[PASS] All C08 min-heap assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
