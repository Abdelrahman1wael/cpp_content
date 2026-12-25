// H6. Merge Sort - Multi-Key Tie-Breaking
// CerebraCare Context: Sort records by score descending, breaking ties by completion time ascending.
// Concepts: Multi-key merge comparator
// Target Complexity: O(N log N) time

#include <iostream>
#include <vector>

struct Rec { int score; int timeSec; };

bool comesFirst(const Rec& a, const Rec& b) {
    if (a.score != b.score) return a.score > b.score;
    return a.timeSec <= b.timeSec;
}

void mergeSort(std::vector<Rec>& a, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(a, l, m);
    mergeSort(a, m + 1, r);
    std::vector<Rec> tmp;
    int i = l, j = m + 1;
    while (i <= m && j <= r) tmp.push_back(comesFirst(a[i], a[j]) ? a[i++] : a[j++]);
    while (i <= m) tmp.push_back(a[i++]);
    while (j <= r) tmp.push_back(a[j++]);
    for (int k = 0; k < static_cast<int>(tmp.size()); ++k) a[l + k] = tmp[k];
}

int main() {
    std::vector<Rec> v = {{85, 40}, {90, 50}, {85, 25}};
    mergeSort(v, 0, static_cast<int>(v.size()) - 1);
    for (const auto& r : v) std::cout << r.score << " (" << r.timeSec << "s)\n";
    return 0;
}
