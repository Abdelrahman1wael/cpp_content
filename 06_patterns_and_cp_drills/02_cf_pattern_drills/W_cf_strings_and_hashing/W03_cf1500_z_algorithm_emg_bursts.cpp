// W03. [CF ~1500] Z-Algorithm - Repeated EMG Burst Prefix Matching
// CerebraCare Problem: Compute the Z-array for a quantized EMG burst string
//   to find all positions where a prefix burst pattern repeats in full.
// Approach: Standard Z-box [L, R] linear-time construction.
// Complexity: O(N) time, O(N) space.

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

std::vector<int> computeZ(const std::string& s) {
    int n = static_cast<int>(s.size());
    std::vector<int> z(n, 0);
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i <= r) z[i] = std::min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }
    return z;
}

int main() {
    std::string pattern = "HLH";
    std::string stream = "HLHLLHLH";
    std::string combined = pattern + "$" + stream;
    auto z = computeZ(combined);

    std::cout << "EMG burst '" << pattern << "' matches at: ";
    for (size_t i = pattern.size() + 1; i < z.size(); ++i) {
        if (z[i] == static_cast<int>(pattern.size())) {
            std::cout << (i - pattern.size() - 1) << " ";
        }
    }
    std::cout << "\n";
    return 0;
}
