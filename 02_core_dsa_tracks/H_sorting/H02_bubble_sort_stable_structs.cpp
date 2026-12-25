// H2. Bubble Sort - Stable Sort of Patient Structs
// CerebraCare Context: Sort Patient records descending by score while preserving tie order.
// Concepts: Sorting stability
// Target Complexity: O(N^2) time

#include <iostream>
#include <vector>
#include <string>
#include <utility>

struct Patient { std::string name; int score; };

int main() {
    std::vector<Patient> v = {{"Ali", 80}, {"Maya", 90}, {"Sara", 80}};
    for (size_t i = 0; i + 1 < v.size(); ++i)
        for (size_t j = 0; j + 1 < v.size() - i; ++j)
            if (v[j].score < v[j + 1].score) std::swap(v[j], v[j + 1]);
    for (const auto& p : v) std::cout << p.name << ": " << p.score << "\n";
    return 0;
}
