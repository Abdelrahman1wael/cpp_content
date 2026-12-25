// PATTERN PA03: Prefix Sum & Difference Array (Static Range Query & Range Update)
// When to Use:
//   - Prefix Sum: Many O(1) range-sum queries [L, R] on immutable arrays.
//   - Difference Array: Many O(1) range-add updates [L, R] += delta, then 1 linear build.
// Complexity: O(N) build, O(1) per query or range update.

#include <iostream>
#include <vector>

class PrefixSumPattern {
private:
    std::vector<long long> pref;
public:
    explicit PrefixSumPattern(const std::vector<int>& a) : pref(a.size() + 1, 0) {
        for (size_t i = 0; i < a.size(); ++i) pref[i + 1] = pref[i] + a[i];
    }
    long long rangeSum(size_t l, size_t r) const {
        return (l > r || r + 1 >= pref.size()) ? 0 : (pref[r + 1] - pref[l]);
    }
};

class DifferenceArrayPattern {
private:
    std::vector<long long> diff;
public:
    explicit DifferenceArrayPattern(size_t n) : diff(n + 1, 0) {}

    void addRange(size_t l, size_t r, long long delta) {
        if (l <= r && r + 1 < diff.size()) {
            diff[l] += delta;
            diff[r + 1] -= delta;
        }
    }

    std::vector<long long> materialize() const {
        std::vector<long long> out(diff.size() - 1, 0);
        long long acc = 0;
        for (size_t i = 0; i < out.size(); ++i) {
            acc += diff[i];
            out[i] = acc;
        }
        return out;
    }
};

int main() {
    PrefixSumPattern ps({30, 45, 40, 50, 35});
    std::cout << "Minutes [Day 1..3]: " << ps.rangeSum(1, 3) << "\n";

    DifferenceArrayPattern diff(5);
    diff.addRange(1, 3, 10); // +10 min therapy bonus for Days 1..3
    diff.addRange(2, 4, 5);  // +5 min bonus for Days 2..4
    std::cout << "Applied bonuses: ";
    for (long long v : diff.materialize()) std::cout << v << " ";
    std::cout << "\n";
    return 0;
}
