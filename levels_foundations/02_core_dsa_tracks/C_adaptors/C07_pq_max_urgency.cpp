// ============================================================================
// C07. std::priority_queue — Max-Heap, Tie-Breaking, Top-K & Lazy Deletion
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> C Adaptors
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <functional>, <iostream>, <queue>, <string>, <unordered_map>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Binary Heap Internals, Comparator Direction & Tie-Breaking
//     Phase 1: Why `a < b` Makes a Max-Heap & O(N) Build vs O(log N) Push/Pop
//     Phase 2: Multi-Criteria Tie-Breaking (Highest Priority, Earliest seqId)
//
//   LEVEL 2 — Top-K Streaming, Greedy Heap Scheduling & Lazy Deletion
//     Phase 3: Top-K Largest Elements in O(N log K) Using a Size-K Min-Heap
//     Phase 4: Greedy Max-Heap Interleaving (No Two Adjacent Equal Chars)
//     Phase 5: Lazy-Deletion Max-Heap (O(log N) Arbitrary Remove & Update)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - push / pop      : O(log N)
//   - top             : O(1)
//   - topKLargest     : O(N log K) time, O(K) space
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: COMPARATOR DIRECTION & HEAP BASICS
// ============================================================================
// WHY `std::priority_queue` COMPARATORS LOOK "BACKWARDS":
//   `std::priority_queue` puts the element considered "LARGEST" at `top()`.
//   Think of `cmp(a, b)` as answering: "Should `a` have LOWER priority than `b`?"
//     - `a.priority < b.priority` -> `a` is lower priority than `b` -> MAX-HEAP!
//     - `a.priority > b.priority` -> `a` is lower priority than `b` -> MIN-HEAP!

struct TaskItem {
    std::string name;
    int priority;
    int seqId; // Arrival sequence number for deterministic FIFO tie-breaking
};

// [SIMPLE-1] Max-Heap comparator with FIFO tie-breaking:
// Higher `priority` wins; if priorities tie, SMALLER `seqId` wins!
struct MaxPriorityFifoTie {
    bool operator()(const TaskItem& a, const TaskItem& b) const {
        if (a.priority != b.priority) {
            return a.priority < b.priority; // Higher priority sits on top
        }
        return a.seqId > b.seqId;           // Smaller seqId sits on top
    }
};

void demonstrateMaxHeapTieBreak() {
    std::cout << "=== Phase 1 & 2: Max-Heap with FIFO Tie-Breaking ===\n";
    std::priority_queue<TaskItem, std::vector<TaskItem>, MaxPriorityFifoTie> pq;
    pq.push({"ColorMatch", 2, 1});
    pq.push({"MotorControl", 5, 2});
    pq.push({"MemoryGrid", 5, 3}); // Same priority 5, later seqId=3
    pq.push({"SortPass", 4, 4});

    while (!pq.empty()) {
        const auto& t = pq.top();
        std::cout << "  P" << t.priority << " #" << t.seqId << " " << t.name << "\n";
        pq.pop();
    }
}

// ============================================================================
// LEVEL 2 — PHASE 3: TOP-K LARGEST IN A STREAM (MIN-HEAP OF SIZE K)
// ============================================================================
// Why use a MIN-HEAP to find the K LARGEST elements?
//   Maintain a min-heap of the best `k` elements seen so far.
//   The smallest of those `k` winners sits at `minHeap.top()` (the "gatekeeper").
//   For each new element `x`:
//     - If `heap.size() < k`: push `x`.
//     - Else if `x > heap.top()`: `pop()` the gatekeeper and `push(x)`.
//   Total time: O(N log K), space: O(K) — ideal when N = 10^8 and K = 100!

std::vector<int> topKLargest(const std::vector<int>& stream, size_t k) {
    if (k == 0) return {};
    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;

    for (int x : stream) {
        if (minHeap.size() < k) {
            minHeap.push(x);
        } else if (x > minHeap.top()) {
            minHeap.pop();
            minHeap.push(x);
        }
    }

    std::vector<int> out;
    out.reserve(minHeap.size());
    while (!minHeap.empty()) {
        out.push_back(minHeap.top());
        minHeap.pop();
    }
    std::reverse(out.begin(), out.end()); // Return descending order
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 4: GREEDY MAX-HEAP INTERLEAVING (HARD)
// ============================================================================
// Reorganize String (LeetCode 767):
//   Rearrange characters of `s` so no two adjacent characters are equal
//   (returns `""` if impossible, i.e. `maxFreq > (N + 1) / 2`).
//   Algorithm:
//     Push `(freq, char)` into a max-heap.
//     Repeatedly pop the TWO most frequent remaining chars `(f1, c1)` and
//     `(f2, c2)`, append both to output, decrement counts, and push back any
//     with remaining count > 0! If 1 char remains at the end, append it.
// Complexity: O(N log A) where A <= 26 (effectively O(N)).

std::string reorganizeNoAdjacent(const std::string& s) {
    int counts[26] = {0};
    for (char ch : s) {
        ++counts[ch - 'a'];
    }

    std::priority_queue<std::pair<int, char>> pq;
    for (int i = 0; i < 26; ++i) {
        if (counts[i] > 0) {
            if (counts[i] > static_cast<int>((s.size() + 1) / 2)) {
                return ""; // Pigeonhole impossibility
            }
            pq.emplace(counts[i], static_cast<char>('a' + i));
        }
    }

    std::string out;
    out.reserve(s.size());
    while (pq.size() >= 2) {
        auto [f1, c1] = pq.top(); pq.pop();
        auto [f2, c2] = pq.top(); pq.pop();
        out.push_back(c1);
        out.push_back(c2);
        if (--f1 > 0) pq.emplace(f1, c1);
        if (--f2 > 0) pq.emplace(f2, c2);
    }
    if (!pq.empty()) {
        out.push_back(pq.top().second);
    }
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 5: LAZY-DELETION MAX-HEAP (ARBITRARY REMOVE & UPDATE)
// ============================================================================
// `std::priority_queue` does NOT support deleting or updating an arbitrary ID
// in the middle of the heap.
// Solution — Lazy Deletion with Generation / Active Map:
//   - Maintain `liveScore_[id]` for currently active IDs.
//   - On `upsert(id, newPriority)`: set `liveScore_[id] = newPriority` and
//     push `(newPriority, id)` onto the max-heap.
//   - On `remove(id)`: erase `id` from `liveScore_` in O(1) avg.
//   - `purgeStale()`: while `!pq_.empty()`, if `pq_.top().second` is not in
//     `liveScore_` OR `liveScore_[id] != pq_.top().first`, pop and discard!
//   Every pushed entry is popped at most once -> O(log N) amortized!

class DeletableMaxHeap {
public:
    void upsert(int id, int priority) {
        livePriority_[id] = priority;
        pq_.emplace(priority, id);
    }

    bool remove(int id) {
        return livePriority_.erase(id) > 0;
    }

    bool empty() {
        purgeStale();
        return pq_.empty();
    }

    std::pair<int, int> top() {
        purgeStale();
        assert(!pq_.empty());
        return pq_.top(); // (priority, id)
    }

    void pop() {
        purgeStale();
        assert(!pq_.empty());
        int id = pq_.top().second;
        pq_.pop();
        livePriority_.erase(id);
    }

private:
    std::priority_queue<std::pair<int, int>> pq_;
    std::unordered_map<int, int> livePriority_;

    void purgeStale() {
        while (!pq_.empty()) {
            auto [prio, id] = pq_.top();
            auto it = livePriority_.find(id);
            if (it != livePriority_.end() && it->second == prio) {
                break; // Top is live and up-to-date!
            }
            pq_.pop(); // Stale or deleted entry -> discard
        }
    }
};

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== Phase 6A: Traced `topKLargest({5, 1, 9, 3, 12, 7}, k=3)` ===\n";
    // Min-heap (gatekeeper at top):
    //   5  -> [5]
    //   1  -> [1, 5]
    //   9  -> [1, 5, 9] (size=3, gatekeeper=1)
    //   3  -> 3 > 1 -> pop 1, push 3  -> [3, 5, 9] (gatekeeper=3)
    //   12 -> 12 > 3-> pop 3, push 12 -> [5, 9, 12] (gatekeeper=5)
    //   7  -> 7 > 5 -> pop 5, push 7  -> [7, 9, 12]
    // Reversed output: [12, 9, 7]
    auto top3 = topKLargest({5, 1, 9, 3, 12, 7}, 3);
    std::cout << "  Top 3: ";
    for (int v : top3) std::cout << v << " ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced `DeletableMaxHeap` ===\n";
    // upsert(1, 50), upsert(2, 90), upsert(3, 70)
    // remove(2) -> livePriority_={1:50, 3:70}
    // upsert(1, 80) -> livePriority_={1:80, 3:70}
    // top() purges stale (90, 2), returns (80, 1)!
    DeletableMaxHeap dh;
    dh.upsert(1, 50);
    dh.upsert(2, 90);
    dh.upsert(3, 70);
    dh.remove(2);
    dh.upsert(1, 80);
    auto [p, id] = dh.top();
    std::cout << "  Live top after remove(2) & bump(1->80): id=" << id
              << ", prio=" << p << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    std::priority_queue<TaskItem, std::vector<TaskItem>, MaxPriorityFifoTie> pq;
    pq.push({"A", 2, 1});
    pq.push({"B", 5, 2});
    pq.push({"C", 5, 3});
    assert(pq.top().name == "B"); // P5, earlier seqId=2
    pq.pop();
    assert(pq.top().name == "C"); // P5, seqId=3

    // Phase 3 tests: Top-K Largest
    assert((topKLargest({5, 1, 9, 3, 12, 7}, 3) == std::vector<int>{12, 9, 7}));
    assert(topKLargest({1, 2}, 0).empty());

    // Phase 4 tests: reorganizeNoAdjacent
    std::string r1 = reorganizeNoAdjacent("aab");
    assert(r1 == "aba");
    assert(reorganizeNoAdjacent("aaab").empty());
    std::string r2 = reorganizeNoAdjacent("aaabbc");
    assert(r2.size() == 6);
    for (size_t i = 1; i < r2.size(); ++i) {
        assert(r2[i] != r2[i - 1]);
    }

    // Phase 5 tests: DeletableMaxHeap
    DeletableMaxHeap dh;
    dh.upsert(1, 50);
    dh.upsert(2, 90);
    dh.upsert(3, 70);
    assert(dh.remove(2));
    assert(!dh.remove(2));
    dh.upsert(1, 80);
    assert((dh.top() == std::pair<int, int>{80, 1}));
    dh.pop();
    assert((dh.top() == std::pair<int, int>{70, 3}));
    dh.pop();
    assert(dh.empty());

    std::cout << "\n[PASS] All C07 std::priority_queue assertions passed!\n";
}

int main() {
    demonstrateMaxHeapTieBreak();
    runTracedExamples();
    runSelfTests();
    return 0;
}
