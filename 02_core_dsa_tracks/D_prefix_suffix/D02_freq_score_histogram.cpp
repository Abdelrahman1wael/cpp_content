// D2. Frequency Array - Score Histogram
// CerebraCare Context: Count occurrences of integer scores 0..10 and print a star histogram.
// Concepts: Counting array, histogram formatting
// Target Complexity: O(N) time

#include <iostream>
#include <vector>
#include <string>

int main() {
    std::vector<int> scores = {5, 8, 6, 8, 9, 8, 7, 6};
    int freq[11] = {0};
    for (int s : scores) freq[s]++;
    for (int s = 5; s <= 10; ++s) {
        std::cout << s << ": " << std::string(freq[s], '*') << "\n";
    }
    return 0;
}
