/*
 * ============================================================================
 * H06. Multi-Key Merge Sort, Strict Weak Ordering & Index Sorting (C++17)
 * ============================================================================
 *
 * Overview:
 *   Sorting structured records often requires breaking ties across multiple
 *   fields with mixed directions (e.g., `score DESC`, then `duration ASC`,
 *   then `attempts ASC`, while preserving original order on full ties).
 *   A critical C++ rule is *Strict Weak Ordering*: a comparator `comp(a, b)`
 *   must return `false` when `a` and `b` are equivalent (`<=` violates
 *   irreflexivity `comp(x, x) == false` and causes UB in STL sorts). Instead,
 *   merge sort achieves stability by picking the left element whenever
 *   `!comp(right, left)` holds.
 *
 * Structure (2 Levels / 6 Phases):
 *   Level 1 — Strict Weak Ordering & Single-Buffer Stable Merge Sort
 *     Phase 1: Multi-key comparator (`comesStrictlyBefore`) & `<=` UB warning
 *     Phase 2: Single-scratch-buffer stable `mergeSortWithComp`
 *   Level 2 — Tuple Idioms, Dynamic Key Chains & Indirect Index Sort
 *     Phase 3: `std::make_tuple` idiom & multi-pass stable chaining equivalence
 *     Phase 4: Runtime-configurable `DynamicSortChain` (dynamic key/direction)
 *     Phase 5: Indirect index merge sort (`sortIndices`) for heavy payloads
 *     Phase 6: Step-by-step traced examples & <cassert> self-test suite
 *
 * Complexity Summary:
 *   - Multi-Key Merge Sort : Time O(N log N), Space O(N), Stable
 *   - Indirect Index Sort  : Time O(N log N) comparisons, 0 payload moves
 * ============================================================================
 */

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace {

struct Record {
    std::string label;
    int score;
    int durationSec;
    int attempts;
    int seqId;  // Input sequence tag for verifying stability

    bool operator==(const Record& other) const {
        return label == other.label && score == other.score &&
               durationSec == other.durationSec && attempts == other.attempts &&
               seqId == other.seqId;
    }
};

void printRecords(const std::vector<Record>& records) {
    for (const auto& r : records) {
        std::cout << "    {label=" << r.label << ", score=" << r.score
                  << ", dur=" << r.durationSec << "s, att=" << r.attempts
                  << ", seq=" << r.seqId << "}\n";
    }
}

// ============================================================================
// LEVEL 1, PHASE 1: Strict Weak Ordering Multi-Key Comparator
// ============================================================================
// Order: score DESC, then durationSec ASC, then attempts ASC.
// Note: Returns `false` when all compared keys are equal! Never use `<=` or
// `>=` on the final tie-breaker in a C++ comparator.
bool comesStrictlyBefore(const Record& a, const Record& b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    if (a.durationSec != b.durationSec) {
        return a.durationSec < b.durationSec;
    }
    return a.attempts < b.attempts;
}

// Equivalent concise idiom using `std::make_tuple` (negate DESC integer keys,
// or compare `b.score < a.score` to avoid INT_MIN negation overflow).
bool comesStrictlyBeforeTuple(const Record& a, const Record& b) {
    return std::make_tuple(-a.score, a.durationSec, a.attempts) <
           std::make_tuple(-b.score, b.durationSec, b.attempts);
}

// ============================================================================
// LEVEL 1, PHASE 2: Single-Scratch-Buffer Stable Merge Sort
// ============================================================================
// Stability rule: during merge, pick left `a[i]` when `!comp(a[j], a[i])`.
// If `a[i]` and `a[j]` are equivalent, `comp(a[j], a[i])` is false, so `a[i]`
// (from the left half) is chosen first, preserving input order!
template <typename T, typename Compare>
void mergeWithComp(std::vector<T>& a, std::size_t left, std::size_t mid,
                   std::size_t right, std::vector<T>& scratch, Compare comp) {
    std::size_t i = left;
    std::size_t j = mid + 1;
    std::size_t k = 0;

    while (i <= mid && j <= right) {
        if (!comp(a[j], a[i])) {
            scratch[k++] = std::move(a[i++]);
        } else {
            scratch[k++] = std::move(a[j++]);
        }
    }
    while (i <= mid) {
        scratch[k++] = std::move(a[i++]);
    }
    while (j <= right) {
        scratch[k++] = std::move(a[j++]);
    }
    for (std::size_t idx = 0; idx < k; ++idx) {
        a[left + idx] = std::move(scratch[idx]);
    }
}

template <typename T, typename Compare>
void mergeSortImpl(std::vector<T>& a, std::size_t left, std::size_t right,
                   std::vector<T>& scratch, Compare comp) {
    if (left >= right) {
        return;
    }
    const std::size_t mid = left + (right - left) / 2;
    mergeSortImpl(a, left, mid, scratch, comp);
    mergeSortImpl(a, mid + 1, right, scratch, comp);
    if (!comp(a[mid + 1], a[mid])) {
        return;
    }
    mergeWithComp(a, left, mid, right, scratch, comp);
}

template <typename T, typename Compare>
void mergeSortWithComp(std::vector<T>& a, Compare comp) {
    if (a.size() < 2) {
        return;
    }
    std::vector<T> scratch(a.size());
    mergeSortImpl(a, 0, a.size() - 1, scratch, comp);
}

// ============================================================================
// LEVEL 2, PHASE 3: Multi-Pass Stable Chaining Equivalence
// ============================================================================
// Because merge sort is stable, sorting by tertiary -> secondary -> primary
// yields the exact same order as single-pass lexicographical comparison.
void multiPassStableMultiKeySort(std::vector<Record>& v) {
    mergeSortWithComp(v, [](const Record& a, const Record& b) {
        return a.attempts < b.attempts;
    });
    mergeSortWithComp(v, [](const Record& a, const Record& b) {
        return a.durationSec < b.durationSec;
    });
    mergeSortWithComp(v, [](const Record& a, const Record& b) {
        return a.score > b.score;
    });
}

// ============================================================================
// LEVEL 2, PHASE 4: Runtime-Configurable Dynamic Key Chain
// ============================================================================
enum class SortField { Score, DurationSec, Attempts, Label };
enum class SortDir { Asc, Desc };

struct SortRule {
    SortField field;
    SortDir dir;
};

int compareField(const Record& a, const Record& b, SortField field) {
    switch (field) {
        case SortField::Score:
            return (a.score < b.score) ? -1 : (a.score > b.score ? 1 : 0);
        case SortField::DurationSec:
            return (a.durationSec < b.durationSec) ? -1 : (a.durationSec > b.durationSec ? 1 : 0);
        case SortField::Attempts:
            return (a.attempts < b.attempts) ? -1 : (a.attempts > b.attempts ? 1 : 0);
        case SortField::Label:
            return (a.label < b.label) ? -1 : (a.label > b.label ? 1 : 0);
    }
    return 0;
}

class DynamicComparator {
public:
    explicit DynamicComparator(std::vector<SortRule> rules)
        : rules_(std::move(rules)) {}

    bool operator()(const Record& a, const Record& b) const {
        for (const SortRule& rule : rules_) {
            const int cmp = compareField(a, b, rule.field);
            if (cmp != 0) {
                return (rule.dir == SortDir::Asc) ? (cmp < 0) : (cmp > 0);
            }
        }
        return false;
    }

private:
    std::vector<SortRule> rules_;
};

// ============================================================================
// LEVEL 2, PHASE 5: Indirect Index Merge Sort (Zero Payload Moves)
// ============================================================================
// When records are large, sorting an index array `order = [0, 1, ..., N-1]`
// avoids moving Record objects during merges while keeping full stability.
template <typename Compare>
std::vector<std::size_t> sortIndices(const std::vector<Record>& records, Compare comp) {
    std::vector<std::size_t> order(records.size());
    for (std::size_t i = 0; i < records.size(); ++i) {
        order[i] = i;
    }
    mergeSortWithComp(order, [&](std::size_t lhsIdx, std::size_t rhsIdx) {
        return comp(records[lhsIdx], records[rhsIdx]);
    });
    return order;
}

// ============================================================================
// LEVEL 2, PHASE 6: Traced Examples & <cassert> Self-Test Suite
// ============================================================================
void runTracedExamples() {
    const std::vector<Record> sample = {
        {"R1", 85, 40, 2, 0},
        {"R2", 90, 50, 1, 1},
        {"R3", 85, 25, 3, 2},
        {"R4", 85, 25, 1, 3},
        {"R5", 85, 25, 1, 4}
    };

    std::cout << "=== TRACE 1: Multi-Key Sort (score DESC, dur ASC, att ASC) ===\n";
    std::vector<Record> sorted = sample;
    mergeSortWithComp(sorted, comesStrictlyBefore);
    printRecords(sorted);
    std::cout << "  Notice R4 (seq=3) stays before R5 (seq=4) on full tie!\n\n";

    std::cout << "=== TRACE 2: Dynamic Runtime Rule (duration ASC, score DESC) ===\n";
    const DynamicComparator dynComp({
        {SortField::DurationSec, SortDir::Asc},
        {SortField::Score, SortDir::Desc}
    });
    const std::vector<std::size_t> order = sortIndices(sample, dynComp);
    std::cout << "  Sorted index permutation (zero Record moves): ";
    for (std::size_t idx : order) {
        std::cout << sample[idx].label << "(" << sample[idx].durationSec << "s,"
                  << sample[idx].score << ") ";
    }
    std::cout << "\n\n";
}

void runSelfTests() {
    const std::vector<Record> base = {
        {"R1", 85, 40, 2, 0},
        {"R2", 90, 50, 1, 1},
        {"R3", 85, 25, 3, 2},
        {"R4", 85, 25, 1, 3},
        {"R5", 85, 25, 1, 4},
        {"R6", 90, 35, 2, 5}
    };

    // Test 1: Single-pass, tuple comparator, multi-pass, and std::stable_sort agree
    std::vector<Record> v1 = base, v2 = base, v3 = base, v4 = base;
    mergeSortWithComp(v1, comesStrictlyBefore);
    mergeSortWithComp(v2, comesStrictlyBeforeTuple);
    multiPassStableMultiKeySort(v3);
    std::stable_sort(v4.begin(), v4.end(), comesStrictlyBefore);

    assert(v1 == v2);
    assert(v2 == v3);
    assert(v3 == v4);

    // Expected order: R6(90,35), R2(90,50), R4(85,25,1,seq=3), R5(85,25,1,seq=4),
    //                 R3(85,25,3), R1(85,40,2)
    assert(v1[0].label == "R6");
    assert(v1[1].label == "R2");
    assert(v1[2].label == "R4");
    assert(v1[3].label == "R5");
    assert(v1[4].label == "R3");
    assert(v1[5].label == "R1");

    // Test 2: DynamicComparator matches static `comesStrictlyBefore`
    const DynamicComparator dynSame({
        {SortField::Score, SortDir::Desc},
        {SortField::DurationSec, SortDir::Asc},
        {SortField::Attempts, SortDir::Asc}
    });
    std::vector<Record> vDyn = base;
    mergeSortWithComp(vDyn, dynSame);
    assert(vDyn == v1);

    // Test 3: Indirect index sort matches direct sort
    const std::vector<std::size_t> order = sortIndices(base, comesStrictlyBefore);
    assert(order.size() == base.size());
    for (std::size_t i = 0; i < order.size(); ++i) {
        assert(base[order[i]] == v1[i]);
    }

    // Test 4: Strict weak ordering sanity (irreflexivity)
    for (const Record& r : base) {
        assert(!comesStrictlyBefore(r, r));
        assert(!comesStrictlyBeforeTuple(r, r));
        assert(!dynSame(r, r));
    }
}

}  // namespace

int main() {
    runSelfTests();
    runTracedExamples();
    std::cout << "All H06 multi-key merge sort self-tests passed.\n";
    return 0;
}
