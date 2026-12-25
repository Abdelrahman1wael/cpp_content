// ============================================================================
// B05. std::multimap — One-to-Many Ordered Dictionary, equal_range & Dispatch
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> B Associative
// Standard: C++17 (<cassert>, <cstddef>, <functional>, <iostream>, <map>, <set>, <string>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Multimap Mechanics, Missing operator[] & equal_range
//     Phase 1: Why operator[] / at() Do Not Exist & Equivalent-Key Ordering
//     Phase 2: equal_range(k) Structured Bindings & Multi-Value Extraction
//
//   LEVEL 2 — Selective Erasure, Inverted Index, Dispatcher & Trade-offs
//     Phase 3: Selective (key, value) Erasure vs erase(key) & Deduplication
//     Phase 4: Inverted Index & Key-Range Queries [loKey .. hiKey]
//     Phase 5: PriorityJobDispatcher & multimap vs map<K, vector<V>>
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - emplace / insert / lower_bound / upper_bound : O(log N)
//   - equal_range(k)                               : O(log N) to locate, O(K) to iterate
//   - eraseSingleValueForKey(k, v)                 : O(log N + K)
// ============================================================================

#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: WHY NO OPERATOR[] & EQUIVALENT-KEY ORDERING
// ============================================================================
// `std::multimap<Key, Value>` is a Red-Black Tree where multiple entries may
// share the exact same `Key`:
//   1. NO `operator[]` and NO `.at()`: because `mm[key]` is ambiguous when `key`
//      has 0, 1, or 5 associated values!
//   2. `mm.emplace(key, val)` and `mm.insert({key, val})` ALWAYS insert a new
//      node and return an `iterator` (never `pair<iterator, bool>`).
//   3. C++11+ Equivalence Order Guarantee:
//      Newly inserted elements with an existing key are placed at the UPPER
//      BOUND of that key's equivalence group — meaning equivalent keys preserve
//      their insertion order (FIFO)!

void demonstrateMultimapBasics() {
    std::cout << "=== Phase 1: std::multimap Insertion & FIFO Tie-Order ===\n";
    std::multimap<int, std::string> mm;
    mm.emplace(101, "Alpha");
    mm.emplace(102, "Beta");
    mm.emplace(101, "Gamma"); // Placed AFTER "Alpha" within key 101!

    std::cout << "  All entries (sorted by key, insertion-ordered on ties):\n";
    for (const auto& [k, v] : mm) {
        std::cout << "    " << k << " -> " << v << "\n";
    }
}

// ============================================================================
// LEVEL 1 — PHASE 2: EQUAL_RANGE & MULTI-VALUE EXTRACTION
// ============================================================================

// [SIMPLE-1] Extract all values associated with `key` in O(log N + K) time.
std::vector<std::string> getValuesForKey(const std::multimap<int, std::string>& mm,
                                         int key) {
    std::vector<std::string> out;
    auto [beginIt, endIt] = mm.equal_range(key); // {lower_bound, upper_bound}
    for (auto it = beginIt; it != endIt; ++it) {
        out.push_back(it->second);
    }
    return out;
}

// [SIMPLE-2] Count distinct keys in a multimap in O(N) total time:
// Jumps directly from one key group to the next using `upper_bound(it->first)`.
size_t countDistinctKeys(const std::multimap<int, std::string>& mm) {
    size_t distinct = 0;
    for (auto it = mm.begin(); it != mm.end(); it = mm.upper_bound(it->first)) {
        ++distinct;
    }
    return distinct;
}

// ============================================================================
// LEVEL 2 — PHASE 3: SELECTIVE ERASURE & VALUE DEDUPLICATION
// ============================================================================
// CRITICAL PITFALL:
//   `mm.erase(101)` deletes EVERY entry with key 101!
//   To delete only ONE specific `(key, value)` pair, iterate `equal_range(key)`
//   and call `mm.erase(it)` on the matching node.

// [MEDIUM-1] Erase the first occurrence of `(key, targetValue)` only.
bool eraseSingleValueForKey(std::multimap<int, std::string>& mm,
                            int key, const std::string& targetValue) {
    auto [beginIt, endIt] = mm.equal_range(key);
    for (auto it = beginIt; it != endIt; ++it) {
        if (it->second == targetValue) {
            mm.erase(it);
            return true;
        }
    }
    return false;
}

// [MEDIUM-2] Erase ALL occurrences of `(key, targetValue)` safely in a loop.
size_t eraseAllMatchingValueForKey(std::multimap<int, std::string>& mm,
                                   int key, const std::string& targetValue) {
    auto [it, endIt] = mm.equal_range(key);
    size_t removed = 0;
    while (it != endIt) {
        if (it->second == targetValue) {
            it = mm.erase(it);
            ++removed;
        } else {
            ++it;
        }
    }
    return removed;
}

// [MEDIUM-3] Deduplicate identical `(key, value)` pairs across the multimap
// while keeping relative order of distinct values per key.
size_t deduplicateMultimap(std::multimap<int, std::string>& mm) {
    size_t removed = 0;
    for (auto it = mm.begin(); it != mm.end();) {
        const int currentKey = it->first;
        auto groupEnd = mm.upper_bound(currentKey);
        std::set<std::string> seen;
        while (it != groupEnd) {
            if (!seen.insert(it->second).second) {
                it = mm.erase(it);
                ++removed;
            } else {
                ++it;
            }
        }
    }
    return removed;
}

// ============================================================================
// LEVEL 2 — PHASE 4: INVERTED INDEX & KEY-RANGE QUERIES
// ============================================================================

// [MEDIUM-4] Inverted Index: given `(docId, list of tags)`, build a multimap
// mapping `tag -> docId` in sorted tag order.
std::multimap<std::string, int> buildInvertedIndex(
    const std::vector<std::pair<int, std::vector<std::string>>>& docs) {
    std::multimap<std::string, int> index;
    for (const auto& [docId, tags] : docs) {
        for (const auto& tag : tags) {
            index.emplace(tag, docId);
        }
    }
    return index;
}

// [HARD-1] Collect all `(key, value)` entries with `loKey <= key <= hiKey`
// in O(log N + K) time using `lower_bound(loKey)` and `upper_bound(hiKey)`.
std::vector<std::pair<int, std::string>> collectInKeyRange(
    const std::multimap<int, std::string>& mm, int loKey, int hiKey) {
    std::vector<std::pair<int, std::string>> out;
    if (loKey > hiKey) return out;

    auto first = mm.lower_bound(loKey);
    auto last = mm.upper_bound(hiKey);
    for (auto it = first; it != last; ++it) {
        out.emplace_back(it->first, it->second);
    }
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 5: PRIORITY DISPATCHER & ARCHITECTURE TRADE-OFFS
// ============================================================================
// WHEN TO USE `std::multimap<K, V>` vs `std::map<K, std::vector<V>>`:
//   - `std::multimap<K, V>`:
//       + O(log N) removal of individual entries via iterator without shifting.
//       + Works naturally with range queries across keys (`lower_bound`/`upper_bound`).
//       - Higher memory overhead (1 Red-Black Tree node per value!).
//   - `std::map<K, std::vector<V>>`:
//       + Much better cache locality when reading all values for one key.
//       + Lower memory overhead when each key has many values.
//       - Deleting a value from the middle of `vector<V>` shifts O(K) elements.

// [HARD-2] PriorityJobDispatcher using `std::multimap<int, std::string, std::greater<int>>`:
// Higher integer priority comes first; equal priorities are dispatched FIFO!
class PriorityJobDispatcher {
public:
    void submit(int priority, std::string jobName) {
        queue_.emplace(priority, std::move(jobName));
    }

    bool dispatchNext(int& outPriority, std::string& outJob) {
        if (queue_.empty()) return false;
        auto it = queue_.begin(); // Highest priority, earliest submitted
        outPriority = it->first;
        outJob = std::move(it->second);
        queue_.erase(it);
        return true;
    }

    size_t cancelPriorityLevel(int priority) {
        return queue_.erase(priority); // Cancels all jobs at `priority` in O(log N + K)
    }

    bool empty() const { return queue_.empty(); }
    size_t size() const { return queue_.size(); }

private:
    std::multimap<int, std::string, std::greater<int>> queue_;
};

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== Phase 6A: Traced Selective Erasure ===\n";
    // Start: {101:"Maze", 101:"Memory", 101:"Maze", 102:"Connect4"}
    //   eraseSingleValueForKey(mm, 101, "Maze"):
    //     equal_range(101) spans ["Maze", "Memory", "Maze"].
    //     Matches first "Maze" -> erases it and returns true immediately!
    //     Remaining for 101: ["Memory", "Maze"].
    std::multimap<int, std::string> plan;
    plan.emplace(101, "Maze");
    plan.emplace(101, "Memory");
    plan.emplace(101, "Maze");
    plan.emplace(102, "Connect4");

    eraseSingleValueForKey(plan, 101, "Maze");
    auto rem = getValuesForKey(plan, 101);
    std::cout << "  Remaining for 101: ";
    for (const auto& s : rem) std::cout << "'" << s << "' ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced PriorityJobDispatcher ===\n";
    // Submit: (5, "A"), (9, "Urgent1"), (9, "Urgent2"), (5, "B")
    // Internal order (std::greater<int>, FIFO on ties):
    //   (9, "Urgent1"), (9, "Urgent2"), (5, "A"), (5, "B")
    PriorityJobDispatcher disp;
    disp.submit(5, "A");
    disp.submit(9, "Urgent1");
    disp.submit(9, "Urgent2");
    disp.submit(5, "B");

    int prio = 0;
    std::string job;
    while (disp.dispatchNext(prio, job)) {
        std::cout << "  Dispatched P" << prio << ": " << job << "\n";
    }
}

void runSelfTests() {
    // Phase 1 & 2 tests
    std::multimap<int, std::string> plan;
    plan.emplace(101, "Maze");
    plan.emplace(101, "Memory");
    plan.emplace(102, "Connect4");
    assert((getValuesForKey(plan, 101) == std::vector<std::string>{"Maze", "Memory"}));
    assert(getValuesForKey(plan, 999).empty());
    assert(countDistinctKeys(plan) == 2);

    // Phase 3 tests: selective erase & deduplication
    plan.emplace(101, "Maze");
    assert(eraseSingleValueForKey(plan, 101, "Memory"));
    assert((getValuesForKey(plan, 101) == std::vector<std::string>{"Maze", "Maze"}));
    assert(deduplicateMultimap(plan) == 1);
    assert((getValuesForKey(plan, 101) == std::vector<std::string>{"Maze"}));
    assert(eraseAllMatchingValueForKey(plan, 101, "Maze") == 1);
    assert(plan.count(101) == 0);

    // Phase 4 tests: inverted index & key-range query
    auto idx = buildInvertedIndex({
        {1, {"cpp", "stl"}},
        {2, {"stl", "trees"}},
        {3, {"cpp"}}
    });
    assert(idx.count("cpp") == 2 && idx.count("stl") == 2);

    std::multimap<int, std::string> rangeMap = {
        {10, "A"}, {20, "B"}, {20, "C"}, {35, "D"}, {50, "E"}
    };
    auto slice = collectInKeyRange(rangeMap, 20, 35);
    assert(slice.size() == 3 && slice[0].second == "B" && slice[2].second == "D");

    // Phase 5 tests: PriorityJobDispatcher
    PriorityJobDispatcher disp;
    disp.submit(3, "Low1");
    disp.submit(8, "High1");
    disp.submit(8, "High2");
    disp.submit(3, "Low2");
    int p = 0;
    std::string name;
    assert(disp.dispatchNext(p, name) && p == 8 && name == "High1");
    assert(disp.cancelPriorityLevel(3) == 2);
    assert(disp.dispatchNext(p, name) && p == 8 && name == "High2");
    assert(disp.empty());

    std::cout << "\n[PASS] All B05 std::multimap assertions passed!\n";
}

int main() {
    demonstrateMultimapBasics();
    runTracedExamples();
    runSelfTests();
    return 0;
}
