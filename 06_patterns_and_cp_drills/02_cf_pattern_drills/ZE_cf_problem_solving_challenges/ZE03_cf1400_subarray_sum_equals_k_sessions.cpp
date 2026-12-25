// ZE03. [CF ~1400] Subarray Sum Equals K - Exact Therapy Block Count (Problem Solving)
// Problem: Given N session-score deltas (positive or negative) and target K,
//   count the number of contiguous subarrays [L..R] whose sum equals exactly K.
// Key Insight: prefix[R] - prefix[L-1] == K  <=>  prefix[L-1] == prefix[R] - K.
// Complexity: O(N) average time, O(N) space.

#include <cassert>
#include <iostream>
#include <unordered_map>
#include <vector>

long long countSubarraysWithSum(const std::vector<int>& a, long long k) {
    std::unordered_map<long long, long long> freq;
    freq[0] = 1;
    long long pref = 0, ans = 0;
    for (int x : a) {
        pref += x;
        auto it = freq.find(pref - k);
        if (it != freq.end()) ans += it->second;
        freq[pref]++;
    }
    return ans;
}

int main() {
    assert(countSubarraysWithSum({10, 20, -10, 20, 10}, 30) == 3);
    assert(countSubarraysWithSum({5, -5, 5}, 5) == 4);
    std::cout << "ZE03 passed all subarray-sum-K tests.\n";
    return 0;
}
