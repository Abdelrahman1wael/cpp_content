// H7. Merge Sort - Count Progress Regressions
// CerebraCare Context: Count inversions (later session scored lower than earlier) using Merge Sort.
// Concepts: Inversion counting in merge step
// Target Complexity: O(N log N) time

#include <iostream>
#include <vector>

long long mergeCount(std::vector<int>& a, int l, int m, int r) {
    std::vector<int> tmp;
    long long inv = 0;
    int i = l, j = m + 1;
    while (i <= m && j <= r) {
        if (a[i] <= a[j]) tmp.push_back(a[i++]);
        else { inv += (m - i + 1); tmp.push_back(a[j++]); }
    }
    while (i <= m) tmp.push_back(a[i++]);
    while (j <= r) tmp.push_back(a[j++]);
    for (int k = 0; k < static_cast<int>(tmp.size()); ++k) a[l + k] = tmp[k];
    return inv;
}

long long countInv(std::vector<int>& a, int l, int r) {
    if (l >= r) return 0;
    int m = l + (r - l) / 2;
    return countInv(a, l, m) + countInv(a, m + 1, r) + mergeCount(a, l, m, r);
}

int main() {
    std::vector<int> scores = {8, 5, 9, 4};
    std::cout << "Regressions (inversions): " << countInv(scores, 0, 3) << "\n";
    return 0;
}
