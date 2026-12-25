/*
 * ============================================================================
 * H02. Stable Bubble Sort on Structs & Multi-Key Ordering (C++17)
 * ============================================================================
 *
 * Overview:
 *   A sorting algorithm is *stable* if two elements with equal keys appear in
 *   the same relative order in the sorted output as they did in the input.
 *   Bubble sort is naturally stable *if and only if* adjacent elements are
 *   swapped strictly when they are out of order (`<` or `>`), never on `<=`
 *   or `>=`.
 *
 * Structure (2 Levels / 6 Phases):
 *   Level 1 — Stability Fundamentals on Structs
 *     Phase 1: Stable descending bubble sort vs. unstable `<=` pitfall
 *     Phase 2: Runtime stability verifier (`isStableRelativeTo`)
 *   Level 2 — Multi-Key Sorting, Generic Comparators & STL Comparison
 *     Phase 3: Multi-pass stable sorting (secondary key -> primary key)
 *     Phase 4: Single-pass lexicographical comparator with `std::tie`
 *     Phase 5: Generic `stableBubbleSort` (with early exit) vs. `std::stable_sort`
 *     Phase 6: Step-by-step traced examples & <cassert> self-test suite
 *
 * Complexity Summary:
 *   - Stable Bubble Sort : Time O(N^2) worst, O(N) best; Space O(1)
 *   - std::stable_sort   : Time O(N log N) with buffer (O(N log^2 N) without)
 * ============================================================================
 */

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace {

struct Record {
    std::string label;
    int score;
    int priority;
    int seqId;  // Unique input order tag for verifying stability

    bool operator==(const Record& other) const {
        return label == other.label && score == other.score &&
               priority == other.priority && seqId == other.seqId;
    }
};

void printRecords(const std::vector<Record>& records) {
    for (const auto& r : records) {
        std::cout << "    {label=" << r.label << ", score=" << r.score
                  << ", prio=" << r.priority << ", seq=" << r.seqId << "}\n";
    }
}

// ============================================================================
// LEVEL 1, PHASE 1: Stable vs. Unstable Adjacent-Swap Pitfall
// ============================================================================
// Stable descending sort by `score`: swaps ONLY when `v[j].score < v[j + 1].score`.
// Equal scores are never swapped, preserving original relative order.
void stableBubbleSortByScoreDesc(std::vector<Record>& v) {
    const std::size_t n = v.size();
    for (std::size_t i = 0; i + 1 < n; ++i) {
        bool swapped = false;
        for (std::size_t j = 0; j + 1 < n - i; ++j) {
            if (v[j].score < v[j + 1].score) {
                std::swap(v[j], v[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

// Anti-pattern demonstration: using `<=` instead of `<` swaps equal-key elements,
// reversing their relative order and destroying stability!
void unstableBubbleSortByScoreDescPitfall(std::vector<Record>& v) {
    const std::size_t n = v.size();
    for (std::size_t i = 0; i + 1 < n; ++i) {
        for (std::size_t j = 0; j + 1 < n - i; ++j) {
            if (v[j].score <= v[j + 1].score) {
                std::swap(v[j], v[j + 1]);
            }
        }
    }
}

// ============================================================================
// LEVEL 1, PHASE 2: Runtime Stability Verifier
// ============================================================================
// Verifies that for every pair of records with equal `keyExtractor(r)`, their
// relative `seqId` order in `sorted` is strictly increasing (same as input).
template <typename KeyFn>
bool isStableRelativeTo(const std::vector<Record>& sorted, KeyFn keyExtractor) {
    for (std::size_t i = 0; i + 1 < sorted.size(); ++i) {
        if (keyExtractor(sorted[i]) == keyExtractor(sorted[i + 1])) {
            if (sorted[i].seqId > sorted[i + 1].seqId) {
                return false;
            }
        }
    }
    return true;
}

// ============================================================================
// LEVEL 2, PHASE 3: Generic Stable Bubble Sort with Last-Swap Bound
// ============================================================================
// `comp(a, b)` must define a strict weak ordering (returns true iff `a` must
// come strictly before `b`). Swapping when `comp(v[j + 1], v[j])` is true
// guarantees stability: equal elements (`!comp(a,b) && !comp(b,a)`) never swap.
template <typename T, typename Compare>
void stableBubbleSort(std::vector<T>& v, Compare comp) {
    if (v.size() < 2) {
        return;
    }
    std::size_t limit = v.size() - 1;
    while (limit > 0) {
        std::size_t lastSwap = 0;
        for (std::size_t j = 0; j < limit; ++j) {
            if (comp(v[j + 1], v[j])) {
                std::swap(v[j], v[j + 1]);
                lastSwap = j;
            }
        }
        limit = lastSwap;
    }
}

// ============================================================================
// LEVEL 2, PHASE 4: Multi-Pass Stable Chaining vs. Lexicographical Comparator
// ============================================================================
// Goal: Sort by (score DESC, priority ASC, original order on full ties).
// Approach A (Multi-pass chaining):
//   1. Stably sort by secondary key (`priority` ASC).
//   2. Stably sort by primary key (`score` DESC).
//   Stability of step 2 preserves the `priority` ordering from step 1 on score ties!
void multiPassStableSort(std::vector<Record>& v) {
    stableBubbleSort(v, [](const Record& a, const Record& b) {
        return a.priority < b.priority;
    });
    stableBubbleSort(v, [](const Record& a, const Record& b) {
        return a.score > b.score;
    });
}

// Approach B (Single-pass lexicographical comparator):
//   Compare (-score, priority) directly in one pass.
void singlePassMultiKeyBubbleSort(std::vector<Record>& v) {
    stableBubbleSort(v, [](const Record& a, const Record& b) {
        if (a.score != b.score) {
            return a.score > b.score;
        }
        return a.priority < b.priority;
    });
}

// ============================================================================
// LEVEL 2, PHASE 5: STL Equivalent (`std::stable_sort` with `std::tie`)
// ============================================================================
void stlStableMultiKeySort(std::vector<Record>& v) {
    std::stable_sort(v.begin(), v.end(), [](const Record& a, const Record& b) {
        return std::make_tuple(-a.score, a.priority) <
               std::make_tuple(-b.score, b.priority);
    });
}

// ============================================================================
// LEVEL 2, PHASE 6: Traced Examples & <cassert> Self-Test Suite
// ============================================================================
void runTracedExamples() {
    const std::vector<Record> initial = {
        {"Alpha", 80, 2, 0},
        {"Beta",  90, 1, 1},
        {"Gamma", 80, 1, 2},
        {"Delta", 90, 3, 3},
        {"Eps",   80, 2, 4}
    };

    std::cout << "=== TRACE 1: Stable (`<`) vs. Unstable (`<=`) on Score Ties ===\n";
    std::vector<Record> s1 = initial;
    std::vector<Record> u1 = initial;
    stableBubbleSortByScoreDesc(s1);
    unstableBubbleSortByScoreDescPitfall(u1);

    std::cout << "  Stable (`<`) result (score=80 keeps Alpha[0], Gamma[2], Eps[4]):\n";
    printRecords(s1);
    std::cout << "  Unstable (`<=`) pitfall (equal-score ties get reversed):\n";
    printRecords(u1);
    std::cout << "\n";

    std::cout << "=== TRACE 2: Multi-Pass Stable Chaining (score DESC, priority ASC) ===\n";
    std::vector<Record> s2 = initial;
    stableBubbleSort(s2, [](const Record& a, const Record& b) {
        return a.priority < b.priority;
    });
    std::cout << "  After Pass 1 (priority ASC):\n";
    printRecords(s2);

    stableBubbleSort(s2, [](const Record& a, const Record& b) {
        return a.score > b.score;
    });
    std::cout << "  After Pass 2 (score DESC, preserving priority & seqId ties):\n";
    printRecords(s2);
    std::cout << "\n";
}

void runSelfTests() {
    const std::vector<Record> base = {
        {"Alpha", 80, 2, 0},
        {"Beta",  90, 1, 1},
        {"Gamma", 80, 1, 2},
        {"Delta", 90, 3, 3},
        {"Eps",   80, 2, 4}
    };

    // Test 1: Stable sort preserves relative order of equal scores
    std::vector<Record> stableRes = base;
    stableBubbleSortByScoreDesc(stableRes);
    assert(isStableRelativeTo(stableRes, [](const Record& r) { return r.score; }));
    assert(stableRes[0].label == "Beta" && stableRes[1].label == "Delta");
    assert(stableRes[2].label == "Alpha" && stableRes[3].label == "Gamma" &&
           stableRes[4].label == "Eps");

    // Test 2: Unstable `<=` pitfall violates stability on equal scores
    std::vector<Record> unstableRes = base;
    unstableBubbleSortByScoreDescPitfall(unstableRes);
    assert(!isStableRelativeTo(unstableRes, [](const Record& r) { return r.score; }));

    // Test 3: Multi-pass chaining == single-pass multi-key == std::stable_sort
    std::vector<Record> m1 = base, m2 = base, m3 = base;
    multiPassStableSort(m1);
    singlePassMultiKeyBubbleSort(m2);
    stlStableMultiKeySort(m3);
    assert(m1 == m2);
    assert(m2 == m3);

    // Expected order for (score DESC, priority ASC, seqId ASC):
    // Beta(90,1,1), Delta(90,3,3), Gamma(80,1,2), Alpha(80,2,0), Eps(80,2,4)
    assert(m1[0].label == "Beta");
    assert(m1[1].label == "Delta");
    assert(m1[2].label == "Gamma");
    assert(m1[3].label == "Alpha");
    assert(m1[4].label == "Eps");

    // Test 4: Empty & single-element edge cases
    std::vector<Record> emptyVec;
    stableBubbleSortByScoreDesc(emptyVec);
    multiPassStableSort(emptyVec);
    assert(emptyVec.empty());

    std::vector<Record> one = {{"Solo", 100, 1, 0}};
    multiPassStableSort(one);
    assert(one.size() == 1 && one[0].label == "Solo");
}

}  // namespace

int main() {
    runSelfTests();
    runTracedExamples();
    std::cout << "All H02 stable struct bubble sort self-tests passed.\n";
    return 0;
}
