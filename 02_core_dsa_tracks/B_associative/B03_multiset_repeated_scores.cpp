// B3. Multiset - Repeated Score Distribution
// CerebraCare Context: Track repeated exercise scores, count occurrences, and erase only one instance.
// Concepts: std::multiset, count, erase(iterator)
// Target Complexity: O(log N) erase by iterator

#include <iostream>
#include <set>

int main() {
    std::multiset<int> scores = {7, 9, 7, 8, 7};
    std::cout << "Count of 7: " << scores.count(7) << "\n";
    auto it = scores.find(7);
    if (it != scores.end()) scores.erase(it); // remove only one 7
    std::cout << "Count of 7 after single erase: " << scores.count(7) << "\n";
    return 0;
}
