// H5. Merge Sort - Large Clinical Logs & Inversion Count (Simple -> Medium -> Hard)
// Problem Solving: Sort large therapy logs in guaranteed O(N log N) worst-case
//   time and count inversions (how far a patient's progress is from monotonic).
// Complexity: O(N log N) time, O(N) auxiliary space.

#include <cassert>
#include <iostream>
#include <vector>

long long mergeAndCount(std::vector<int>& a, int l, int mid, int r) {
    std::vector<int> tmp;
    tmp.reserve(r - l + 1);
    int i = l, j = mid + 1;
    long long inv = 0;
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) {
            tmp.push_back(a[i++]);
        } else {
            inv += (mid - i + 1);
            tmp.push_back(a[j++]);
        }
    }
    while (i <= mid) tmp.push_back(a[i++]);
    while (j <= r) tmp.push_back(a[j++]);
    for (int k = 0; k < static_cast<int>(tmp.size()); ++k) a[l + k] = tmp[k];
    return inv;
}

long long mergeSortCountInversions(std::vector<int>& a, int l, int r) {
    if (l >= r) return 0;
    int mid = l + (r - l) / 2;
    long long inv = mergeSortCountInversions(a, l, mid);
    inv += mergeSortCountInversions(a, mid + 1, r);
    inv += mergeAndCount(a, l, mid, r);
    return inv;
}

int main() {
    std::vector<int> scores = {84, 72, 90, 68};
    long long inv = mergeSortCountInversions(scores, 0, static_cast<int>(scores.size()) - 1);
    assert(inv == 4);
    assert((scores == std::vector<int>{68, 72, 84, 90}));
    std::cout << "H05 passed merge sort & inversion count tests (inversions=" << inv << ").\n";
    return 0;
}
