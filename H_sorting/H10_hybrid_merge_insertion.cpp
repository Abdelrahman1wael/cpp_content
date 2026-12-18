// H10. Hybrid Pattern - Merge Sort + Insertion Sort Cutoff
// CerebraCare Context: Switch to Insertion Sort when subarray size <= 16 inside Merge Sort.
// Concepts: Hybrid divide-and-conquer optimization
// Target Complexity: O(N log N) time

#include <iostream>
#include <vector>

void insertionRange(std::vector<int>& a, int l, int r) {
    for (int i = l + 1; i <= r; ++i) {
        int key = a[i], j = i - 1;
        while (j >= l && a[j] > key) { a[j + 1] = a[j]; --j; }
        a[j + 1] = key;
    }
}

void hybridMergeSort(std::vector<int>& a, int l, int r) {
    if (r - l + 1 <= 16) { insertionRange(a, l, r); return; }
    int m = l + (r - l) / 2;
    hybridMergeSort(a, l, m);
    hybridMergeSort(a, m + 1, r);
    std::vector<int> tmp;
    int i = l, j = m + 1;
    while (i <= m && j <= r) tmp.push_back(a[i] <= a[j] ? a[i++] : a[j++]);
    while (i <= m) tmp.push_back(a[i++]);
    while (j <= r) tmp.push_back(a[j++]);
    for (int k = 0; k < static_cast<int>(tmp.size()); ++k) a[l + k] = tmp[k];
}

int main() {
    std::vector<int> v = {9, 3, 7, 1, 8, 2, 6, 4, 5};
    hybridMergeSort(v, 0, static_cast<int>(v.size()) - 1);
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";
    return 0;
}
