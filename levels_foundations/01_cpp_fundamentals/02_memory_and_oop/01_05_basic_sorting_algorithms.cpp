// ============================================================================
// 01_05. Basic Sorting Algorithms & Cohort Ranking Utilities
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Quadratic Sorts (O(N^2))
//     Phase 1: Bubble Sort (with Early-Exit Optimization)
//     Phase 2: Selection Sort (Minimum-Selection Swaps)
//     Phase 3: Insertion Sort (Great for Small or Nearly-Sorted Arrays)
//
//   LEVEL 2 — Divide & Conquer (O(N log N)) & Ranking Services
//     Phase 4: Quick Sort (Pivot Partitioning)
//     Phase 5: Top-K Extraction, Median & Monotonicity Helpers
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Bubble / Selection / Insertion : O(N^2) worst; Bubble/Insertion O(N) best
//   - Quick Sort                     : O(N log N) average, O(N^2) worst
// ============================================================================

#include <cassert>  // assert()
#include <iostream> // std::cout
#include <utility>  // std::swap
#include <vector>   // std::vector

// ============================================================================
// LEVEL 1 — QUADRATIC SORTS (O(N^2))
// ============================================================================

void bubbleSort(std::vector<int> &arr) {
  int n = static_cast<int>(arr.size());
  for (int i = 0; i < n; ++i) {
    bool swapped = false;
    for (int j = 0; j + 1 < n - i; ++j) {
      if (arr[j] > arr[j + 1]) {
        std::swap(arr[j], arr[j + 1]);
        swapped = true;
      }
    }
    if (!swapped)
      break; // Already sorted -> O(N) early exit!
  }
}

void selectionSort(std::vector<int> &arr) {
  int n = static_cast<int>(arr.size());
  for (int i = 0; i < n; ++i) {
    int minIdx = i;
    for (int j = i + 1; j < n; ++j) {
      if (arr[j] < arr[minIdx])
        minIdx = j;
    }
    std::swap(arr[i], arr[minIdx]);
  }
}

void insertionSort(std::vector<int> &arr) {
  int n = static_cast<int>(arr.size());
  for (int i = 1; i < n; ++i) {
    int key = arr[i];
    int j = i - 1;
    while (j >= 0 && arr[j] > key) {
      arr[j + 1] = arr[j];
      --j;
    }
    arr[j + 1] = key;
  }
}

// ============================================================================
// LEVEL 2 — QUICK SORT & RANKING SERVICES
// ============================================================================

std::vector<int> quickSort(const std::vector<int> &arr) {
  if (arr.size() <= 1)
    return arr;
  int pivot = arr[arr.size() / 2];
  std::vector<int> left, middle, right;
  for (int x : arr) {
    if (x < pivot)
      left.push_back(x);
    else if (x == pivot)
      middle.push_back(x);
    else
      right.push_back(x);
  }
  auto sl = quickSort(left);
  auto sr = quickSort(right);
  sl.insert(sl.end(), middle.begin(), middle.end());
  sl.insert(sl.end(), sr.begin(), sr.end());
  return sl;
}

std::vector<int> topKScores(const std::vector<int> &scores, size_t k) {
  auto sorted = quickSort(scores);
  std::vector<int> top;
  for (size_t i = 0; i < k && i < sorted.size(); ++i) {
    top.push_back(sorted[sorted.size() - 1 - i]);
  }
  return top;
}

double computeMedian(const std::vector<int> &scores) {
  if (scores.empty())
    return 0.0;
  auto sorted = quickSort(scores);
  size_t n = sorted.size();
  return (n % 2 == 0) ? (sorted[n / 2 - 1] + sorted[n / 2]) / 2.0
                      : static_cast<double>(sorted[n / 2]);
}

bool isNonDecreasing(const std::vector<int> &seq) {
  for (size_t i = 1; i < seq.size(); ++i) {
    if (seq[i] < seq[i - 1])
      return false;
  }
  return true;
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of `insertionSort` on `[8, 3, 5, 2]`:
//   - Start: [8 | 3, 5, 2]  (left of '|' is sorted)
//   - i = 1, key = 3: 8 > 3 -> shift 8 right -> [3, 8 | 5, 2]
//   - i = 2, key = 5: 8 > 5 -> shift 8 right; 3 <= 5 stop -> [3, 5, 8 | 2]
//   - i = 3, key = 2: shift 8, 5, 3 right -> [2, 3, 5, 8]
// ============================================================================

void runTracedSortingTests() {
  std::cout << "\n--- [Level 2 | Phase 6] Traced Sorting Tests ---\n";
  std::vector<int> base = {82, 67, 91, 74, 69, 88};
  std::vector<int> expected = {67, 69, 74, 82, 88, 91};

  auto a = base;
  bubbleSort(a);
  assert(a == expected);
  auto b = base;
  selectionSort(b);
  assert(b == expected);
  auto c = base;
  insertionSort(c);
  assert(c == expected);
  auto d = quickSort(base);
  assert(d == expected);

  assert((topKScores(base, 3) == std::vector<int>{91, 88, 82}));
  assert(computeMedian(base) == 78.0); // (74 + 82) / 2
  assert(isNonDecreasing(expected) == true);
  assert(isNonDecreasing(base) == false);

  std::cout << "All 4 sorting algorithms & ranking assertions passed!\n";
}

int main() {
  std::cout << "====================================================\n";
  std::cout << " 01_05: Basic Sorting & Ranking (2 Levels)\n";
  std::cout << "====================================================\n";

  runTracedSortingTests();
  return 0;
}
