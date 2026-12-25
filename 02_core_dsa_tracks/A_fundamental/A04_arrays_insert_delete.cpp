// A4. Arrays - Insert and Delete at Index
// CerebraCare Context: Insert and delete exercise IDs in a fixed-capacity array by shifting elements.
// Concepts: Contiguous array shifting, bounds checking
// Target Complexity: O(N) time, O(1) space

#include <iostream>

bool insertAt(int arr[], int& size, int cap, int pos, int val) {
    if (size >= cap || pos < 0 || pos > size) return false;
    for (int i = size; i > pos; --i) arr[i] = arr[i - 1];
    arr[pos] = val;
    ++size;
    return true;
}

bool deleteAt(int arr[], int& size, int pos) {
    if (pos < 0 || pos >= size) return false;
    for (int i = pos; i < size - 1; ++i) arr[i] = arr[i + 1];
    --size;
    return true;
}

int main() {
    int exercises[10] = {10, 20, 30, 40};
    int size = 4;
    insertAt(exercises, size, 10, 2, 25);
    deleteAt(exercises, size, 0);
    for (int i = 0; i < size; ++i) std::cout << exercises[i] << " ";
    std::cout << "\n";
    return 0;
}
