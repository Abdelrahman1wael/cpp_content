// E5. Binary Search - First Score >= Target
// CerebraCare Context: Find the first session in a sorted log where score >= T.
// Concepts: Lower bound binary search
// Target Complexity: O(log N) time

#include <iostream>
#include <vector>

int firstAtLeast(const std::vector<int>& scores, int target) {
    int l = 0, r = static_cast<int>(scores.size()) - 1, ans = -1;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (scores[mid] >= target) { ans = mid; r = mid - 1; }
        else l = mid + 1;
    }
    return ans;
}

int main() {
    std::vector<int> sortedScores = {40, 55, 70, 70, 85};
    std::cout << "First >= 70 at index: " << firstAtLeast(sortedScores, 70) << "\n";
    return 0;
}
