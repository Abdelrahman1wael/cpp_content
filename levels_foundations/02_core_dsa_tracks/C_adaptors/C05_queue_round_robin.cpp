// ============================================================================
// C05. std::queue — Round-Robin Scheduling, Weighted RR & Cyclic Elimination
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> C Adaptors
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <queue>, <string>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Round-Robin Time-Slicing & OS Scheduling Metrics
//     Phase 1: Basic Quantum Slicing & Execution Timeline
//     Phase 2: Turnaround Time, Waiting Time & Context-Switch Counting
//
//   LEVEL 2 — Arrival-Aware RR, Weighted RR, Josephus & Closed-Form Tricks
//     Phase 3: Arrival-Aware Preemptive Round-Robin (Correct Tie-Order!)
//     Phase 4: Weighted Round-Robin Load Balancer
//     Phase 5: Josephus Cyclic Elimination & Ticket-Queue O(N) Shortcut
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Round-Robin simulation : O(TotalWork / Quantum)
//   - Ticket-Queue shortcut  : O(N) time, O(1) space
//   - Josephus math check    : O(N) time, O(1) space
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

struct TaskReq {
    std::string name;
    int workLeft;
};

// ============================================================================
// LEVEL 1 — PHASE 1: BASIC QUANTUM SLICING & EXECUTION TIMELINE
// ============================================================================

struct SliceEvent {
    std::string name;
    int sliceUsed;
    int remainingAfter;
};

// [SIMPLE-1] Rotate tasks in fixed `quantum` slices until all finish.
std::vector<SliceEvent> runRoundRobinSlices(const std::vector<TaskReq>& tasks,
                                            int quantum) {
    assert(quantum > 0);
    std::queue<TaskReq> q;
    for (const auto& t : tasks) {
        if (t.workLeft > 0) q.push(t);
    }

    std::vector<SliceEvent> log;
    while (!q.empty()) {
        TaskReq cur = std::move(q.front());
        q.pop();
        int slice = std::min(quantum, cur.workLeft);
        cur.workLeft -= slice;
        log.push_back(SliceEvent{cur.name, slice, cur.workLeft});
        if (cur.workLeft > 0) {
            q.push(std::move(cur));
        }
    }
    return log;
}

// ============================================================================
// LEVEL 1 — PHASE 2: TURNAROUND, WAITING TIME & CONTEXT SWITCHES
// ============================================================================
// For a task arriving at `arrival = 0` with `burst = B` and finishing at `C`:
//   - Turnaround Time = `C - arrival` (total time from arrival to completion)
//   - Waiting Time    = `Turnaround - burst` (time spent sitting in ready queue)

struct RrSummary {
    std::vector<int> completion;
    std::vector<int> waiting;
    int contextSwitches = 0;
};

// [MEDIUM-1] Compute per-task completion, waiting time, and context switches.
RrSummary computeZeroArrivalMetrics(const std::vector<int>& bursts, int quantum) {
    assert(quantum > 0);
    struct Item {
        size_t id;
        int rem;
    };
    std::queue<Item> q;
    for (size_t i = 0; i < bursts.size(); ++i) {
        if (bursts[i] > 0) q.push({i, bursts[i]});
    }

    RrSummary res;
    res.completion.assign(bursts.size(), 0);
    res.waiting.assign(bursts.size(), 0);

    int clock = 0;
    size_t lastRan = bursts.size(); // Sentinel (no previous task)
    while (!q.empty()) {
        Item cur = q.front();
        q.pop();
        if (lastRan != bursts.size() && lastRan != cur.id) {
            ++res.contextSwitches;
        }
        lastRan = cur.id;

        int slice = std::min(quantum, cur.rem);
        clock += slice;
        cur.rem -= slice;
        if (cur.rem == 0) {
            res.completion[cur.id] = clock;
            res.waiting[cur.id] = clock - bursts[cur.id];
        } else {
            q.push(cur);
        }
    }
    return res;
}

// ============================================================================
// LEVEL 2 — PHASE 3: ARRIVAL-AWARE ROUND-ROBIN (CRITICAL TIE RULE!)
// ============================================================================
// Subtlety in real OS Round-Robin when tasks have distinct `arrival` times:
//   Suppose Task A runs `[0..4)` and still has remaining work at `t = 4`, AND
//   Task B arrives at `t = 4` (or earlier, e.g. `t = 2`).
//   Standard OS rule: Any tasks arriving AT OR BEFORE `t = 4` are enqueued
//   into the ready queue BEFORE Task A is re-enqueued at the back!
//   Also, if the ready queue becomes empty while future tasks haven't arrived
//   yet, fast-forward `clock` to the next task's `arrival` (idle jump).

struct ArrivalTask {
    size_t id;
    int arrival;
    int burst;
};

std::vector<int> scheduleWithArrivals(std::vector<ArrivalTask> tasks, int quantum) {
    assert(quantum > 0);
    std::sort(tasks.begin(), tasks.end(),
              [](const ArrivalTask& a, const ArrivalTask& b) {
                  if (a.arrival != b.arrival) return a.arrival < b.arrival;
                  return a.id < b.id;
              });

    std::vector<int> completion(tasks.size(), 0);
    std::vector<int> rem(tasks.size(), 0);
    for (size_t i = 0; i < tasks.size(); ++i) rem[i] = tasks[i].burst;

    std::queue<size_t> q;
    size_t nextIdx = 0;
    int clock = 0;

    while (nextIdx < tasks.size() || !q.empty()) {
        if (q.empty()) {
            clock = std::max(clock, tasks[nextIdx].arrival);
            while (nextIdx < tasks.size() && tasks[nextIdx].arrival <= clock) {
                q.push(nextIdx++);
            }
        }

        size_t idx = q.front();
        q.pop();
        int slice = std::min(quantum, rem[idx]);
        clock += slice;
        rem[idx] -= slice;

        // Enqueue all tasks that arrived <= `clock` BEFORE re-queueing `idx`!
        while (nextIdx < tasks.size() && tasks[nextIdx].arrival <= clock) {
            q.push(nextIdx++);
        }

        if (rem[idx] == 0) {
            completion[tasks[idx].id] = clock;
        } else {
            q.push(idx);
        }
    }
    return completion;
}

// ============================================================================
// LEVEL 2 — PHASE 4: WEIGHTED ROUND-ROBIN LOAD BALANCER (MEDIUM)
// ============================================================================
// Gives backend servers with higher `weight` proportionally more consecutive
// requests (or slices) before rotating to the back of the queue.

class WeightedRoundRobin {
public:
    void addServer(std::string name, int weight) {
        assert(weight > 0);
        q_.push({std::move(name), weight, weight});
    }

    std::string nextServer() {
        assert(!q_.empty());
        Slot& front = q_.front();
        std::string chosen = front.name;
        --front.remainingQuota;
        if (front.remainingQuota == 0) {
            front.remainingQuota = front.weight;
            Slot rotated = std::move(front);
            q_.pop();
            q_.push(std::move(rotated));
        }
        return chosen;
    }

private:
    struct Slot {
        std::string name;
        int weight;
        int remainingQuota;
    };
    std::queue<Slot> q_;
};

// ============================================================================
// LEVEL 2 — PHASE 5: JOSEPHUS ELIMINATION & TICKET-QUEUE O(N) SHORTCUT
// ============================================================================

// [MEDIUM-2] Josephus Problem via `std::queue` in O(N * K) time:
// `n` players labeled `1..n` sit in a circle; every `k`-th player is eliminated.
int josephusWinnerQueue(int n, int k) {
    assert(n >= 1 && k >= 1);
    std::queue<int> q;
    for (int i = 1; i <= n; ++i) q.push(i);

    while (q.size() > 1) {
        for (int step = 1; step < k; ++step) {
            q.push(q.front());
            q.pop();
        }
        q.pop(); // Eliminate k-th player
    }
    return q.front();
}

// [HARD-1] Josephus O(N) time, O(1) space recurrence verification:
//   f(1, k) = 0;  f(i, k) = (f(i - 1, k) + k) % i;  (1-based = f(n, k) + 1)
int josephusWinnerMath(int n, int k) {
    int ans = 0;
    for (int i = 2; i <= n; ++i) {
        ans = (ans + k) % i;
    }
    return ans + 1;
}

// [HARD-2] Time Needed to Buy Tickets (LeetCode 2073) — Queue vs O(N) Math:
// People in a queue want `tickets[i]` tickets (1 ticket per turn, then go to back).
// How many seconds until person `k` finishes?
//   - Anyone `i <= k` buys at most `min(tickets[i], tickets[k])` tickets before `k` finishes.
//   - Anyone `i > k` buys at most `min(tickets[i], tickets[k] - 1)` tickets before `k` finishes!
// Total time in O(N) time and O(1) space — no queue simulation needed!
int timeToFinishAtIndex(const std::vector<int>& tickets, size_t k) {
    assert(k < tickets.size());
    int total = 0;
    for (size_t i = 0; i < tickets.size(); ++i) {
        int cap = (i <= k) ? tickets[k] : (tickets[k] - 1);
        total += std::min(tickets[i], cap);
    }
    return total;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced Round-Robin Slices (quantum=10) ===\n";
    // Maya(25), Ali(10):
    //   1. Maya runs 10m -> left 15m (re-queued)
    //   2. Ali  runs 10m -> left  0m (done!)
    //   3. Maya runs 10m -> left  5m (re-queued)
    //   4. Maya runs  5m -> left  0m (done!)
    auto log = runRoundRobinSlices({{"Maya", 25}, {"Ali", 10}}, 10);
    for (const auto& ev : log) {
        std::cout << "  " << ev.name << " ran " << ev.sliceUsed
                  << "m (left: " << ev.remainingAfter << "m)\n";
    }

    std::cout << "\n=== Phase 6B: Traced Josephus (n=5, k=2) ===\n";
    // Circle [1, 2, 3, 4, 5], k=2:
    //   Eliminate 2 -> [3, 4, 5, 1]
    //   Eliminate 4 -> [5, 1, 3]
    //   Eliminate 1 -> [3, 5]
    //   Eliminate 5 -> Winner: 3!
    std::cout << "  Winner (queue vs math): " << josephusWinnerQueue(5, 2)
              << " vs " << josephusWinnerMath(5, 2) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    auto log = runRoundRobinSlices({{"Maya", 25}, {"Ali", 10}}, 10);
    assert(log.size() == 4 && log.back().name == "Maya" && log.back().remainingAfter == 0);

    auto m = computeZeroArrivalMetrics({10, 5, 8}, 4);
    assert((m.completion == std::vector<int>{23, 13, 21}));
    assert((m.waiting == std::vector<int>{13, 8, 13}));
    assert(m.contextSwitches == 5);

    // Phase 3 tests: arrival-aware RR
    auto comp = scheduleWithArrivals({{0, 0, 5}, {1, 2, 3}, {2, 10, 2}}, 3);
    assert((comp == std::vector<int>{8, 6, 12}));

    // Phase 4 tests: WeightedRoundRobin
    WeightedRoundRobin wrr;
    wrr.addServer("S1", 2);
    wrr.addServer("S2", 1);
    assert(wrr.nextServer() == "S1");
    assert(wrr.nextServer() == "S1");
    assert(wrr.nextServer() == "S2");
    assert(wrr.nextServer() == "S1");

    // Phase 5 tests: Josephus & Ticket shortcut
    for (int n = 1; n <= 10; ++n) {
        for (int k = 1; k <= 4; ++k) {
            assert(josephusWinnerQueue(n, k) == josephusWinnerMath(n, k));
        }
    }
    assert(timeToFinishAtIndex({2, 3, 2}, 2) == 6);
    assert(timeToFinishAtIndex({5, 1, 1, 1}, 0) == 8);

    std::cout << "\n[PASS] All C05 round-robin & cyclic queue assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
