// ============================================================================
// 05. Python & Java Idiom Pipelines in C++17 — Deep Guide
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Python Built-in & Comprehension Idioms
//     Phase 1: `pythonZip(a, b)` & `pythonEnumerate(items, start)`
//     Phase 2: `dictGetOrDefault()` (Safe Non-Inserting Map Lookup)
//     Phase 3: `pythonCounter()` (`collections.Counter` Frequency Map)
//
//   LEVEL 2 — Java Stream & Summary Statistics Idioms
//     Phase 4: `javaStreamFilterAndDouble()` (`stream().filter().map()`)
//     Phase 5: `IntSummaryStatistics` & `computeSummaryStats()`
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Zip / Enumerate / Counter / Stream / Summary : O(N) time
//   - dictGetOrDefault                             : O(1) average lookup
// ============================================================================

#include <algorithm>     // std::min, std::min_element, std::max_element
#include <cassert>       // assert()
#include <iostream>      // std::cout
#include <numeric>       // std::accumulate
#include <string>        // std::string
#include <unordered_map> // std::unordered_map
#include <utility>       // std::pair
#include <vector>        // std::vector

// ============================================================================
// LEVEL 1 — PYTHON IDIOMS IN C++17
// ============================================================================

template <typename A, typename B>
std::vector<std::pair<A, B>> pythonZip(const std::vector<A>& a, const std::vector<B>& b) {
    std::vector<std::pair<A, B>> out;
    size_t n = std::min(a.size(), b.size());
    out.reserve(n);
    for (size_t i = 0; i < n; ++i) out.emplace_back(a[i], b[i]);
    return out;
}

template <typename T>
std::vector<std::pair<size_t, T>> pythonEnumerate(const std::vector<T>& items, size_t start = 0) {
    std::vector<std::pair<size_t, T>> out;
    out.reserve(items.size());
    for (size_t i = 0; i < items.size(); ++i) out.emplace_back(start + i, items[i]);
    return out;
}

// IMPORTANT: Never use `map[key]` for read-only lookups!
// `map[key]` silently INSERTS a default-constructed entry if `key` is missing.
// Use `find(key)` instead so missing keys never mutate the map.
template <typename K, typename V>
V dictGetOrDefault(const std::unordered_map<K, V>& dict, const K& key, const V& fallback) {
    auto it = dict.find(key);
    return (it != dict.end()) ? it->second : fallback;
}

template <typename T>
std::unordered_map<T, int> pythonCounter(const std::vector<T>& items) {
    std::unordered_map<T, int> counts;
    for (const auto& item : items) counts[item]++;
    return counts;
}

// ============================================================================
// LEVEL 2 — JAVA STREAM & SUMMARY STATISTICS IDIOMS
// ============================================================================

std::vector<int> javaStreamFilterAndDouble(const std::vector<int>& nums, int minVal) {
    std::vector<int> result;
    for (int x : nums) {
        if (x >= minVal) result.push_back(x * 2);
    }
    return result;
}

struct IntSummaryStatistics {
    size_t count = 0;
    long long sum = 0;
    int minVal = 0;
    int maxVal = 0;
    double average = 0.0;
};

IntSummaryStatistics computeSummaryStats(const std::vector<int>& nums) {
    if (nums.empty()) return {};
    long long sum = std::accumulate(nums.begin(), nums.end(), 0LL);
    int mn = *std::min_element(nums.begin(), nums.end());
    int mx = *std::max_element(nums.begin(), nums.end());
    return {nums.size(), sum, mn, mx,
            static_cast<double>(sum) / static_cast<double>(nums.size())};
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of `pythonCounter({"A", "B", "A"})` + `dictGetOrDefault(freq, "Z", 0)`:
//   1. "A" -> freq["A"] = 1
//   2. "B" -> freq["B"] = 1
//   3. "A" -> freq["A"] = 2
//   4. `dictGetOrDefault(freq, "Z", 0)` calls `freq.find("Z")`:
//      - Returns `freq.end()`, so returns `0` WITHOUT adding `"Z"` to `freq`!
//      - `freq.size()` remains 2!
// ============================================================================

int main() {
    std::cout << "=== 05: Python & Java Idiom Pipelines (2 Levels) ===\n";

    auto zipped = pythonZip(std::vector<std::string>{"Alice", "Bob"}, std::vector<int>{85, 92});
    assert(zipped[0].first == "Alice" && zipped[0].second == 85);

    auto enumd = pythonEnumerate(std::vector<std::string>{"X", "Y"}, 1);
    assert(enumd[1].first == 2 && enumd[1].second == "Y");

    auto freq = pythonCounter(std::vector<std::string>{"A", "B", "A"});
    assert((dictGetOrDefault<std::string, int>(freq, "A", 0) == 2));
    assert((dictGetOrDefault<std::string, int>(freq, "Z", 0) == 0));
    assert(freq.size() == 2); // Safe lookup did not insert "Z"

    assert((javaStreamFilterAndDouble({3, 10, 5, 12}, 10) == std::vector<int>{20, 24}));
    auto stats = computeSummaryStats({10, 20, 30, 40});
    assert(stats.count == 4 && stats.sum == 100 && stats.minVal == 10 &&
           stats.maxVal == 40 && stats.average == 25.0);

    std::cout << "All Python & Java idiom assertions passed!\n";
    return 0;
}
