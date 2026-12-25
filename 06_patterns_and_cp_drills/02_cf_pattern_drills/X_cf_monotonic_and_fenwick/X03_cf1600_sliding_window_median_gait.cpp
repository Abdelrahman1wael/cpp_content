// X03. [CF ~1600] Sliding Window Median - Gait Cadence Smoothing
// CerebraCare Problem: Smooth noisy wearable gait-cadence readings by computing
//   the exact median of every contiguous K-sample window.
// Approach: Two balanced std::multisets (low half & high half).
// Complexity: O(N log K) time, O(K) space.

#include <iostream>
#include <set>
#include <vector>

std::vector<double> slidingWindowMedian(const std::vector<int>& a, int k) {
    std::multiset<int> low, high;
    auto rebalance = [&]() {
        while (low.size() > high.size() + 1) {
            high.insert(*low.rbegin());
            low.erase(std::prev(low.end()));
        }
        while (high.size() > low.size()) {
            low.insert(*high.begin());
            high.erase(high.begin());
        }
    };

    std::vector<double> medians;
    for (int i = 0; i < static_cast<int>(a.size()); ++i) {
        if (low.empty() || a[i] <= *low.rbegin()) low.insert(a[i]);
        else high.insert(a[i]);
        rebalance();

        if (i >= k) {
            int out = a[i - k];
            auto itLow = low.find(out);
            if (itLow != low.end()) low.erase(itLow);
            else high.erase(high.find(out));
            rebalance();
        }

        if (i >= k - 1) {
            double med = (k % 2 == 1)
                             ? static_cast<double>(*low.rbegin())
                             : (*low.rbegin() + *high.begin()) / 2.0;
            medians.push_back(med);
        }
    }
    return medians;
}

int main() {
    std::vector<int> cadence = {72, 95, 74, 76, 80, 120, 78};
    std::cout << "Smoothed 3-sample cadence medians: ";
    for (double m : slidingWindowMedian(cadence, 3)) std::cout << m << " ";
    std::cout << "\n";
    return 0;
}
