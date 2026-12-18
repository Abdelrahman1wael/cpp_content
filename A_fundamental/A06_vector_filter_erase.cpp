// A6. Vector - Filtering and Erasure
// CerebraCare Context: Remove inactive rehabilitation exercises using the erase-remove idiom.
// Concepts: std::remove_if, vector::erase
// Target Complexity: O(N) time, O(1) space

#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

struct Exercise {
    std::string name;
    bool active;
};

int main() {
    std::vector<Exercise> list = {{"Maze", true}, {"OldQuiz", false}, {"Memory", true}};
    list.erase(std::remove_if(list.begin(), list.end(),
                              [](const Exercise& e) { return !e.active; }),
               list.end());
    for (const auto& e : list) std::cout << e.name << "\n";
    return 0;
}
