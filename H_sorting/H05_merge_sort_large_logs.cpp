// H5. Merge Sort - Divide & Conquer on Large Logs
// CerebraCare Context: Implement recursive Merge Sort for O(N log N) sorting of patient logs.
// Concepts: Divide and conquer, auxiliary merge
// Target Complexity: O(N log N) time, O(N) space

#include <iostream>
#include <vector>

void merge(std::vector<int>& a, int l, int m, int r) {
    std::vector<int> tmp;
    int i = l, j = m + 1;
    while (i <= m && j <= r) tmp.push_back(a[i] <= a[j] ? a[i++] : a[j++]);
    while (i <= m) tmp.push_back(a[i++]);
    while (j <= r) tmp.push_back(a[j++]);
    for (int k = 0; k < static_cast<int>(tmp.size()); ++k) a[l + k] = tmp[k];
}

void mergeSort(std::vector<int>& a, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(a, l, m);
    mergeSort(a, m + 1, r);
    merge(a, l, m, r);
}

int main() {
    std::vector<int> logs = {9, 4, 7, 2, 8, 5};
    mergeSort(logs, 0, static_cast<int>(logs.size()) - 1);
    for (int x : logs) std::cout << x << " ";
    std::cout << "\n";
    return 0;
}
