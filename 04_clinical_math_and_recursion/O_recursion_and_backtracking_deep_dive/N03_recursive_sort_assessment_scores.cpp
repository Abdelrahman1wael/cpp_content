// K03. Recursive Array Sorting - Motor Assessment Ranking
// CerebraCare Context: Sort patient motor-assessment scores recursively by
//   reducing the problem size by 1 and inserting the last element in order.
// Concepts: Structural recursion, recursive insert into sorted prefix
// Target Complexity: O(N^2) time, O(N) call-stack space

#include <iostream>
#include <vector>

void insertSortedRecursive(std::vector<int>& arr, int val) {
    if (arr.empty() || arr.back() <= val) {
        arr.push_back(val);
        return;
    }
    int last = arr.back();
    arr.pop_back();
    insertSortedRecursive(arr, val);
    arr.push_back(last);
}

void sortArrayRecursive(std::vector<int>& arr) {
    if (arr.size() <= 1) return;
    int last = arr.back();
    arr.pop_back();
    sortArrayRecursive(arr);
    insertSortedRecursive(arr, last);
}

int main() {
    std::vector<int> scores = {84, 69, 92, 73, 78};
    sortArrayRecursive(scores);
    std::cout << "Recursively sorted motor scores: ";
    for (int s : scores) std::cout << s << " ";
    std::cout << "\n";
    return 0;
}
