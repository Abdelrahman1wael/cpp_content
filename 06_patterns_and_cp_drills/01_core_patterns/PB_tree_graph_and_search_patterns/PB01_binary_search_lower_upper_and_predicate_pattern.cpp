// PATTERN PB01: Binary Search (Lower/Upper Bound & Monotonic Predicate)
// When to Use:
//   - Standard: Searching sorted motor scores or counting elements in [L, R].
//   - Predicate BS: Minimizing/maximizing a parameter (speed, fatigue cap, rest gap)
//     where check(x) is monotonic (false..false..true..true).
// Complexity: O(log N) or O(N log(Range)).

#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>

// Pattern A: Generic Monotonic Predicate Binary Search (first true in [lo, hi])
long long firstTrue(long long lo, long long hi, const std::function<bool(long long)>& pred) {
    long long ans = hi + 1;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (pred(mid)) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return ans;
}

// Pattern B: Count sorted elements within inclusive range [lowVal, highVal]
size_t countInRange(const std::vector<int>& sorted, int lowVal, int highVal) {
    auto itLo = std::lower_bound(sorted.begin(), sorted.end(), lowVal);
    auto itHi = std::upper_bound(sorted.begin(), sorted.end(), highVal);
    return static_cast<size_t>(std::max<std::ptrdiff_t>(0, itHi - itLo));
}

int main() {
    std::vector<int> scores = {62, 68, 74, 78, 82, 88, 93};
    std::cout << "Patients in target [70..85]: " << countInRange(scores, 70, 85) << "\n";

    // Find minimum daily step goal x such that 7 * x >= 3500 weekly steps
    long long minDaily = firstTrue(1, 1000, [](long long x) { return 7 * x >= 3500; });
    std::cout << "Minimum daily step goal: " << minDaily << "\n";
    return 0;
}
