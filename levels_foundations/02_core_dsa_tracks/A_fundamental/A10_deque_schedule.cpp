// ============================================================================
// A10. std::deque — Chunked Architecture, Monotonic Windows & 0-1 BFS
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> A Fundamental
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <deque>, <iostream>, <limits>, <string>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Deque Internals, Both-Ends O(1) Ops & Work-Stealing Scheduler
//     Phase 1: Segmented Block Map vs std::vector, Reference Stability
//     Phase 2: Work-Stealing ScheduleDeque & Deque Palindrome Check
//
//   LEVEL 2 — Monotonic Deques & 0-1 BFS Shortest Paths
//     Phase 3: Sliding Window Max/Min & Bounded-Diff Subarray (Two Deques)
//     Phase 4: Shortest Subarray with Sum >= K (Prefix Sums + Monotonic Deque)
//     Phase 5: 0-1 BFS Shortest Path in O(V + E) Using std::deque
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - push_front / push_back / pop_front / pop_back / [i] : O(1)
//   - Sliding Window Max/Min / Bounded-Diff / Sum >= K    : O(N) total
//   - 0-1 BFS Shortest Path                               : O(V + E)
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <deque>
#include <iostream>
#include <limits>
#include <string>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: DEQUE ARCHITECTURE VS STD::VECTOR
// ============================================================================
// How does `std::deque<T>` achieve O(1) push/pop at BOTH ends AND O(1) `[i]`?
//   Unlike `std::vector` (one contiguous buffer), `std::deque` allocates a
//   sequence of fixed-size memory chunks (e.g. 512B or 4KB blocks) indexed by
//   a small central pointer map ("spine"):
//     spine: [ ptr0 ] [ ptr1 ] [ ptr2 ]
//              |        |        |
//           [chunk0] [chunk1] [chunk2]
//
//   Consequences:
//     1. Growing at front or back only allocates a new chunk — NEVER copies
//        all existing elements like `std::vector` reallocation!
//     2. References/pointers to existing elements remain VALID after
//        `push_front` or `push_back` (though iterators are invalidated).
//     3. `operator[]` does 2 pointer dereferences (slightly slower than vector
//        for pure linear scans, so prefer `vector` unless you need `push_front`
//        or `pop_front`).
//     4. `std::deque` has NO `.capacity()` or `.reserve()`.

void demonstrateDequeBasics() {
    std::cout << "=== Phase 1: std::deque O(1) Both-Ends & Reference Stability ===\n";
    std::deque<int> dq;
    dq.push_back(20);
    const int* ptrTo20 = &dq.front(); // Address of element 20

    dq.push_front(10);
    dq.push_back(30);
    // `ptrTo20` is STILL valid after push_front and push_back!
    std::cout << "  dq=[";
    for (size_t i = 0; i < dq.size(); ++i) {
        std::cout << dq[i] << (i + 1 < dq.size() ? ", " : "");
    }
    std::cout << "], *ptrTo20=" << *ptrTo20 << "\n";
}

// ============================================================================
// LEVEL 1 — PHASE 2: WORK-STEALING SCHEDULE DEQUE & PALINDROME CHECK
// ============================================================================

// [SIMPLE-1] Work-Stealing / Priority-Dispatch Schedule:
//   - Normal tasks enqueue at the back (`pushNormal`).
//   - Urgent tasks jump to the front (`pushUrgent`).
//   - Local worker consumes from the front (`popNext`).
//   - Idle peer worker steals from the back (`stealBack`) to minimize contention!
struct Job {
    int id;
    std::string label;
};

class ScheduleDeque {
public:
    void pushNormal(int id, std::string label) {
        jobs_.push_back(Job{id, std::move(label)});
    }

    void pushUrgent(int id, std::string label) {
        jobs_.push_front(Job{id, std::move(label)});
    }

    bool popNext(Job& out) {
        if (jobs_.empty()) return false;
        out = std::move(jobs_.front());
        jobs_.pop_front();
        return true;
    }

    bool stealBack(Job& out) {
        if (jobs_.empty()) return false;
        out = std::move(jobs_.back());
        jobs_.pop_back();
        return true;
    }

    bool empty() const { return jobs_.empty(); }
    size_t size() const { return jobs_.size(); }

private:
    std::deque<Job> jobs_;
};

// [SIMPLE-2] Palindrome check using a deque (compare front & back inward).
bool isPalindromeDeque(const std::string& s) {
    std::deque<char> dq(s.begin(), s.end());
    while (dq.size() > 1) {
        if (dq.front() != dq.back()) return false;
        dq.pop_front();
        dq.pop_back();
    }
    return true;
}

// ============================================================================
// LEVEL 2 — PHASE 3: MONOTONIC SLIDING WINDOW MAX / MIN & BOUNDED-DIFF
// ============================================================================

// [MEDIUM-1] Sliding Window Maximum in O(N) time, O(K) space:
// Maintains a deque of INDICES whose corresponding values are strictly
// decreasing from front to back:
//   1. Evict `dq.front()` if it fell outside `[i - k + 1 .. i]`.
//   2. Pop from `dq.back()` while `nums[dq.back()] <= nums[i]` (those older,
//      smaller elements can never become window max again).
//   3. Push `i` at back. Once `i + 1 >= k`, `nums[dq.front()]` is the max!
std::vector<int> slidingWindowMax(const std::vector<int>& nums, size_t k) {
    std::vector<int> result;
    if (k == 0 || nums.size() < k) return result;
    result.reserve(nums.size() - k + 1);

    std::deque<size_t> dq;
    for (size_t i = 0; i < nums.size(); ++i) {
        if (!dq.empty() && dq.front() + k <= i) {
            dq.pop_front();
        }
        while (!dq.empty() && nums[dq.back()] <= nums[i]) {
            dq.pop_back();
        }
        dq.push_back(i);
        if (i + 1 >= k) {
            result.push_back(nums[dq.front()]);
        }
    }
    return result;
}

// [MEDIUM-2] Sliding Window Minimum in O(N) time (monotonic increasing deque).
std::vector<int> slidingWindowMin(const std::vector<int>& nums, size_t k) {
    std::vector<int> result;
    if (k == 0 || nums.size() < k) return result;
    result.reserve(nums.size() - k + 1);

    std::deque<size_t> dq;
    for (size_t i = 0; i < nums.size(); ++i) {
        if (!dq.empty() && dq.front() + k <= i) {
            dq.pop_front();
        }
        while (!dq.empty() && nums[dq.back()] >= nums[i]) {
            dq.pop_back();
        }
        dq.push_back(i);
        if (i + 1 >= k) {
            result.push_back(nums[dq.front()]);
        }
    }
    return result;
}

// [HARD-1] Longest Subarray with `max(window) - min(window) <= limit` in O(N):
// Combines two monotonic deques (`maxDq` decreasing, `minDq` increasing) with
// a variable-width sliding window `[left .. right]`:
//   - Expand `right`, updating `maxDq` and `minDq`.
//   - While `nums[maxDq.front()] - nums[minDq.front()] > limit`, shrink `left`
//     (and pop any expired front index from `maxDq` / `minDq`).
size_t longestSubarrayWithDiffLimit(const std::vector<int>& nums, int limit) {
    std::deque<size_t> maxDq;
    std::deque<size_t> minDq;
    size_t left = 0;
    size_t best = 0;

    for (size_t right = 0; right < nums.size(); ++right) {
        while (!maxDq.empty() && nums[maxDq.back()] <= nums[right]) maxDq.pop_back();
        while (!minDq.empty() && nums[minDq.back()] >= nums[right]) minDq.pop_back();
        maxDq.push_back(right);
        minDq.push_back(right);

        while (nums[maxDq.front()] - nums[minDq.front()] > limit) {
            if (maxDq.front() == left) maxDq.pop_front();
            if (minDq.front() == left) minDq.pop_front();
            ++left;
        }
        best = std::max(best, right - left + 1);
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 4: SHORTEST SUBARRAY WITH SUM >= K (NEGATIVE NUMBERS OK!)
// ============================================================================
// Standard two-pointer sliding window FAILS when negative numbers exist because
// expanding can decrease the sum.
// Fix (O(N) Prefix Sums + Monotonic Increasing Deque):
//   Let `pref[i]` be the sum of `nums[0..i-1]`. We want smallest `i - j` with
//   `pref[i] - pref[j] >= k`:
//   1. While `pref[i] - pref[dq.front()] >= k`: record `i - dq.front()` and
//      `pop_front()` (any future `i' > i` paired with that `dq.front()` would
//      give a strictly longer subarray, so we never need `dq.front()` again!).
//   2. While `pref[dq.back()] >= pref[i]`: `pop_back()` (if `pref[i] <= pref[j]`
//      with `i > j`, then `i` is both larger-indexed AND has a smaller prefix,
//      strictly dominating `j`!).
int shortestSubarrayAtLeastK(const std::vector<int>& nums, long long k) {
    const size_t n = nums.size();
    std::vector<long long> pref(n + 1, 0);
    for (size_t i = 0; i < n; ++i) {
        pref[i + 1] = pref[i] + nums[i];
    }

    std::deque<size_t> dq;
    size_t best = n + 1;
    for (size_t i = 0; i <= n; ++i) {
        while (!dq.empty() && pref[i] - pref[dq.front()] >= k) {
            best = std::min(best, i - dq.front());
            dq.pop_front();
        }
        while (!dq.empty() && pref[dq.back()] >= pref[i]) {
            dq.pop_back();
        }
        dq.push_back(i);
    }
    return (best <= n) ? static_cast<int>(best) : -1;
}

// ============================================================================
// LEVEL 2 — PHASE 5: 0-1 BFS SHORTEST PATH USING STD::DEQUE
// ============================================================================
// When every edge weight in a graph is either `0` or `1`:
//   - Standard Dijkstra takes O((V + E) log V).
//   - 0-1 BFS uses `std::deque<int>` to keep the queue sorted by distance in
//     O(V + E) time!
//       * Relaxing a weight-0 edge -> `dq.push_front(v)`
//       * Relaxing a weight-1 edge -> `dq.push_back(v)`
//   Every vertex's distance is finalized on its first pop if we check
//   `if (d > dist[u]) continue;` (or relax strictly on `dist[u] + w < dist[v]`).

struct Edge01 {
    int to;
    int weight; // 0 or 1
};

std::vector<int> zeroOneBfs(int n, const std::vector<std::vector<Edge01>>& adj,
                            int src) {
    const int INF = std::numeric_limits<int>::max() / 2;
    std::vector<int> dist(static_cast<size_t>(n), INF);
    std::deque<int> dq;

    dist[static_cast<size_t>(src)] = 0;
    dq.push_front(src);

    while (!dq.empty()) {
        int u = dq.front();
        dq.pop_front();
        for (const auto& e : adj[static_cast<size_t>(u)]) {
            int nd = dist[static_cast<size_t>(u)] + e.weight;
            if (nd < dist[static_cast<size_t>(e.to)]) {
                dist[static_cast<size_t>(e.to)] = nd;
                if (e.weight == 0) {
                    dq.push_front(e.to);
                } else {
                    dq.push_back(e.to);
                }
            }
        }
    }
    return dist;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== Phase 6A: Traced Sliding Window Maximum (k=3) ===\n";
    // Input: {1, 3, -1, -3, 5, 3}
    //   i=0 ( 1): dq=[0]
    //   i=1 ( 3): 1<=3 pop -> dq=[1]
    //   i=2 (-1): dq=[1, 2]           -> window [0..2] max = nums[1] = 3
    //   i=3 (-3): dq=[1, 2, 3]        -> window [1..3] max = nums[1] = 3
    //   i=4 ( 5): pop 3,2,1 (all<=5) -> dq=[4] -> window [2..4] max = 5
    //   i=5 ( 3): dq=[4, 5]           -> window [3..5] max = 5
    auto maxes = slidingWindowMax({1, 3, -1, -3, 5, 3}, 3);
    std::cout << "  Window maxes: ";
    for (int m : maxes) std::cout << m << " ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced 0-1 BFS ===\n";
    // Graph (4 nodes): 0 --(1)--> 1, 0 --(1)--> 2, 2 --(0)--> 1, 1 --(0)--> 3
    //   Pop 0 (dist=0): push_back(1, d=1), push_back(2, d=1) -> dq=[1, 2]
    //   Pop 1 (dist=1): 1->3 (w=0) -> push_front(3, d=1)     -> dq=[3, 2]
    //   Pop 3 (dist=1): done!
    std::vector<std::vector<Edge01>> adj(4);
    adj[0].push_back({1, 1});
    adj[0].push_back({2, 1});
    adj[2].push_back({1, 0});
    adj[1].push_back({3, 0});
    auto dist = zeroOneBfs(4, adj, 0);
    std::cout << "  dist[0..3]: " << dist[0] << " " << dist[1] << " "
              << dist[2] << " " << dist[3] << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    ScheduleDeque sched;
    sched.pushNormal(1, "Routine");
    sched.pushNormal(2, "Batch");
    sched.pushUrgent(99, "Hotfix");
    Job j{};
    assert(sched.popNext(j) && j.id == 99);
    assert(sched.stealBack(j) && j.id == 2);
    assert(sched.popNext(j) && j.id == 1 && sched.empty());

    assert(isPalindromeDeque("racecar"));
    assert(!isPalindromeDeque("deque"));

    // Phase 3 tests: Sliding Window Max, Min & Bounded-Diff
    assert((slidingWindowMax({1, 3, -1, -3, 5, 3}, 3) == std::vector<int>{3, 3, 5, 5}));
    assert((slidingWindowMin({1, 3, -1, -3, 5, 3}, 3) == std::vector<int>{-1, -3, -3, -3}));
    assert(longestSubarrayWithDiffLimit({8, 2, 4, 7}, 4) == 2);       // {2, 4}
    assert(longestSubarrayWithDiffLimit({10, 1, 2, 4, 7, 2}, 5) == 4); // {2, 4, 7, 2}

    // Phase 4 tests: Shortest Subarray >= K (with negatives)
    assert(shortestSubarrayAtLeastK({2, -1, 2}, 3) == 3);
    assert(shortestSubarrayAtLeastK({1, 2}, 4) == -1);
    assert(shortestSubarrayAtLeastK({84, -37, 32, 40, 95}, 167) == 3); // 32 + 40 + 95

    // Phase 5 tests: 0-1 BFS
    std::vector<std::vector<Edge01>> adj(4);
    adj[0].push_back({1, 1});
    adj[0].push_back({2, 0});
    adj[2].push_back({1, 0});
    adj[1].push_back({3, 1});
    auto dist = zeroOneBfs(4, adj, 0);
    assert((dist == std::vector<int>{0, 0, 0, 1})); // 0->2(0)->1(0)->3(1) = 1

    std::cout << "\n[PASS] All A10 deque & monotonic window assertions passed!\n";
}

int main() {
    demonstrateDequeBasics();
    runTracedExamples();
    runSelfTests();
    return 0;
}
