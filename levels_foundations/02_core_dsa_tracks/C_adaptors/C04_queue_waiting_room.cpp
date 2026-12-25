// ============================================================================
// C04. std::queue — FIFO Simulation, Round-Robin, Rate Limiter & Grid BFS
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> C Adaptors
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <list>, <queue>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Queue Adaptor Mechanics & Single-Server FIFO Simulation
//     Phase 1: Backing Containers (deque vs list, why vector fails) & front/back
//     Phase 2: FIFO Service, Cumulative Wait & Arrival-Aware Queue Simulation
//
//   LEVEL 2 — Round-Robin Scheduling, Rate Limiting & Multi-Source BFS
//     Phase 3: Round-Robin Time-Quantum Scheduler (OS Process Queue)
//     Phase 4: Sliding-Window Rate Limiter & Concurrent Occupancy Queue
//     Phase 5: Multi-Source 2D Grid BFS (Shortest Distance to Nearest Target)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - push / pop / front / back     : O(1)
//   - Rate Limiter / Single-Server  : O(1) amortized per event
//   - Multi-Source Grid BFS         : O(R * C) time & space
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <list>
#include <queue>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: QUEUE ADAPTOR MECHANICS
// ============================================================================
// `std::queue<T, Container>` provides strict FIFO access:
//   - `push(x)` / `emplace(args...)` -> appends to the BACK (`c.push_back`)
//   - `front()`                      -> reads the oldest element at FRONT
//   - `back()`                       -> reads the newest element at BACK
//   - `pop()`                        -> removes the FRONT element (`c.pop_front`)
//
// Why `std::queue<int, std::vector<int>>` does NOT compile on `pop()`:
//   `std::vector` intentionally omits `pop_front()` because shifting N elements
//   costs O(N). `std::deque` (default) and `std::list` both offer O(1) `pop_front()`.

void demonstrateQueueBacking() {
    std::cout << "=== Phase 1: std::queue Backing Containers ===\n";
    std::queue<int, std::list<int>> listQueue;
    listQueue.push(10);
    listQueue.push(20);
    std::cout << "  front=" << listQueue.front()
              << ", back=" << listQueue.back() << "\n";
}

// ============================================================================
// LEVEL 1 — PHASE 2: SINGLE-SERVER FIFO SIMULATION (SIMPLE -> MEDIUM)
// ============================================================================

// [SIMPLE-1] Drain a queue in strict FIFO order.
std::vector<int> serveFifo(std::queue<int> q) {
    std::vector<int> order;
    while (!q.empty()) {
        order.push_back(q.front());
        q.pop();
    }
    return order;
}

// [SIMPLE-2] Cumulative waiting time when all N items arrive at t = 0
// and are served back-to-back with durations `d[i]`.
long long totalWaitTimeAtZero(const std::vector<int>& durations) {
    long long elapsed = 0;
    long long totalWait = 0;
    for (int d : durations) {
        totalWait += elapsed;
        elapsed += d;
    }
    return totalWait;
}

// [MEDIUM-1] Arrival-aware Single-Server FIFO Simulation:
// Given sorted `arrival[i]` and `duration[i]`, compute each job's wait time
// (`startTime - arrival[i]`) and total server idle time.
struct SimMetrics {
    std::vector<long long> waitTimes;
    long long totalIdleTime = 0;
    long long finishTime = 0;
};

SimMetrics simulateSingleServer(const std::vector<int>& arrival,
                                const std::vector<int>& duration) {
    assert(arrival.size() == duration.size());
    SimMetrics m;
    m.waitTimes.reserve(arrival.size());

    long long serverFreeAt = 0;
    for (size_t i = 0; i < arrival.size(); ++i) {
        if (arrival[i] > serverFreeAt) {
            m.totalIdleTime += (arrival[i] - serverFreeAt);
            serverFreeAt = arrival[i];
        }
        m.waitTimes.push_back(serverFreeAt - arrival[i]);
        serverFreeAt += duration[i];
    }
    m.finishTime = serverFreeAt;
    return m;
}

// ============================================================================
// LEVEL 2 — PHASE 3: ROUND-ROBIN TIME-QUANTUM SCHEDULER (MEDIUM)
// ============================================================================
// Classic OS Scheduler:
//   Each process `i` needs `bursts[i]` CPU ticks. The scheduler gives the front
//   process up to `quantum` ticks:
//     - If `remaining <= quantum`: process finishes at `time + remaining`!
//     - Otherwise: process runs for `quantum` ticks, its remaining burst drops
//       by `quantum`, and it is re-enqueued at the BACK of the queue!

std::vector<int> roundRobinCompletionTimes(const std::vector<int>& bursts,
                                           int quantum) {
    assert(quantum > 0);
    struct Proc {
        size_t id;
        int rem;
    };
    std::queue<Proc> ready;
    for (size_t i = 0; i < bursts.size(); ++i) {
        if (bursts[i] > 0) ready.push({i, bursts[i]});
    }

    std::vector<int> completion(bursts.size(), 0);
    int clock = 0;
    while (!ready.empty()) {
        Proc p = ready.front();
        ready.pop();
        int slice = std::min(quantum, p.rem);
        clock += slice;
        p.rem -= slice;
        if (p.rem == 0) {
            completion[p.id] = clock;
        } else {
            ready.push(p);
        }
    }
    return completion;
}

// ============================================================================
// LEVEL 2 — PHASE 4: SLIDING-WINDOW RATE LIMITER & OCCUPANCY QUEUE
// ============================================================================

// [MEDIUM-2] Sliding-Window Hit Counter / Rate Limiter (LeetCode 933):
// Records a request at timestamp `t` (non-decreasing) and returns how many
// requests occurred in `[t - windowSize, t]` in O(1) amortized time!
class SlidingRateCounter {
public:
    explicit SlidingRateCounter(long long windowSize) : window_(windowSize) {
        assert(windowSize >= 0);
    }

    size_t recordHit(long long timestamp) {
        hits_.push(timestamp);
        while (!hits_.empty() && hits_.front() < timestamp - window_) {
            hits_.pop();
        }
        return hits_.size();
    }

private:
    long long window_;
    std::queue<long long> hits_;
};

// [HARD-1] Max simultaneous occupancy when finish times are non-decreasing:
// Each arrival evicts all queued items whose `finishTime <= arrival[i]`.
int maxConcurrentOccupancy(const std::vector<int>& arrival,
                           const std::vector<int>& duration) {
    assert(arrival.size() == duration.size());
    std::queue<int> finishTimes;
    int maxOcc = 0;
    for (size_t i = 0; i < arrival.size(); ++i) {
        while (!finishTimes.empty() && finishTimes.front() <= arrival[i]) {
            finishTimes.pop();
        }
        finishTimes.push(arrival[i] + duration[i]);
        maxOcc = std::max(maxOcc, static_cast<int>(finishTimes.size()));
    }
    return maxOcc;
}

// ============================================================================
// LEVEL 2 — PHASE 5: MULTI-SOURCE 2D GRID BFS (HARD)
// ============================================================================
// Given an `R x C` binary grid where `0` = source/beacon and `1` = empty cell,
// compute the shortest Manhattan distance from EVERY cell to its nearest `0`!
//
// Why Multi-Source BFS works in ONE O(R * C) pass:
//   Push ALL `0` cells into `std::queue` initially with `dist = 0`.
//   Because BFS explores cells in non-decreasing distance order (0, 1, 2, ...),
//   the FIRST time any `1` cell is reached is guaranteed to be its shortest
//   distance to ANY `0`!

std::vector<std::vector<int>> nearestZeroDistances(
    const std::vector<std::vector<int>>& grid) {
    if (grid.empty() || grid[0].empty()) return {};
    const int R = static_cast<int>(grid.size());
    const int C = static_cast<int>(grid[0].size());

    std::vector<std::vector<int>> dist(
        static_cast<size_t>(R), std::vector<int>(static_cast<size_t>(C), -1));
    std::queue<std::pair<int, int>> q;

    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            if (grid[static_cast<size_t>(r)][static_cast<size_t>(c)] == 0) {
                dist[static_cast<size_t>(r)][static_cast<size_t>(c)] = 0;
                q.emplace(r, c);
            }
        }
    }

    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if (nr >= 0 && nr < R && nc >= 0 && nc < C &&
                dist[static_cast<size_t>(nr)][static_cast<size_t>(nc)] == -1) {
                dist[static_cast<size_t>(nr)][static_cast<size_t>(nc)] =
                    dist[static_cast<size_t>(r)][static_cast<size_t>(c)] + 1;
                q.emplace(nr, nc);
            }
        }
    }
    return dist;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== Phase 6A: Traced Round-Robin Scheduler (quantum=3) ===\n";
    // Bursts: [5, 2, 4], quantum = 3
    //   t=0: pop P0(5) -> runs 3 (t=3), rem=2 -> push P0(2). Queue: [P1(2), P2(4), P0(2)]
    //   t=3: pop P1(2) -> runs 2 (t=5), rem=0 -> DONE! completion[1] = 5
    //   t=5: pop P2(4) -> runs 3 (t=8), rem=1 -> push P2(1). Queue: [P0(2), P2(1)]
    //   t=8: pop P0(2) -> runs 2 (t=10), rem=0 -> DONE! completion[0] = 10
    //   t=10:pop P2(1) -> runs 1 (t=11), rem=0 -> DONE! completion[2] = 11
    auto comp = roundRobinCompletionTimes({5, 2, 4}, 3);
    std::cout << "  Completion times: " << comp[0] << ", " << comp[1]
              << ", " << comp[2] << "\n";

    std::cout << "\n=== Phase 6B: Traced Multi-Source Grid BFS ===\n";
    // Grid: [[0,1,1], [1,1,1], [1,1,0]]
    //   Seed queue with (0,0) and (2,2) at dist=0.
    //   Wave 1 (dist=1): (0,1), (1,0), (2,1), (1,2)
    //   Wave 2 (dist=2): (0,2), (1,1), (2,0)
    auto dist = nearestZeroDistances({{0, 1, 1}, {1, 1, 1}, {1, 1, 0}});
    std::cout << "  Center (1,1) dist=" << dist[1][1]
              << ", corner (0,2) dist=" << dist[0][2] << "\n";
}

void runSelfTests() {
    // Phase 2 tests
    std::queue<int> q;
    q.push(1); q.push(2); q.push(3);
    assert((serveFifo(q) == std::vector<int>{1, 2, 3}));
    assert(totalWaitTimeAtZero({10, 20, 15}) == 40); // 0 + 10 + 30

    auto sim = simulateSingleServer({0, 2, 20}, {5, 4, 3});
    assert((sim.waitTimes == std::vector<long long>{0, 3, 0}));
    assert(sim.totalIdleTime == 11); // Free at 9, next arrives at 20
    assert(sim.finishTime == 23);

    // Phase 3 tests: Round-Robin
    assert((roundRobinCompletionTimes({5, 2, 4}, 3) == std::vector<int>{10, 5, 11}));

    // Phase 4 tests: Rate Limiter & Occupancy
    SlidingRateCounter rl(3000);
    assert(rl.recordHit(1) == 1);
    assert(rl.recordHit(100) == 2);
    assert(rl.recordHit(3001) == 3); // [1..3001] has 1, 100, 3001
    assert(rl.recordHit(3002) == 3); // 1 evicted -> [2..3002] has 100, 3001, 3002

    assert(maxConcurrentOccupancy({0, 5, 10, 35}, {20, 20, 20, 10}) == 3);

    // Phase 5 tests: Multi-Source Grid BFS
    auto dist = nearestZeroDistances({{0, 1, 1}, {1, 1, 1}, {1, 1, 0}});
    assert(dist[0][0] == 0 && dist[1][1] == 2 && dist[0][2] == 2);

    std::cout << "\n[PASS] All C04 std::queue assertions passed!\n";
}

int main() {
    demonstrateQueueBacking();
    runTracedExamples();
    runSelfTests();
    return 0;
}
