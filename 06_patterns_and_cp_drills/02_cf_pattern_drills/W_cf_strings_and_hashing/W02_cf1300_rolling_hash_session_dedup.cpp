// W02. [CF ~1300] Polynomial Rolling Hash - Duplicate Sensor Log Detection
// CerebraCare Problem: Given N therapy session log strings, count how many
//   unique activity signatures exist using 64-bit polynomial rolling hashes.
// Approach: Compute prefix/full rolling hash mod 1e9+7 and deduplicate via sort/set.
// Complexity: O(totalChars + N log N) time, O(N) space.

#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

long long polyHash(const std::string& s) {
    const long long base = 131;
    const long long mod = 1000000007LL;
    long long h = 0;
    for (unsigned char c : s) {
        h = (h * base + c) % mod;
    }
    return h;
}

int main() {
    std::vector<std::string> logs = {
        "GAIT-45-II", "OT-30-I", "GAIT-45-II", "BAL-20-III", "OT-30-I"
    };
    std::unordered_set<long long> uniqueHashes;
    for (const auto& s : logs) uniqueHashes.insert(polyHash(s));

    std::cout << "Unique session signatures: " << uniqueHashes.size() << "\n";
    return 0;
}
