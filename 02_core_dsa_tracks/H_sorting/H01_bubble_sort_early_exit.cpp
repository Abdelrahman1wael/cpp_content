// H1. Bubble Sort - Early Exit, Cocktail Shaker & Pass Telemetry (Simple -> Medium -> Hard)
// CerebraCare Context: Sort daily motor-assessment scores, track swap counts
//   to detect nearly-sorted progress, and optimize with bidirectional cocktail sort.
// Concepts: Early-exit bubble sort, swap instrumentation, cocktail shaker sort
// Target Complexity: O(N^2) worst, O(N) best on sorted sequences

#include <iostream>
#include <utility>
#include <vector>

// [SIMPLE] Standard early-exit bubble sort
void bubbleSortEarlyExit(std::vector<int>& a) {
    for (size_t i = 0; i + 1 < a.size(); ++i) {
        bool swapped = false;
        for (size_t j = 0; j + 1 < a.size() - i; ++j) {
            if (a[j] > a[j + 1]) {
                std::swap(a[j], a[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

// [MEDIUM] Return total swaps performed (measures disorder in patient scores)
int countBubbleSwaps(std::vector<int> a) {
    int swaps = 0;
    for (size_t i = 0; i + 1 < a.size(); ++i) {
        bool swapped = false;
        for (size_t j = 0; j + 1 < a.size() - i; ++j) {
            if (a[j] > a[j + 1]) {
                std::swap(a[j], a[j + 1]);
                ++swaps;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
    return swaps;
}

// [HARD] Bidirectional Cocktail Shaker Sort (handles "turtles" at array end faster)
void cocktailShakerSort(std::vector<int>& a) {
    if (a.empty()) return;
    size_t start = 0, end = a.size() - 1;
    bool swapped = true;
    while (swapped) {
        swapped = false;
        for (size_t i = start; i < end; ++i) {
            if (a[i] > a[i + 1]) { std::swap(a[i], a[i + 1]); swapped = true; }
        }
        if (!swapped) break;
        --end;
        swapped = false;
        for (size_t i = end; i > start; --i) {
            if (a[i - 1] > a[i]) { std::swap(a[i - 1], a[i]); swapped = true; }
        }
        ++start;
    }
}

int main() {
    std::vector<int> scores = {78, 65, 84, 71, 90, 62};
    std::cout << "Disorder swaps: " << countBubbleSwaps(scores) << "\n";

    cocktailShakerSort(scores);
    std::cout << "Sorted motor scores: ";
    for (int s : scores) std::cout << s << " ";
    std::cout << "\n";
    return 0;
}
