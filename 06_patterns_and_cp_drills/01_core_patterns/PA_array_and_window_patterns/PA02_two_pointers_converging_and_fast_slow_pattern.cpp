// PATTERN PA02: Two Pointers (Converging Ends & Fast/Slow Runner)
// When to Use:
//   - Converging: Sorted arrays (pairing morning/afternoon sessions, 2-sum, palindrome/symmetry).
//   - Fast/Slow: In-place deduplication, partitioning, or linked-list cycle/middle detection.
// Complexity: O(N) time, O(1) extra space.

#include <iostream>
#include <utility>
#include <vector>

// Pattern A: Converging Two Pointers on Sorted Array
bool findTargetPair(const std::vector<int>& sorted, int target, std::pair<int, int>& out) {
    int l = 0, r = static_cast<int>(sorted.size()) - 1;
    while (l < r) {
        int sum = sorted[l] + sorted[r];
        if (sum == target) { out = {sorted[l], sorted[r]}; return true; }
        if (sum < target) ++l;
        else --r;
    }
    return false;
}

// Pattern B: Fast/Slow Writer-Reader In-Place Filter / Deduplicate
size_t deduplicateSorted(std::vector<int>& sorted) {
    if (sorted.empty()) return 0;
    size_t write = 1;
    for (size_t read = 1; read < sorted.size(); ++read) {
        if (sorted[read] != sorted[write - 1]) {
            sorted[write++] = sorted[read];
        }
    }
    sorted.resize(write);
    return write;
}

int main() {
    std::vector<int> scores = {65, 65, 72, 72, 78, 84};
    deduplicateSorted(scores);
    std::pair<int, int> pairOut;
    if (findTargetPair(scores, 150, pairOut)) {
        std::cout << "Target 150 pair: " << pairOut.first << " + " << pairOut.second << "\n";
    }
    return 0;
}
