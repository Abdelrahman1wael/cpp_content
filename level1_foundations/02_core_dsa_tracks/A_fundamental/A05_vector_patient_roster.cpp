// ============================================================================
// A05. std::vector — Dynamic Growth, Reserve, Emplace & 2D Flattening
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> A Fundamental
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <numeric>, <string>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Geometric Growth, Capacity Management & Construction
//     Phase 1: size() vs capacity(), Geometric Growth, reserve() vs resize()
//     Phase 2: push_back vs emplace_back & noexcept Move Reallocation
//
//   LEVEL 2 — Memory Shrinking, Roster Queries & 2D Layout Patterns
//     Phase 3: clear(), shrink_to_fit(), Swap-Trick & std::vector<bool> Pitfall
//     Phase 4: Roster Queries (Filter, Partition, Stable Deduplicate, Top-K)
//     Phase 5: 2D Matrices — vector<vector<T>> vs Flat 1D Contiguous Grid
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - push_back / emplace_back : O(1) amortized (O(N) on rare reallocations)
//   - reserve(N)               : Eliminates all intermediate reallocations!
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

struct Member {
    int id;
    std::string name;
    int score;

    Member(int i, std::string n, int s)
        : id(i), name(std::move(n)), score(s) {}
};

// ============================================================================
// LEVEL 1 — PHASE 1: SIZE VS CAPACITY, RESERVE VS RESIZE & GROWTH
// ============================================================================
// `std::vector<T>` manages three pointers internally (typically 24 bytes):
//   [ begin_ ] -> start of heap buffer
//   [ end_   ] -> one past the last constructed element (`size = end_ - begin_`)
//   [ cap_   ] -> end of allocated raw storage (`capacity = cap_ - begin_`)
//
// CRITICAL DISTINCTION:
//   - `v.reserve(N)`: allocates raw memory for at least `N` elements, WITHOUT
//     constructing objects (`size()` stays unchanged). Prevents reallocations.
//   - `v.resize(N)` : actually constructs/destroys elements so `size() == N`.
//     A common bug is calling `v.resize(N)` and then `v.push_back(x)`, which
//     appends AFTER `N` default-initialized zeros!

// [SIMPLE-1] Count heap reallocations when pushing `n` ints without reserve.
int countReallocationsWithoutReserve(int n) {
    std::vector<int> v;
    int reallocs = 0;
    size_t prevCap = v.capacity();
    for (int i = 0; i < n; ++i) {
        v.push_back(i);
        if (v.capacity() != prevCap) {
            ++reallocs;
            prevCap = v.capacity();
        }
    }
    return reallocs;
}

// [SIMPLE-2] Count heap reallocations when `reserve(n)` is called upfront.
int countReallocationsWithReserve(int n) {
    std::vector<int> v;
    v.reserve(static_cast<size_t>(n));
    int reallocs = 0;
    size_t prevCap = v.capacity();
    for (int i = 0; i < n; ++i) {
        v.push_back(i);
        if (v.capacity() != prevCap) {
            ++reallocs;
            prevCap = v.capacity();
        }
    }
    return reallocs;
}

// ============================================================================
// LEVEL 1 — PHASE 2: PUSH_BACK VS EMPLACE_BACK & NOEXCEPT MOVE
// ============================================================================
// 1. `v.push_back(Member{1, "A", 90})`:
//      Constructs a temporary `Member`, then moves (or copies) it into `v`.
// 2. `v.emplace_back(1, "A", 90)`:
//      Forwards constructor arguments directly into `v`'s uninitialized slot —
//      ZERO temporary object created!
//      (Note: calling `v.emplace_back(Member{...})` still creates a temporary!)
//
// 3. `noexcept` Move Constructor Rule:
//      When `std::vector` reallocates, it MUST preserve strong exception safety.
//      It only moves elements if the move constructor is marked `noexcept`;
//      otherwise it falls back to COPYING every element!

struct TrackedItem {
    int val;
    static inline int constructions = 0;
    static inline int copies = 0;
    static inline int moves = 0;

    static void resetCounters() {
        constructions = 0;
        copies = 0;
        moves = 0;
    }

    explicit TrackedItem(int v) : val(v) { ++constructions; }
    TrackedItem(const TrackedItem& o) : val(o.val) { ++copies; }
    TrackedItem(TrackedItem&& o) noexcept : val(o.val) { ++moves; }
};

void demonstrateEmplaceVsPush() {
    std::cout << "=== Phase 2: push_back vs emplace_back ===\n";

    TrackedItem::resetCounters();
    std::vector<TrackedItem> a;
    a.reserve(2);
    a.push_back(TrackedItem(10)); // 1 construction + 1 move
    std::cout << "  push_back(temp): constructions=" << TrackedItem::constructions
              << ", moves=" << TrackedItem::moves << "\n";

    TrackedItem::resetCounters();
    std::vector<TrackedItem> b;
    b.reserve(2);
    b.emplace_back(10); // 1 construction in-place, 0 moves, 0 copies!
    std::cout << "  emplace_back(10): constructions=" << TrackedItem::constructions
              << ", moves=" << TrackedItem::moves << "\n";
}

// ============================================================================
// LEVEL 2 — PHASE 3: CLEAR, SHRINK_TO_FIT & VECTOR<BOOL> PITFALL
// ============================================================================
// - `v.clear()` destroys all elements (`size() == 0`) but KEEPS `capacity()`!
//   This is intentional so reusing a vector in a loop avoids re-allocating.
// - To actually release excess heap memory:
//     `v.shrink_to_fit();` (non-binding request, honored by modern STLs)
//     or the classic guaranteed swap-trick: `std::vector<T>(v).swap(v);`
//
// - `std::vector<bool>` PITFALL:
//     `std::vector<bool>` is a space-optimized bitset specialization: it packs
//     8 bools per byte, so `v[i]` returns a temporary proxy object, NOT `bool&`!
//     Prefer `std::vector<uint8_t>` or `std::vector<char>` when you need real
//     references, fast byte access, or `.data()` pointers.

// ============================================================================
// LEVEL 2 — PHASE 4: ROSTER QUERIES, PARTITION & TRANSFORMS (MEDIUM -> HARD)
// ============================================================================

// [MEDIUM-1] Filter members whose `score >= minScore`, preserving order.
std::vector<Member> filterRosterByScore(const std::vector<Member>& roster,
                                        int minScore) {
    std::vector<Member> out;
    out.reserve(roster.size());
    for (const auto& m : roster) {
        if (m.score >= minScore) {
            out.push_back(m);
        }
    }
    return out;
}

// [MEDIUM-2] Compute total and average score using `std::accumulate`.
double rosterAverageScore(const std::vector<Member>& roster) {
    if (roster.empty()) return 0.0;
    long long total = std::accumulate(
        roster.begin(), roster.end(), 0LL,
        [](long long acc, const Member& m) { return acc + m.score; }
    );
    return static_cast<double>(total) / static_cast<double>(roster.size());
}

// [HARD-1] Stable partition: move all passing members (`score >= cutoff`) to
// the front while keeping original relative order within both groups.
// Returns the count of passing members. Complexity: O(N log N) worst / O(N) with buffer.
size_t partitionRosterStable(std::vector<Member>& roster, int cutoff) {
    auto splitIt = std::stable_partition(
        roster.begin(), roster.end(),
        [cutoff](const Member& m) { return m.score >= cutoff; }
    );
    return static_cast<size_t>(splitIt - roster.begin());
}

// [HARD-2] Deduplicate roster by `id` (keeping the highest score for each ID):
// 1. Sort by `(id ascending, score descending)`.
// 2. Use `std::unique` + `.erase()` comparing only `id`.
// Complexity: O(N log N) time, O(1) extra space.
void deduplicateRosterKeepBest(std::vector<Member>& roster) {
    std::sort(roster.begin(), roster.end(), [](const Member& a, const Member& b) {
        if (a.id != b.id) return a.id < b.id;
        return a.score > b.score; // Highest score comes first for each ID
    });
    auto newEnd = std::unique(
        roster.begin(), roster.end(),
        [](const Member& a, const Member& b) { return a.id == b.id; }
    );
    roster.erase(newEnd, roster.end());
}

// ============================================================================
// LEVEL 2 — PHASE 5: 2D MATRICES — JAGGED VECTOR VS FLAT 1D CONTIGUOUS GRID
// ============================================================================
// `std::vector<std::vector<int>>` allocates R separate heap buffers (non-contiguous
// rows, extra pointer indirection). For performance-critical grids/DP tables,
// flatten into a single 1D `std::vector<int>` of size `rows * cols`:
//   index(r, c) = r * cols + c

class FlatGrid {
public:
    FlatGrid(size_t rows, size_t cols, int initVal = 0)
        : rows_(rows), cols_(cols), data_(rows * cols, initVal) {}

    int& at(size_t r, size_t c) {
        assert(r < rows_ && c < cols_);
        return data_[r * cols_ + c];
    }

    int at(size_t r, size_t c) const {
        assert(r < rows_ && c < cols_);
        return data_[r * cols_ + c];
    }

    size_t rows() const { return rows_; }
    size_t cols() const { return cols_; }

private:
    size_t rows_;
    size_t cols_;
    std::vector<int> data_;
};

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== Phase 6A: Traced Example — Capacity Growth ===\n";
    // Pushing 10 elements with 2x growth:
    //   i=0: cap 0 -> 1  (realloc #1)
    //   i=1: cap 1 -> 2  (realloc #2)
    //   i=2: cap 2 -> 4  (realloc #3)
    //   i=4: cap 4 -> 8  (realloc #4)
    //   i=8: cap 8 -> 16 (realloc #5)
    // With `reserve(10)` upfront: cap starts at >=10 -> 0 reallocs in loop!
    int rNo = countReallocationsWithoutReserve(1000);
    int rYes = countReallocationsWithReserve(1000);
    std::cout << "  1000 pushes reallocations (no reserve vs reserve): "
              << rNo << " vs " << rYes << "\n";

    std::cout << "\n=== Phase 6B: Traced Example — Deduplicate Keep Best ===\n";
    // Input:  [(2, "B", 70), (1, "A", 80), (2, "B", 95), (1, "A", 60)]
    // Step 1 (sort by id asc, score desc):
    //   [(1, "A", 80), (1, "A", 60), (2, "B", 95), (2, "B", 70)]
    // Step 2 (std::unique keeping first occurrence of each id):
    //   [(1, "A", 80), (2, "B", 95)]
    std::vector<Member> dup = {
        {2, "B", 70}, {1, "A", 80}, {2, "B", 95}, {1, "A", 60}
    };
    deduplicateRosterKeepBest(dup);
    std::cout << "  Deduplicated roster: ";
    for (const auto& m : dup) {
        std::cout << "(id=" << m.id << ", score=" << m.score << ") ";
    }
    std::cout << "\n";
}

void runSelfTests() {
    // Phase 1 tests
    assert(countReallocationsWithoutReserve(1000) > 5);
    assert(countReallocationsWithReserve(1000) == 0);

    // Phase 2 tests: emplace_back avoids extra moves
    TrackedItem::resetCounters();
    std::vector<TrackedItem> items;
    items.reserve(2);
    items.emplace_back(42);
    assert(TrackedItem::constructions == 1 &&
           TrackedItem::copies == 0 &&
           TrackedItem::moves == 0);

    // Phase 3 tests: clear keeps capacity, shrink_to_fit / swap releases
    std::vector<int> buf(100, 7);
    const size_t capBeforeClear = buf.capacity();
    buf.clear();
    assert(buf.empty() && buf.capacity() == capBeforeClear);
    std::vector<int>().swap(buf);
    assert(buf.capacity() == 0);

    // Phase 4 tests: roster queries & deduplication
    std::vector<Member> roster;
    roster.reserve(4);
    roster.emplace_back(1, "Alice", 92);
    roster.emplace_back(2, "Bob", 68);
    roster.emplace_back(3, "Clara", 85);
    roster.emplace_back(4, "Dan", 55);

    auto passing = filterRosterByScore(roster, 80);
    assert(passing.size() == 2 && passing[0].id == 1 && passing[1].id == 3);
    assert(rosterAverageScore(roster) == 75.0);

    size_t passCount = partitionRosterStable(roster, 80);
    assert(passCount == 2);
    assert(roster[0].id == 1 && roster[1].id == 3); // Relative order preserved

    std::vector<Member> dup = {
        {2, "B", 70}, {1, "A", 80}, {2, "B", 95}, {1, "A", 60}
    };
    deduplicateRosterKeepBest(dup);
    assert(dup.size() == 2 && dup[0].score == 80 && dup[1].score == 95);

    // Phase 5 tests: FlatGrid
    FlatGrid grid(3, 4, 0);
    grid.at(1, 2) = 77;
    assert(grid.rows() == 3 && grid.cols() == 4 && grid.at(1, 2) == 77);

    std::cout << "\n[PASS] All A05 std::vector assertions passed!\n";
}

int main() {
    demonstrateEmplaceVsPush();
    runTracedExamples();
    runSelfTests();
    return 0;
}
