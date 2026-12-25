// ============================================================================
// D09. Difference Arrays — 1D/2D O(1) Range Updates, K-Flips & Linear Ramps
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> D Prefix & Suffix
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — 1D Difference Array & Capacity Sweep
//     Phase 1: O(1) Range Add [L..R] & O(N) Materialization
//     Phase 2: Car Pooling / Bandwidth Capacity Verification
//
//   LEVEL 2 — K-Bit Flips, Arithmetic Ramps & 2D Submatrix Difference Array
//     Phase 3: Zero-Array Feasibility & Minimum K-Consecutive Bit Flips (O(N))
//     Phase 4: Second-Order Difference Array (Add Arithmetic Progression in O(1))
//     Phase 5: 2D Difference Array (O(1) Submatrix Add + O(R*C) Build)
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - 1D / 2D / Arithmetic Range Update : O(1) per update
//   - Materialize / K-Bit Flips         : O(N) or O(R * C)
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: 1D DIFFERENCE ARRAY & CAPACITY SWEEP (SIMPLE -> MED)
// ============================================================================

class DifferenceArray1D {
public:
    explicit DifferenceArray1D(size_t n) : n_(n), diff_(n + 1, 0) {}

    // [SIMPLE-1] Add `delta` to every index in inclusive `[l .. r]` in O(1).
    void addRange(size_t l, size_t r, long long delta) {
        assert(l <= r && r < n_);
        diff_[l] += delta;
        diff_[r + 1] -= delta;
    }

    // Reconstruct final values added on top of `base` in O(N).
    std::vector<long long> applyTo(const std::vector<int>& base) const {
        assert(base.size() == n_);
        std::vector<long long> out(n_, 0);
        long long acc = 0;
        for (size_t i = 0; i < n_; ++i) {
            acc += diff_[i];
            out[i] = base[i] + acc;
        }
        return out;
    }

private:
    size_t n_;
    std::vector<long long> diff_;
};

// [MEDIUM-1] Car Pooling / Fixed-Capacity Sweep (LeetCode 1094):
// Each trip `{count, from, to}` occupies `[from .. to)` (drops off at `to`).
// Returns true iff active load never exceeds `capacity`.
struct Trip {
    int count;
    int from;
    int to;
};

bool canServeAllTrips(const std::vector<Trip>& trips, int capacity) {
    int maxStop = 0;
    for (const auto& t : trips) {
        maxStop = std::max(maxStop, t.to);
    }
    std::vector<int> diff(static_cast<size_t>(maxStop) + 1, 0);
    for (const auto& t : trips) {
        diff[static_cast<size_t>(t.from)] += t.count;
        diff[static_cast<size_t>(t.to)] -= t.count;
    }
    int load = 0;
    for (int d : diff) {
        load += d;
        if (load > capacity) return false;
    }
    return true;
}

// ============================================================================
// LEVEL 2 — PHASE 3: ZERO-ARRAY CHECK & MIN K-CONSECUTIVE BIT FLIPS
// ============================================================================

// [MEDIUM-2] Given `nums` and queries `[l, r]` (each query can decrement any
// subset of `[l..r]` by 1), return true iff all `nums[i]` can reach <= 0.
bool canZeroArray(const std::vector<int>& nums,
                  const std::vector<std::pair<size_t, size_t>>& queries) {
    DifferenceArray1D da(nums.size());
    for (const auto& [l, r] : queries) {
        da.addRange(l, r, 1);
    }
    auto maxDec = da.applyTo(std::vector<int>(nums.size(), 0));
    for (size_t i = 0; i < nums.size(); ++i) {
        if (maxDec[i] < nums[i]) return false;
    }
    return true;
}

// [HARD-1] Minimum K-Consecutive Bit Flips (LeetCode 995) in O(N) Time:
// Given a binary array `bits` and window size `k`, each move flips `k`
// consecutive bits. Return minimum flips to make all bits `1` (or `-1`).
// Uses a parity difference array `flipDiff`:
//   `activeFlips ^= flipDiff[i];`
//   If `(bits[i] ^ activeFlips) == 0`, we MUST flip `[i .. i + k - 1]`:
//     - If `i + k > n`, impossible -> return `-1`.
//     - Toggle `activeFlips ^= 1`, set `flipDiff[i + k] ^= 1`, `++flips`.
int minKBitFlips(const std::vector<int>& bits, size_t k) {
    const size_t n = bits.size();
    std::vector<int> flipDiff(n + 1, 0);
    int activeFlips = 0;
    int flips = 0;

    for (size_t i = 0; i < n; ++i) {
        activeFlips ^= flipDiff[i];
        if ((bits[i] ^ activeFlips) == 0) {
            if (i + k > n) return -1;
            ++flips;
            activeFlips ^= 1;
            flipDiff[i + k] ^= 1;
        }
    }
    return flips;
}

// ============================================================================
// LEVEL 2 — PHASE 4: 2ND-ORDER DIFFERENCE ARRAY (ARITHMETIC PROGRESSION ADD)
// ============================================================================
// Add `a + (i - l) * d` to every index `i` in `[l .. r]` in O(1) time!
// Taking prefix sums TWICE reconstructs the linear ramp:
//   d2[l]     += a
//   d2[l + 1] += d - a
//   d2[r + 1] -= a + (r - l + 1) * d
//   d2[r + 2] += a + (r - l) * d

class ArithmeticDiffArray {
public:
    explicit ArithmeticDiffArray(size_t n) : n_(n), d2_(n + 2, 0) {}

    void addArithmeticRange(size_t l, size_t r, long long a, long long d) {
        assert(l <= r && r < n_);
        long long len = static_cast<long long>(r - l);
        d2_[l] += a;
        d2_[l + 1] += (d - a);
        d2_[r + 1] -= (a + (len + 1) * d);
        d2_[r + 2] += (a + len * d);
    }

    std::vector<long long> build() const {
        std::vector<long long> out(n_, 0);
        long long d1 = 0;
        long long val = 0;
        for (size_t i = 0; i < n_; ++i) {
            d1 += d2_[i];
            val += d1;
            out[i] = val;
        }
        return out;
    }

private:
    size_t n_;
    std::vector<long long> d2_;
};

// ============================================================================
// LEVEL 2 — PHASE 5: 2D DIFFERENCE ARRAY (O(1) SUBMATRIX ADD)
// ============================================================================
// Add `delta` to every cell in submatrix `(r1, c1) .. (r2, c2)` in O(1):
//   diff[r1][c1]         += delta
//   diff[r1][c2 + 1]     -= delta
//   diff[r2 + 1][c1]     -= delta
//   diff[r2 + 1][c2 + 1] += delta
// Materialize with a standard 2D prefix sum in O(R * C).

class DiffMatrix2D {
public:
    DiffMatrix2D(size_t rows, size_t cols)
        : rows_(rows),
          cols_(cols),
          diff_(rows + 1, std::vector<long long>(cols + 1, 0)) {}

    void addSubmatrix(size_t r1, size_t c1, size_t r2, size_t c2,
                      long long delta) {
        assert(r1 <= r2 && r2 < rows_ && c1 <= c2 && c2 < cols_);
        diff_[r1][c1] += delta;
        diff_[r1][c2 + 1] -= delta;
        diff_[r2 + 1][c1] -= delta;
        diff_[r2 + 1][c2 + 1] += delta;
    }

    std::vector<std::vector<long long>> build() const {
        std::vector<std::vector<long long>> out(
            rows_, std::vector<long long>(cols_, 0));
        for (size_t r = 0; r < rows_; ++r) {
            for (size_t c = 0; c < cols_; ++c) {
                long long top = (r > 0) ? out[r - 1][c] : 0;
                long long left = (c > 0) ? out[r][c - 1] : 0;
                long long diag = (r > 0 && c > 0) ? out[r - 1][c - 1] : 0;
                out[r][c] = diff_[r][c] + top + left - diag;
            }
        }
        return out;
    }

private:
    size_t rows_;
    size_t cols_;
    std::vector<std::vector<long long>> diff_;
};

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced 1D Range Bonus ===\n";
    // base = {10, 10, 10, 10, 10}, add +5 to [1..3]
    //   diff = [0, +5, 0, 0, -5, 0]
    //   acc  = [0,  5, 5, 5,  0] -> result = {10, 15, 15, 15, 10}
    DifferenceArray1D da(5);
    da.addRange(1, 3, 5);
    auto res = da.applyTo({10, 10, 10, 10, 10});
    std::cout << "  After +5 on [1..3]: ";
    for (long long v : res) std::cout << v << " ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced Arithmetic Ramp (10, +5/step on [1..3]) ===\n";
    // Adds [10, 15, 20] at indices [1..3] -> [0, 10, 15, 20, 0, 0]
    ArithmeticDiffArray ada(6);
    ada.addArithmeticRange(1, 3, 10, 5);
    auto ramp = ada.build();
    std::cout << "  Ramp output: ";
    for (long long v : ramp) std::cout << v << " ";
    std::cout << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    DifferenceArray1D da(5);
    da.addRange(1, 3, 5);
    da.addRange(2, 4, 2);
    assert((da.applyTo({10, 10, 10, 10, 10}) ==
            std::vector<long long>{10, 15, 17, 17, 12}));

    assert(!canServeAllTrips({{2, 1, 5}, {3, 3, 7}}, 4));
    assert(canServeAllTrips({{2, 1, 5}, {3, 3, 7}}, 5));

    // Phase 3 tests: Zero-array & K-bit flips
    assert(canZeroArray({1, 0, 1}, {{0, 2}}));
    assert(!canZeroArray({4, 3, 2, 1}, {{1, 3}, {0, 2}}));
    assert(minKBitFlips({0, 1, 0}, 1) == 2);
    assert(minKBitFlips({1, 1, 0}, 2) == -1);
    assert(minKBitFlips({0, 0, 0, 1, 0, 1, 1, 0}, 3) == 3);

    // Phase 4 tests: ArithmeticDiffArray
    ArithmeticDiffArray ada(6);
    ada.addArithmeticRange(1, 3, 10, 5);
    assert((ada.build() == std::vector<long long>{0, 10, 15, 20, 0, 0}));

    // Phase 5 tests: DiffMatrix2D
    DiffMatrix2D dm(3, 3);
    dm.addSubmatrix(0, 0, 1, 1, 2);
    dm.addSubmatrix(1, 1, 2, 2, 3);
    auto grid = dm.build();
    assert(grid[0][0] == 2 && grid[1][1] == 5 && grid[2][2] == 3 && grid[0][2] == 0);

    std::cout << "\n[PASS] All D09 difference-array assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
