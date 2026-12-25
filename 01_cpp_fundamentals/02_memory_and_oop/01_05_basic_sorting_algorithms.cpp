// 01_05. Basic Sorting & Cohort Ranking Services
// CerebraCare Context: Compare Bubble, Selection, Insertion, and Quick Sort,
//   and provide top-K ranking, median extraction, and monotonicity check services.
// Concepts: O(N^2) vs O(N log N) sorting, clinical ranking services
// Target Complexity: Quick Sort O(N log N) avg, Bubble/Selection/Insertion O(N^2)

#include <iostream>
#include <utility>
#include <vector>

void bubbleSort(std::vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    for (int i = 0; i < n; ++i) {
        bool swapped = false;
        for (int j = 0; j + 1 < n - i; ++j) {
            if (arr[j] > arr[j + 1]) { std::swap(arr[j], arr[j + 1]); swapped = true; }
        }
        if (!swapped) break;
    }
}

std::vector<int> quickSort(const std::vector<int>& arr) {
    if (arr.size() <= 1) return arr;
    int pivot = arr[arr.size() / 2];
    std::vector<int> left, middle, right;
    for (int x : arr) {
        if (x < pivot) left.push_back(x);
        else if (x == pivot) middle.push_back(x);
        else right.push_back(x);
    }
    auto sl = quickSort(left);
    auto sr = quickSort(right);
    sl.insert(sl.end(), middle.begin(), middle.end());
    sl.insert(sl.end(), sr.begin(), sr.end());
    return sl;
}

// --- New Clinical Services ---

std::vector<int> topKScoresService(const std::vector<int>& scores, size_t k) {
    auto sorted = quickSort(scores);
    std::vector<int> topK;
    for (size_t i = 0; i < k && i < sorted.size(); ++i) {
        topK.push_back(sorted[sorted.size() - 1 - i]);
    }
    return topK;
}

double computeCohortMedianService(const std::vector<int>& scores) {
    if (scores.empty()) return 0.0;
    auto sorted = quickSort(scores);
    size_t n = sorted.size();
    return (n % 2 == 0) ? (sorted[n / 2 - 1] + sorted[n / 2]) / 2.0
                        : static_cast<double>(sorted[n / 2]);
}

bool isProgressNonDecreasingService(const std::vector<int>& chronologicalScores) {
    for (size_t i = 1; i < chronologicalScores.size(); ++i) {
        if (chronologicalScores[i] < chronologicalScores[i - 1]) return false;
    }
    return true;
}

int main() {
    std::vector<int> scores = {82, 67, 91, 74, 69, 88};
    std::cout << "Cohort Median Score: " << computeCohortMedianService(scores) << "\n";
    std::cout << "Top-3 Scores       : ";
    for (int s : topKScoresService(scores, 3)) std::cout << s << " ";
    std::cout << "\nWeekly progress monotonic? "
              << (isProgressNonDecreasingService({68, 72, 75, 81}) ? "Yes" : "No") << "\n";
    return 0;
}
