// E4. Binary Search - Recursive & Iterative
// CerebraCare Context: Find an exercise ID in a sorted vector using recursive and iterative binary search.
// Concepts: Divide and conquer search
// Target Complexity: O(log N) time

#include <iostream>
#include <vector>

int binarySearchIter(const std::vector<int>& arr, int target) {
    int l = 0, r = static_cast<int>(arr.size()) - 1;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (arr[mid] == target) return mid;
        if (arr[mid] < target) l = mid + 1;
        else r = mid - 1;
    }
    return -1;
}

int main() {
    std::vector<int> ids = {10, 22, 35, 47, 59};
    std::cout << "Index of 35: " << binarySearchIter(ids, 35) << "\n";
    return 0;
}
