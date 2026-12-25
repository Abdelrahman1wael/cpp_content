// ============================================================================
// B09. std::unordered_multimap — O(1) One-to-Many Hash Map, Joins & Event Bus
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> B Associative
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <string>, <unordered_map>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Hash One-to-Many Mechanics & equal_range
//     Phase 1: Contiguous Equal-Key Buckets, Missing operator[] & reserve()
//     Phase 2: equal_range(k) Structured Bindings & O(1 + K) Key Extraction
//
//   LEVEL 2 — Selective Erasure, Relational Hash Join & Event Bus
//     Phase 3: Selective (key, value) Erasure Inside equal_range(k)
//     Phase 4: Relational Inner Hash Join (O(N + M) Average Time)
//     Phase 5: Event-Subscriber Bus & unordered_multimap vs unordered_map<K,vec>
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - emplace / erase(it)     : O(1) average
//   - equal_range(k)          : O(1) avg locate + O(K) iterate
//   - hashJoinByKey           : O(N + M + OutputSize) average
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: MECHANICS, MISSING OPERATOR[] & RESERVE()
// ============================================================================
// `std::unordered_multimap<Key, Value>` is a hash table allowing duplicate keys:
//   - Like `std::multimap`, it has NO `operator[]` and NO `.at()`.
//   - Like `std::unordered_multiset`, all entries with the same `Key` are
//     guaranteed to sit contiguously inside the same bucket!
//   - Unlike `std::multimap`, keys are NOT globally sorted across buckets.

void demonstrateUnorderedMultimapBasics() {
    std::cout << "=== Phase 1: std::unordered_multimap Basics ===\n";
    std::unordered_multimap<int, std::string> logs;
    logs.reserve(16);
    logs.emplace(101, "TicTacToe");
    logs.emplace(101, "Maze");
    logs.emplace(102, "PatternMatch");

    std::cout << "  Key 101 count=" << logs.count(101)
              << ", total entries=" << logs.size() << "\n";
}

// ============================================================================
// LEVEL 1 — PHASE 2: EQUAL_RANGE & O(1 + K) EXTRACTION
// ============================================================================

// [SIMPLE-1] Retrieve all values associated with `key` in O(1 + K) average time.
std::vector<std::string> getLogsForKey(
    const std::unordered_multimap<int, std::string>& logs, int key) {
    std::vector<std::string> out;
    auto [beginIt, endIt] = logs.equal_range(key);
    for (auto it = beginIt; it != endIt; ++it) {
        out.push_back(it->second);
    }
    return out;
}

// [SIMPLE-2] Count distinct keys in an `unordered_multimap` in O(N) total:
// Because equal keys are contiguous, we skip each key group in one inner loop.
size_t countDistinctKeys(const std::unordered_multimap<int, std::string>& logs) {
    size_t distinct = 0;
    for (auto it = logs.begin(); it != logs.end();) {
        const int key = it->first;
        ++distinct;
        while (it != logs.end() && it->first == key) {
            ++it;
        }
    }
    return distinct;
}

// ============================================================================
// LEVEL 2 — PHASE 3: SELECTIVE ERASURE INSIDE EQUAL_RANGE
// ============================================================================

// [MEDIUM-1] Erase the FIRST entry matching `(key, targetValue)` only.
bool eraseFirstEntry(std::unordered_multimap<int, std::string>& logs,
                     int key, const std::string& targetValue) {
    auto [beginIt, endIt] = logs.equal_range(key);
    for (auto it = beginIt; it != endIt; ++it) {
        if (it->second == targetValue) {
            logs.erase(it);
            return true;
        }
    }
    return false;
}

// [MEDIUM-2] Erase ALL entries matching `(key, targetValue)` safely.
// Note: in `unordered_multimap`, `erase(it)` never invalidates iterators to
// other elements (even in the same bucket) and returns the next iterator.
size_t eraseAllMatchingEntries(std::unordered_multimap<int, std::string>& logs,
                               int key, const std::string& targetValue) {
    auto [it, endIt] = logs.equal_range(key);
    size_t removed = 0;
    while (it != endIt) {
        if (it->second == targetValue) {
            it = logs.erase(it);
            ++removed;
        } else {
            ++it;
        }
    }
    return removed;
}

// ============================================================================
// LEVEL 2 — PHASE 4: RELATIONAL INNER HASH JOIN (O(N + M))
// ============================================================================
// Classic Database Execution Engine Pattern:
//   Given two tables:
//     - `users`:  (deptId, userName)
//     - `tasks`:  (deptId, taskName)
//   Compute the inner join `(deptId, userName, taskName)` for all pairs sharing
//   the same `deptId`!
//   Strategy:
//     1. Build an `unordered_multimap<int, std::string>` on the SMALLER table.
//     2. Stream the LARGER table, calling `equal_range(row.deptId)` in O(1) avg
//        and emitting every match!
//   Complexity: O(N + M + OutputSize) average time vs O(N * M) nested loop!

struct JoinedRow {
    int deptId;
    std::string userName;
    std::string taskName;

    bool operator==(const JoinedRow& o) const {
        return deptId == o.deptId &&
               userName == o.userName &&
               taskName == o.taskName;
    }
};

std::vector<JoinedRow> hashJoinByDept(
    const std::vector<std::pair<int, std::string>>& users,
    const std::vector<std::pair<int, std::string>>& tasks) {
    std::unordered_multimap<int, std::string> userIndex;
    userIndex.reserve(users.size());
    for (const auto& [deptId, name] : users) {
        userIndex.emplace(deptId, name);
    }

    std::vector<JoinedRow> joined;
    for (const auto& [deptId, task] : tasks) {
        auto [beginIt, endIt] = userIndex.equal_range(deptId);
        for (auto it = beginIt; it != endIt; ++it) {
            joined.push_back(JoinedRow{deptId, it->second, task});
        }
    }
    return joined;
}

// ============================================================================
// LEVEL 2 — PHASE 5: EVENT-SUBSCRIBER BUS & CONTAINER TRADE-OFFS
// ============================================================================
// `unordered_multimap<K, V>` vs `unordered_map<K, std::vector<V>>`:
//   - `unordered_multimap<K, V>`:
//       + O(1) single-entry erasure via iterator (no vector shift).
//       + Flat `(key, value)` view; ideal for relational hash joins.
//       - Higher memory overhead (1 hash node per `(key, value)` pair).
//   - `unordered_map<K, std::vector<V>>`:
//       + Contiguous cache-friendly `vector<V>` per key; far less heap overhead.
//       + Preserves deterministic insertion order per key.

// [HARD-1] Topic-based Event Subscriber Registry:
// Allows multiple subscribers per topic, O(1) publish lookup, and selective
// unsubscribe by `(topic, subscriberId)`.
class EventBus {
public:
    void subscribe(const std::string& topic, int subscriberId) {
        subs_.emplace(topic, subscriberId);
    }

    bool unsubscribe(const std::string& topic, int subscriberId) {
        auto [beginIt, endIt] = subs_.equal_range(topic);
        for (auto it = beginIt; it != endIt; ++it) {
            if (it->second == subscriberId) {
                subs_.erase(it);
                return true;
            }
        }
        return false;
    }

    std::vector<int> subscribersFor(const std::string& topic) const {
        std::vector<int> out;
        auto [beginIt, endIt] = subs_.equal_range(topic);
        for (auto it = beginIt; it != endIt; ++it) {
            out.push_back(it->second);
        }
        return out;
    }

    size_t subscriberCount(const std::string& topic) const {
        return subs_.count(topic);
    }

private:
    std::unordered_multimap<std::string, int> subs_;
};

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== Phase 6A: Traced Relational Hash Join ===\n";
    // Users: (10, "Alice"), (10, "Bob"), (20, "Clara")
    // Tasks: (10, "Deploy"), (30, "Orphan")
    // Trace:
    //   1. Build userIndex: 10->{"Alice", "Bob"}, 20->{"Clara"}
    //   2. Probe task (10, "Deploy"): equal_range(10) yields Alice & Bob ->
    //      emit (10, "Alice", "Deploy"), (10, "Bob", "Deploy")
    //   3. Probe task (30, "Orphan"): equal_range(30) is empty -> 0 rows!
    auto rows = hashJoinByDept(
        {{10, "Alice"}, {10, "Bob"}, {20, "Clara"}},
        {{10, "Deploy"}, {30, "Orphan"}}
    );
    for (const auto& r : rows) {
        std::cout << "  Dept " << r.deptId << ": " << r.userName
                  << " -> " << r.taskName << "\n";
    }
}

void runSelfTests() {
    // Phase 1 & 2 tests
    std::unordered_multimap<int, std::string> logs;
    logs.emplace(101, "TicTacToe");
    logs.emplace(101, "Maze");
    logs.emplace(101, "Maze");
    logs.emplace(102, "PatternMatch");
    assert(logs.count(101) == 3 && countDistinctKeys(logs) == 2);

    auto k101 = getLogsForKey(logs, 101);
    assert(k101.size() == 3);

    // Phase 3 tests: selective erase
    assert(eraseFirstEntry(logs, 101, "Maze"));
    assert(logs.count(101) == 2);
    assert(eraseAllMatchingEntries(logs, 101, "Maze") == 1);
    assert(logs.count(101) == 1);
    assert(!eraseFirstEntry(logs, 101, "Missing"));

    // Phase 4 tests: hashJoinByDept
    auto joined = hashJoinByDept(
        {{10, "Alice"}, {10, "Bob"}, {20, "Clara"}},
        {{10, "Deploy"}, {30, "Orphan"}}
    );
    assert(joined.size() == 2);

    // Phase 5 tests: EventBus
    EventBus bus;
    bus.subscribe("auth", 1);
    bus.subscribe("auth", 2);
    bus.subscribe("billing", 3);
    assert(bus.subscriberCount("auth") == 2);
    assert(bus.unsubscribe("auth", 1));
    assert(!bus.unsubscribe("auth", 1));
    assert((bus.subscribersFor("auth") == std::vector<int>{2}));

    std::cout << "\n[PASS] All B09 std::unordered_multimap assertions passed!\n";
}

int main() {
    demonstrateUnorderedMultimapBasics();
    runTracedExamples();
    runSelfTests();
    return 0;
}
