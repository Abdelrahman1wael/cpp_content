// ============================================================================
// A06. std::vector — Filtering, Erasure, In-Place Compaction & Memory Safety
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Foundations & Core Mechanics
//     Phase 1: Contiguous Memory, size() vs capacity(), and Reallocation
//     Phase 2: The Iterator Invalidation Trap (Why naive loop-erase fails)
//     Phase 3: The Erase-Remove Idiom (std::remove / std::remove_if + erase)
//
//   LEVEL 2 — Applied Patterns, Performance & Real-World Services
//     Phase 4: O(1) Swap-and-Pop (Unordered) vs Two-Pointer Compaction vs Partition
//     Phase 5: Generic Task & Inventory Filtering Engine (Multi-Criteria Service)
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Erase-Remove / Two-Pointer Compaction : O(N) time, O(1) extra space
//   - Swap-and-Pop (single unordered erase) : O(1) time, O(1) extra space
//   - Naive erase inside a loop             : O(N^2) time (and bug-prone!)
// ============================================================================

#include <algorithm>   // std::remove, std::remove_if, std::stable_partition, std::unique, std::binary_search
#include <cassert>     // assert() for self-verifying tests
#include <iostream>    // std::cout
#include <string>      // std::string
#include <unordered_set> // std::unordered_set for O(N) order-preserving deduplication
#include <utility>     // std::swap, std::move
#include <vector>      // std::vector

// ============================================================================
// LEVEL 1 — FOUNDATIONS & CORE MECHANICS
// ============================================================================

// ----------------------------------------------------------------------------
// PHASE 1: Contiguous Memory, size() vs capacity(), and Erasure Cost
// ----------------------------------------------------------------------------
// A std::vector<T> stores all elements in a single contiguous heap block:
//
//   Index:     [  0  ][  1  ][  2  ][  3  ][  4  ][  _  ][  _  ]
//   Element:   [ 10  ][ 20  ][ 30  ][ 40  ][ 50  ]  <-- uninitialized spare
//              |<----------- size() = 5 --------->|
//              |<---------------- capacity() = 7 ---------------->|
//
// Key Rules:
//   1. vector::erase(pos) destroys the element at `pos` and shifts EVERY
//      element to its right left by 1 position.
//      -> Erasing from the front or middle costs O(N) moves.
//      -> Erasing from the back (pop_back) costs O(1).
//   2. vector::erase() NEVER shrinks capacity(); memory stays reserved so
//      future push_back() calls remain fast. (Use shrink_to_fit() if needed.)
// ----------------------------------------------------------------------------

void demonstrateSizeVsCapacity() {
    std::cout << "\n--- [Level 1 | Phase 1] size() vs capacity() ---\n";
    std::vector<int> nums = {10, 20, 30, 40, 50};
    std::cout << "Initial -> size: " << nums.size()
              << ", capacity: " << nums.capacity() << "\n";

    // Erase index 1 (value 20): elements {30, 40, 50} shift left by 1.
    nums.erase(nums.begin() + 1);
    std::cout << "After erasing index 1 -> size: " << nums.size()
              << ", capacity: " << nums.capacity() << " (capacity unchanged!)\n";

    std::cout << "Elements now: ";
    for (int x : nums) std::cout << x << " ";
    std::cout << "\n";
}

// ----------------------------------------------------------------------------
// PHASE 2: The Iterator Invalidation Trap (And How to Fix Loop-Erase)
// ----------------------------------------------------------------------------
// WHY NAIVE LOOP ERASURE IS A CLASSIC C++ BUG:
//
// Suppose we write:
//   for (auto it = v.begin(); it != v.end(); ++it) {
//       if (*it % 2 == 0) v.erase(it); // BUG! `it` is invalidated AND ++it skips!
//   }
//
// Trace of the bug on v = {2, 4, 5}:
//   1. it points to index 0 (value 2).
//   2. v.erase(it) shifts {4, 5} left -> v becomes {4, 5}.
//   3. Now index 0 holds 4! Meanwhile `it` was invalidated by erase().
//   4. Even if `it` weren't undefined behavior, `++it` advances to index 1 (5),
//      COMPLETELY SKIPPING 4!
//
// Safe Pattern if you MUST erase inside a loop:
//   `it = v.erase(it);` returns a valid iterator to the element AFTER the erased one.
//   Only increment `it` in the `else` branch! (Still O(N^2) worst case.)
// ----------------------------------------------------------------------------

void eraseEvensSafeLoop(std::vector<int>& v) {
    for (auto it = v.begin(); it != v.end(); /* manual increment below */) {
        if (*it % 2 == 0) {
            // erase() returns the next valid iterator after the shifted elements.
            it = v.erase(it);
        } else {
            ++it;
        }
    }
}

void demonstrateSafeLoopErase() {
    std::cout << "\n--- [Level 1 | Phase 2] Safe Loop-Erase (O(N^2)) ---\n";
    std::vector<int> v = {2, 4, 5, 6, 7, 8};
    eraseEvensSafeLoop(v);
    std::cout << "Odd elements remaining: ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";
}

// ----------------------------------------------------------------------------
// PHASE 3: The Erase-Remove Idiom (O(N) Time, O(1) Space)
// ----------------------------------------------------------------------------
// Why is Erase-Remove so much faster than erasing in a loop?
// Because it separates COMPACTION from TRUNCATION:
//
//   Step 1: std::remove_if(begin, end, pred)
//     - Scans left-to-right with two pointers (read & write).
//     - Does NOT change vector::size()!
//     - Moves all KEPT elements to the front, preserving their relative order.
//     - Returns `newEnd`, an iterator marking the end of the kept elements.
//     - Elements in [newEnd, end) are left in a valid-but-unspecified state.
//
//   Step 2: vec.erase(newEnd, vec.end())
//     - Truncates the tail in a SINGLE O(1) / O(K) range-erase call!
//
// Note: In C++20, `std::erase_if(vec, pred)` combines both steps into one call.
//       In C++17, the two-step `vec.erase(std::remove_if(...), vec.end())` is
//       the universal standard idiom.
// ----------------------------------------------------------------------------

struct TaskItem {
    int id;
    std::string title;
    int priority;   // 1 (low) .. 5 (high)
    bool active;    // false = archived / completed
};

void removeInactiveTasksIdiom(std::vector<TaskItem>& tasks) {
    auto newEnd = std::remove_if(tasks.begin(), tasks.end(),
                                 [](const TaskItem& t) { return !t.active; });
    tasks.erase(newEnd, tasks.end());
}

void demonstrateEraseRemoveIdiom() {
    std::cout << "\n--- [Level 1 | Phase 3] Erase-Remove Idiom (O(N)) ---\n";
    std::vector<TaskItem> tasks = {
        {1, "Build Parser",   4, true},
        {2, "Old Prototype",  1, false},
        {3, "Write Tests",    5, true},
        {4, "Deprecated Log", 2, false},
        {5, "Deploy Docs",    3, true}
    };

    removeInactiveTasksIdiom(tasks);
    std::cout << "Active tasks after erase-remove:\n";
    for (const auto& t : tasks) {
        std::cout << "  #" << t.id << " " << t.title << " (P" << t.priority << ")\n";
    }
}

// ============================================================================
// LEVEL 2 — APPLIED PATTERNS, PERFORMANCE & REAL-WORLD SERVICES
// ============================================================================

// ----------------------------------------------------------------------------
// PHASE 4: Advanced Filtering Patterns
//   Pattern 4A: O(1) Swap-and-Pop (when relative order does NOT matter)
//   Pattern 4B: Manual Two-Pointer Compaction (understanding remove_if internals)
//   Pattern 4C: Non-Destructive Partitioning (keep rejected items for archiving!)
// ----------------------------------------------------------------------------

// Pattern 4A: Swap-and-Pop — O(1) single-element removal (unordered)
// Instead of shifting N elements left, swap target with back() and pop_back().
template <typename T>
bool swapAndPopAt(std::vector<T>& v, size_t index) {
    if (index >= v.size()) return false;
    if (index + 1 != v.size()) {
        v[index] = std::move(v.back());
    }
    v.pop_back();
    return true;
}

// Pattern 4B: Manual Two-Pointer Compaction (exact mechanics of std::remove_if)
// Keeps elements that satisfy `keepCondition` and returns the count kept.
size_t compactMinPriority(std::vector<TaskItem>& tasks, int minPriority) {
    size_t writeIdx = 0;
    for (size_t readIdx = 0; readIdx < tasks.size(); ++readIdx) {
        if (tasks[readIdx].priority >= minPriority) {
            if (writeIdx != readIdx) {
                tasks[writeIdx] = std::move(tasks[readIdx]);
            }
            ++writeIdx;
        }
    }
    tasks.erase(tasks.begin() + static_cast<std::ptrdiff_t>(writeIdx), tasks.end());
    return writeIdx;
}

// Pattern 4C: Non-Destructive Archive Split using std::stable_partition
// Moves active items to [begin, split) and inactive items to [split, end),
// preserving order in BOTH groups so inactive items can be archived before erasing.
std::vector<TaskItem> archiveAndRemoveInactive(std::vector<TaskItem>& tasks) {
    auto split = std::stable_partition(tasks.begin(), tasks.end(),
                                       [](const TaskItem& t) { return t.active; });
    std::vector<TaskItem> archived(std::make_move_iterator(split),
                                   std::make_move_iterator(tasks.end()));
    tasks.erase(split, tasks.end());
    return archived;
}

// ----------------------------------------------------------------------------
// PHASE 5: Generic Task & Inventory Filtering Service
// ----------------------------------------------------------------------------
// Combines multiple filtering operations cleanly into a reusable service class:
//   - Deduplicate by ID (sort + std::unique + erase)
//   - Filter by minimum priority
//   - Extract & archive inactive items
//   - Batch-remove a set of specific IDs
// ----------------------------------------------------------------------------

class TaskListService {
private:
    std::vector<TaskItem> items;

public:
    void add(TaskItem item) { items.push_back(std::move(item)); }

    // Deduplicate tasks with identical IDs (keeps the first occurrence)
    size_t deduplicateById() {
        std::stable_sort(items.begin(), items.end(),
                         [](const TaskItem& a, const TaskItem& b) {
                             return a.id < b.id;
                         });
        auto newEnd = std::unique(items.begin(), items.end(),
                                  [](const TaskItem& a, const TaskItem& b) {
                                      return a.id == b.id;
                                  });
        size_t removed = static_cast<size_t>(items.end() - newEnd);
        items.erase(newEnd, items.end());
        return removed;
    }

    // Remove all tasks whose ID appears in `idsToRemove` (sorted or unsorted)
    size_t removeByIds(const std::vector<int>& idsToRemove) {
        size_t before = items.size();
        auto newEnd = std::remove_if(items.begin(), items.end(),
                                     [&idsToRemove](const TaskItem& t) {
                                         return std::find(idsToRemove.begin(),
                                                          idsToRemove.end(),
                                                          t.id) != idsToRemove.end();
                                     });
        items.erase(newEnd, items.end());
        return before - items.size();
    }

    std::vector<TaskItem> archiveInactive() {
        return archiveAndRemoveInactive(items);
    }

    // Remove tasks whose IDs are in a sorted lookup list using O(log M) binary search
    // Total complexity: O(N log M) instead of O(N * M) linear scans.
    size_t removeBySortedIds(const std::vector<int>& sortedIdsToRemove) {
        size_t before = items.size();
        auto newEnd = std::remove_if(
            items.begin(), items.end(),
            [&sortedIdsToRemove](const TaskItem& t) {
                return std::binary_search(sortedIdsToRemove.begin(),
                                          sortedIdsToRemove.end(), t.id);
            });
        items.erase(newEnd, items.end());
        return before - items.size();
    }

    const std::vector<TaskItem>& all() const { return items; }
};

// Pattern 5B: Order-Preserving Deduplication in O(N) Average Time
// Unlike `std::sort + std::unique` (which reorders elements by key), pairing
// `std::remove_if` with `std::unordered_set` keeps the FIRST occurrence of
// each value in its original relative order!
// Note: `seen.insert(x).second` is `true` only the first time `x` is seen.
size_t deduplicatePreserveOrder(std::vector<int>& v) {
    std::unordered_set<int> seen;
    seen.reserve(v.size());
    size_t before = v.size();
    auto newEnd = std::remove_if(v.begin(), v.end(), [&seen](int x) {
        return !seen.insert(x).second; // Remove if already in `seen`
    });
    v.erase(newEnd, v.end());
    return before - v.size();
}

// Pattern 5C: Releasing Excess Capacity After Bulk Erasure
// `erase()` and `clear()` reduce `size()` but keep `capacity()` intact.
// When a temporary spike shrinks from 100,000 elements to 50, call
// `shrinkCapacityExact(v)` to return unused heap memory to the allocator.
template <typename T>
void shrinkCapacityExact(std::vector<T>& v) {
    std::vector<T>(v).swap(v);
}

// Pattern 5D: Erase-Adjacent Duplicates (Consecutive Run Compression)
// Compresses consecutive equal values (e.g. {1, 1, 2, 2, 2, 1} -> {1, 2, 1})
// using `std::unique` + `erase` in O(N) time, O(1) space.
void compressConsecutiveRuns(std::vector<int>& v) {
    v.erase(std::unique(v.begin(), v.end()), v.end());
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Let's trace `std::remove_if` + `erase` on a 5-element vector step by step!
//
// Initial vector `v` (size = 5):
//   Index:   0     1     2     3     4
//   Value: [10]  [ 3]  [25]  [ 7]  [40]
//   Goal:  Remove all elements < 10  (so remove 3 and 7; keep 10, 25, 40).
//
// Two internal pointers inside std::remove_if:
//   - `read`  scans every element from 0 to 4.
//   - `write` tracks where the NEXT kept element should be placed.
//
// ----------------------------------------------------------------------------
// STEP-BY-STEP TRACE:
// ----------------------------------------------------------------------------
//   Start: write = 0, read = 0
//
//   Iteration 1 (read = 0, v[0] = 10):
//     - Predicate (10 < 10) is FALSE -> KEEP 10.
//     - write == read (0 == 0), no move needed. Advance write -> 1, read -> 1.
//     - State: [10, 3, 25, 7, 40]   (write = 1)
//
//   Iteration 2 (read = 1, v[1] = 3):
//     - Predicate (3 < 10) is TRUE -> REMOVE 3.
//     - Do NOT advance write! Advance read -> 2.
//     - State: [10, 3, 25, 7, 40]   (write = 1)
//
//   Iteration 3 (read = 2, v[2] = 25):
//     - Predicate (25 < 10) is FALSE -> KEEP 25.
//     - Move v[2] into v[write] (v[1] = 25). Advance write -> 2, read -> 3.
//     - State: [10, 25, 25, 7, 40]  (write = 2)
//                    ^-- moved here; old v[2] is now leftover tail
//
//   Iteration 4 (read = 3, v[3] = 7):
//     - Predicate (7 < 10) is TRUE -> REMOVE 7.
//     - Do NOT advance write! Advance read -> 4.
//     - State: [10, 25, 25, 7, 40]  (write = 2)
//
//   Iteration 5 (read = 4, v[4] = 40):
//     - Predicate (40 < 10) is FALSE -> KEEP 40.
//     - Move v[4] into v[write] (v[2] = 40). Advance write -> 3, read -> 5 (end).
//     - State: [10, 25, 40, 7, 40]  (write = 3)
//                        ^-- moved here
//
//   std::remove_if finishes and returns `newEnd = v.begin() + 3`.
//   Notice v.size() is STILL 5! The tail [7, 40] at indices 3..4 is garbage.
//
//   Final Step: v.erase(v.begin() + 3, v.end())
//     - Destroys elements at indices 3 and 4, sets v.size() = 3.
//     - Final vector: [10, 25, 40]  (Order preserved, O(N) total work!)
// ----------------------------------------------------------------------------
//
// Now let's trace `swapAndPopAt(v, 1)` on [10, 25, 40]:
//   - Index 1 is 25.
//   - Copy/move back() (40) into index 1 -> [10, 40, 40].
//   - pop_back() -> [10, 40].
//   - O(1) time, but order changed if there were more elements after index 1.
// ============================================================================

void runTracedExampleAndTests() {
    std::cout << "\n--- [Level 2 | Phase 6] Traced Example & Assertions ---\n";

    // 1. Exact traced example: [10, 3, 25, 7, 40] -> remove < 10 -> [10, 25, 40]
    std::vector<int> traced = {10, 3, 25, 7, 40};
    traced.erase(std::remove_if(traced.begin(), traced.end(),
                                [](int x) { return x < 10; }),
                 traced.end());
    assert((traced == std::vector<int>{10, 25, 40}));

    // 2. Safe loop erase on all-even edge case
    std::vector<int> allEvens = {2, 4, 6, 8};
    eraseEvensSafeLoop(allEvens);
    assert(allEvens.empty());

    // 3. Swap-and-pop O(1) test
    std::vector<int> unordered = {10, 25, 40};
    assert(swapAndPopAt(unordered, 1) == true);
    assert((unordered == std::vector<int>{10, 40}));
    assert(swapAndPopAt(unordered, 99) == false); // Out-of-bounds guard

    // 4. Manual two-pointer compaction test
    std::vector<TaskItem> items = {
        {1, "Low",  1, true},
        {2, "High", 5, true},
        {3, "Med",  3, true}
    };
    size_t kept = compactMinPriority(items, 3);
    assert(kept == 2);
    assert(items[0].id == 2 && items[1].id == 3);

    // 5. TaskListService full workflow test
    TaskListService svc;
    svc.add({10, "Alpha",   4, true});
    svc.add({10, "AlphaDup",4, true});
    svc.add({20, "Beta",    2, false});
    svc.add({30, "Gamma",   5, true});

    assert(svc.deduplicateById() == 1);
    auto archived = svc.archiveInactive();
    assert(archived.size() == 1 && archived[0].id == 20);
    assert(svc.removeByIds({10}) == 1);
    assert(svc.all().size() == 1 && svc.all()[0].id == 30);

    svc.add({40, "Delta", 3, true});
    svc.add({50, "Epsilon", 4, true});
    assert(svc.removeBySortedIds({30, 50}) == 2);
    assert(svc.all().size() == 1 && svc.all()[0].id == 40);

    // 6. Order-preserving deduplication & consecutive run compression
    std::vector<int> ordered = {30, 10, 30, 20, 10, 40};
    assert(deduplicatePreserveOrder(ordered) == 2);
    assert((ordered == std::vector<int>{30, 10, 20, 40}));

    std::vector<int> runs = {1, 1, 2, 2, 2, 1, 3, 3};
    compressConsecutiveRuns(runs);
    assert((runs == std::vector<int>{1, 2, 1, 3}));

    // 7. Capacity shrink after bulk erase
    std::vector<int> big(200, 1);
    big.erase(big.begin() + 5, big.end());
    assert(big.capacity() >= 200);
    shrinkCapacityExact(big);
    assert(big.size() == 5 && big.capacity() == 5);

    std::cout << "All traced assertions passed!\n";
}

int main() {
    std::cout << "====================================================\n";
    std::cout << " A06: std::vector Filtering & Erasure (2 Levels)\n";
    std::cout << "====================================================\n";

    // Level 1
    demonstrateSizeVsCapacity();
    demonstrateSafeLoopErase();
    demonstrateEraseRemoveIdiom();

    // Level 2
    runTracedExampleAndTests();
    return 0;
}
