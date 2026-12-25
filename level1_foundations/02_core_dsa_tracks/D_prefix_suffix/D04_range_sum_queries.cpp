// ============================================================================
// D04. Range Queries — Static Prefix Sum/XOR, Fenwick Tree & Segment Tree
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> D Prefix & Suffix
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <limits>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Static O(1) Range Queries (Invertible Operators: + and ^)
//     Phase 1: 1-Based & 0-Based Range Sum / Range Average / Best Window
//     Phase 2: Range XOR Queries (Why XOR Works & Why Min/Max Cannot!)
//
//   LEVEL 2 — Mutable Range Queries (Updates + Queries in O(log N))
//     Phase 3: Fenwick Tree / Binary Indexed Tree (Point Update + Range Sum)
//     Phase 4: Iterative Segment Tree (Point Update + Range Minimum Query)
//     Phase 5: Fenwick Difference Array (Range Add + Point Query in O(log N))
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Static Range Sum / XOR       : O(N) build, O(1) query
//   - Fenwick Tree / Segment Tree  : O(N) build, O(log N) update & query
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <limits>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: STATIC RANGE SUM & AVERAGE (1-BASED & 0-BASED)
// ============================================================================

class StaticRangeSum {
public:
    explicit StaticRangeSum(const std::vector<int>& data)
        : pref_(data.size() + 1, 0) {
        for (size_t i = 0; i < data.size(); ++i) {
            pref_[i + 1] = pref_[i] + data[i];
        }
    }

    // [SIMPLE-1] 1-based inclusive [L..R] (1 <= L <= R <= N)
    long long query1Based(size_t L, size_t R) const {
        assert(L >= 1 && L <= R && R < pref_.size());
        return pref_[R] - pref_[L - 1];
    }

    // [SIMPLE-2] 0-based inclusive [l..r] (0 <= l <= r < N)
    long long query0Based(size_t l, size_t r) const {
        return query1Based(l + 1, r + 1);
    }

    double average1Based(size_t L, size_t R) const {
        return static_cast<double>(query1Based(L, R)) /
               static_cast<double>(R - L + 1);
    }

    size_t size() const { return pref_.size() - 1; }

private:
    std::vector<long long> pref_;
};

// ============================================================================
// LEVEL 1 — PHASE 2: RANGE XOR QUERIES (INVERTIBILITY INSIGHT)
// ============================================================================
// Which operations support O(1) static range queries via prefix arrays?
//   - INVERTIBLE operations: `+` (inverse `-`), `^` (self-inverse `^`), `*`
//     (if non-zero / modulo prime).
//   - NON-INVERTIBLE operations: `min`, `max`, `gcd` — knowing `min(0..R)` and
//     `min(0..L-1)` does NOT tell you `min(L..R)`! (Use Segment Tree / Sparse Table.)

class StaticRangeXor {
public:
    explicit StaticRangeXor(const std::vector<int>& data)
        : prefXor_(data.size() + 1, 0) {
        for (size_t i = 0; i < data.size(); ++i) {
            prefXor_[i + 1] = prefXor_[i] ^ data[i];
        }
    }

    int query1Based(size_t L, size_t R) const {
        assert(L >= 1 && L <= R && R < prefXor_.size());
        return prefXor_[R] ^ prefXor_[L - 1];
    }

private:
    std::vector<int> prefXor_;
};

// ============================================================================
// LEVEL 2 — PHASE 3: FENWICK TREE (BINARY INDEXED TREE)
// ============================================================================
// When elements are UPDATED between queries, rebuilding a prefix array takes
// O(N) per update. A Fenwick Tree supports BOTH `add(idx, delta)` and
// `prefixSum(idx)` in O(log N) time and ONLY O(N) space (no tree pointers)!
//
// Core Bit Trick (`lsb(i) = i & -i` isolates the lowest set bit of 1-based `i`):
//   - `add(i, delta)`: walk UP   to parent जिम्मेदार ranges: `i += (i & -i)`
//   - `prefixSum(i)` : walk DOWN summing disjoint blocks:  `i -= (i & -i)`

class FenwickTree {
public:
    explicit FenwickTree(size_t n) : n_(n), bit_(n + 1, 0) {}

    explicit FenwickTree(const std::vector<int>& init)
        : n_(init.size()), bit_(init.size() + 1, 0) {
        // O(N) linear-time Fenwick build!
        for (size_t i = 1; i <= n_; ++i) {
            bit_[i] += init[i - 1];
            size_t parent = i + (i & (~i + 1)); // i + lsb(i)
            if (parent <= n_) {
                bit_[parent] += bit_[i];
            }
        }
    }

    // 1-based point add: A[idx] += delta
    void add(size_t idx, long long delta) {
        assert(idx >= 1 && idx <= n_);
        for (; idx <= n_; idx += (idx & (~idx + 1))) {
            bit_[idx] += delta;
        }
    }

    // 1-based prefix sum [1 .. idx]
    long long prefixSum(size_t idx) const {
        long long sum = 0;
        for (; idx > 0; idx -= (idx & (~idx + 1))) {
            sum += bit_[idx];
        }
        return sum;
    }

    // 1-based inclusive range sum [L .. R]
    long long rangeSum(size_t L, size_t R) const {
        assert(L >= 1 && L <= R && R <= n_);
        return prefixSum(R) - prefixSum(L - 1);
    }

private:
    size_t n_;
    std::vector<long long> bit_;
};

// ============================================================================
// LEVEL 2 — PHASE 4: ITERATIVE SEGMENT TREE (RANGE MINIMUM QUERY)
// ============================================================================
// Solves what prefix sums & Fenwick Trees CANNOT: Range Minimum Queries with
// point updates in O(log N) time and 2 * N memory!
// Layout (1-based heap indexing in a flat vector of size 2 * N):
//   - Leaves live at `[n .. 2*n - 1]`.
//   - Internal node `p` covers `[2*p, 2*p + 1]`.

class SegmentTreeMin {
public:
    explicit SegmentTreeMin(const std::vector<int>& data)
        : n_(data.size()),
          tree_(2 * data.size(), std::numeric_limits<int>::max()) {
        for (size_t i = 0; i < n_; ++i) {
            tree_[n_ + i] = data[i];
        }
        for (size_t i = n_; i > 1; --i) {
            size_t p = i - 1;
            tree_[p] = std::min(tree_[2 * p], tree_[2 * p + 1]);
        }
    }

    // 0-based point update: A[idx] = val
    void update(size_t idx, int val) {
        assert(idx < n_);
        size_t p = idx + n_;
        tree_[p] = val;
        while (p > 1) {
            p >>= 1;
            tree_[p] = std::min(tree_[2 * p], tree_[2 * p + 1]);
        }
    }

    // 0-based inclusive range min [l .. r]
    int rangeMin(size_t l, size_t r) const {
        assert(l <= r && r < n_);
        int res = std::numeric_limits<int>::max();
        size_t left = l + n_;
        size_t right = r + n_ + 1; // Half-open [left, right)
        while (left < right) {
            if (left & 1U) res = std::min(res, tree_[left++]);
            if (right & 1U) res = std::min(res, tree_[--right]);
            left >>= 1;
            right >>= 1;
        }
        return res;
    }

private:
    size_t n_;
    std::vector<int> tree_;
};

// ============================================================================
// LEVEL 2 — PHASE 5: FENWICK DIFFERENCE ARRAY (RANGE ADD + POINT QUERY)
// ============================================================================
// Combines Difference Array + Fenwick Tree:
//   - `rangeAdd(L, R, delta)` -> `bit.add(L, +delta)` and `bit.add(R + 1, -delta)`
//   - `pointQuery(idx)`       -> `bit.prefixSum(idx)`
// Both operations run in O(log N) time!

class FenwickRangeAdd {
public:
    explicit FenwickRangeAdd(size_t n) : n_(n), bit_(n + 1) {}

    void rangeAdd(size_t L, size_t R, long long delta) {
        assert(L >= 1 && L <= R && R <= n_);
        bit_.add(L, delta);
        if (R + 1 <= n_) {
            bit_.add(R + 1, -delta);
        }
    }

    long long pointQuery(size_t idx) const {
        assert(idx >= 1 && idx <= n_);
        return bit_.prefixSum(idx);
    }

private:
    size_t n_;
    FenwickTree bit_;
};

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced 1-Based StaticRangeSum ===\n";
    // scores = {5, 8, 6, 9, 7}
    // pref   = {0, 5, 13, 19, 28, 35}
    // Sum[2..4] = pref[4] - pref[1] = 28 - 5 = 23  (8 + 6 + 9 = 23)
    StaticRangeSum srs({5, 8, 6, 9, 7});
    std::cout << "  Sum[2..4] = " << srs.query1Based(2, 4)
              << ", Avg[2..4] = " << srs.average1Based(2, 4) << "\n";

    std::cout << "\n=== Phase 6B: Traced FenwickTree `prefixSum(6)` ===\n";
    // 6 in binary is 110:
    //   idx=6 (110): add bit[6] (covers [5..6]), idx -= 2 -> 4
    //   idx=4 (100): add bit[4] (covers [1..4]), idx -= 4 -> 0 (stop!)
    // Only 2 additions instead of 6!
    FenwickTree ft({5, 8, 6, 9, 7, 10});
    std::cout << "  prefixSum(6) = " << ft.prefixSum(6)
              << ", rangeSum(2, 4) = " << ft.rangeSum(2, 4) << "\n";
}

void runSelfTests() {
    // Phase 1 tests
    StaticRangeSum srs({5, 8, 6, 9, 7});
    assert(srs.query1Based(2, 4) == 23);
    assert(srs.query0Based(1, 3) == 23);
    assert(srs.query1Based(1, 5) == 35);

    // Phase 2 tests: Range XOR
    StaticRangeXor srx({3, 8, 2, 6});
    assert(srx.query1Based(1, 3) == (3 ^ 8 ^ 2));
    assert(srx.query1Based(2, 4) == (8 ^ 2 ^ 6));

    // Phase 3 tests: FenwickTree
    FenwickTree ft({5, 8, 6, 9, 7});
    assert(ft.rangeSum(2, 4) == 23);
    ft.add(3, 4); // 6 -> 10
    assert(ft.rangeSum(2, 4) == 27);
    assert(ft.prefixSum(5) == 39);

    // Phase 4 tests: SegmentTreeMin
    SegmentTreeMin st({9, 4, 7, 2, 8, 5});
    assert(st.rangeMin(0, 5) == 2);
    assert(st.rangeMin(0, 2) == 4);
    st.update(3, 10); // 2 -> 10
    assert(st.rangeMin(0, 5) == 4);
    assert(st.rangeMin(3, 5) == 5);

    // Phase 5 tests: FenwickRangeAdd
    FenwickRangeAdd fra(5);
    fra.rangeAdd(2, 4, 10); // [0, 10, 10, 10, 0]
    fra.rangeAdd(3, 5, 5);  // [0, 10, 15, 15, 5]
    assert(fra.pointQuery(1) == 0 && fra.pointQuery(2) == 10 &&
           fra.pointQuery(3) == 15 && fra.pointQuery(5) == 5);

    std::cout << "\n[PASS] All D04 range-query assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
