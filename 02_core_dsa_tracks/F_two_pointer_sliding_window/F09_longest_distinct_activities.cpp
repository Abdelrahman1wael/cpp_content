// F9. Sliding Window - Longest Distinct Activity Streak
// CerebraCare Context: Find the longest substring of activity codes without repeating types.
// Concepts: Last-seen index tracking
// Target Complexity: O(N) time

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

int main() {
    std::string seq = "ABCBDA";
    std::vector<int> last(256, -1);
    int l = 0, best = 0;
    for (int r = 0; r < static_cast<int>(seq.size()); ++r) {
        if (last[seq[r]] >= l) l = last[seq[r]] + 1;
        last[seq[r]] = r;
        best = std::max(best, r - l + 1);
    }
    std::cout << "Longest distinct streak: " << best << "\n";
    return 0;
}
