// ============================================================================
// O01. Complete Python & STL Built-in Functions Reference (C++17)
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — String, Regex & Math Built-in Functions
//     Phase 1: String Construction, Indent, Substring, Compare & Regex Replace
//     Phase 2: Math Functions (<cmath>: trig, log2, remainder, nextafter,
//     INFINITY) Phase 3: Numeric & Type Conversion Built-ins (stoi, to_string,
//     clamp, gcd, lcm)
//
//   LEVEL 2 — Container, Iterator & Pythonic Data Pipelines
//     Phase 4: Array/Vector Built-ins (sort, binary_search, lower/upper_bound,
//     resize, 2D matrix) Phase 5: Missing STL Gems (iota, unique, rotate) &
//     Pythonic Helpers (zip, enumerate, Counter) Phase 6: Step-by-Step
//     Comment-Traced Walkthrough & Assertion Self-Tests
// ============================================================================

#include <algorithm> // sort, binary_search, lower_bound, upper_bound, clamp, unique, rotate, transform, copy_if
#include <cassert>   // assert()
#include <cctype>    // toupper, tolower, isspace
#include <cmath> // acos, asin, atan, cbrt, ceil, cos, cosh, exp, expm1, floor, log2, hypot, remainder, log, log10, log1p, nextafter, INFINITY
#include <iostream> // std::cout
#include <iterator> // std::back_inserter
#include <numeric>  // std::accumulate, std::iota, std::gcd, std::lcm
#include <regex> // std::regex, std::regex_match, std::regex_replace, format_first_only
#include <set>           // std::set
#include <sstream>       // std::stringstream, std::ostringstream
#include <string>        // std::string, std::stoi, std::to_string, std::getline
#include <unordered_map> // std::unordered_map
#include <utility>       // std::pair
#include <vector>        // std::vector

// ============================================================================
// LEVEL 1 — STRINGS, REGEX, MATH & NUMERIC BUILT-INS
// ============================================================================

std::string pythonStrip(const std::string &s) {
  size_t start = 0;
  while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start])))
    ++start;
  size_t end = s.size();
  while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1])))
    --end;
  return s.substr(start, end - start);
}

void demonstrateStringAndRegexBuiltins() {
  std::cout << "\n--- [Level 1 | Phase 1] String & Regex Built-ins ---\n";
  std::string str = "hello";
  std::stringstream ss;
  ss << "Hello, " << "world" << "!";
  std::string formatted = ss.str();

  std::vector<char> chars(str.begin(), str.end());
  std::string indented = std::string(4, ' ') + str;
  size_t lastL = str.find_last_of('l');
  bool regexOk = std::regex_match("hello", std::regex("h.llo"));

  bool regionCaseSensitive = (str.compare(0, 5, "HELLO", 0, 5) == 0);
  std::string upper = str;
  std::transform(
      upper.begin(), upper.end(), upper.begin(),
      [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
  bool regionIgnoreCase = (upper.compare(0, 5, "HELLO", 0, 5) == 0);

  std::string repFirst = std::regex_replace(
      "hello", std::regex("h"), "H", std::regex_constants::format_first_only);
  std::string repAll = std::regex_replace("hello", std::regex("l"), "L");

  std::cout << formatted << " | chars=" << chars.size() << " | indented='"
            << indented << "' | lastL=" << lastL << " | regex=" << regexOk
            << " | caseSens=" << regionCaseSensitive
            << " | ignoreCase=" << regionIgnoreCase
            << " | repFirst=" << repFirst << " | repAll=" << repAll << "\n";
}

void demonstrateMathAndNumericBuiltins() {
  std::cout << "\n--- [Level 1 | Phase 2-3] Math & Numeric Built-ins ---\n";
  const double pi = std::acos(-1.0);
  const double e = std::exp(1.0);
  double x = 0.5;

  std::cout << "acos(0.5)=" << std::acos(x) << ", asin(0.5)=" << std::asin(x)
            << ", atan(1)=" << std::atan(1.0)
            << ", cos(pi/2)=" << std::cos(pi / 2.0) << "\n";
  std::cout << "cbrt(27)=" << std::cbrt(27.0)
            << ", log2(1024)=" << std::log2(1024.0)
            << ", log(e)=" << std::log(e)
            << ", remainder(17,5)=" << std::remainder(17.0, 5.0) << "\n";
  std::cout << "nextafter(1, -inf)=" << std::nextafter(1.0, -INFINITY)
            << ", nextafter(1, +inf)=" << std::nextafter(1.0, INFINITY) << "\n";

  // Missing C++17 numeric gems: clamp, gcd, lcm, stoi, to_string
  std::cout << "clamp(120,0,100)=" << std::clamp(120, 0, 100)
            << ", gcd(12,18)=" << std::gcd(12, 18)
            << ", lcm(12,18)=" << std::lcm(12, 18) << "\n";
}

// ============================================================================
// LEVEL 2 — ARRAYS, MISSING STL GEMS & PYTHONIC PIPELINES
// ============================================================================

template <typename A, typename B>
std::vector<std::pair<A, B>> pythonZip(const std::vector<A> &a,
                                       const std::vector<B> &b) {
  std::vector<std::pair<A, B>> out;
  size_t n = std::min(a.size(), b.size());
  out.reserve(n);
  for (size_t i = 0; i < n; ++i)
    out.emplace_back(a[i], b[i]);
  return out;
}

template <typename T>
std::vector<std::pair<size_t, T>> pythonEnumerate(const std::vector<T> &items,
                                                  size_t start = 0) {
  std::vector<std::pair<size_t, T>> out;
  out.reserve(items.size());
  for (size_t i = 0; i < items.size(); ++i)
    out.emplace_back(start + i, items[i]);
  return out;
}

template <typename K, typename V>
V dictGetOrDefault(const std::unordered_map<K, V> &dict, const K &key,
                   const V &fallback) {
  auto it = dict.find(key);
  return (it != dict.end()) ? it->second : fallback;
}

template <typename T>
std::unordered_map<T, int> pythonCounter(const std::vector<T> &items) {
  std::unordered_map<T, int> counts;
  for (const auto &item : items)
    counts[item]++;
  return counts;
}

void demonstrateArrayAndMissingStlBuiltins() {
  std::cout
      << "\n--- [Level 2 | Phase 4-5] Array & Missing STL Built-ins ---\n";
  std::vector<int> arr = {5, 2, 8, 3, 1};
  std::sort(arr.begin(), arr.end()); // {1, 2, 3, 5, 8}
  bool found3 = std::binary_search(arr.begin(), arr.end(), 3);
  auto lb =
      std::lower_bound(arr.begin(), arr.end(), 4); // First >= 4 (points to 5)

  std::vector<int> copyArr = {1, 2, 3};
  copyArr.resize(5, 0); // {1, 2, 3, 0, 0}

  // Missing STL gems: std::iota, std::unique, std::rotate
  std::vector<int> seq(5);
  std::iota(seq.begin(), seq.end(), 10);                // {10, 11, 12, 13, 14}
  std::rotate(seq.begin(), seq.begin() + 2, seq.end()); // {12, 13, 14, 10, 11}

  // 2D Matrix print
  std::vector<std::vector<int>> mat = {{1, 2}, {3, 4}};
  std::cout << "binary_search(3)=" << found3 << ", lower_bound(4)=" << *lb
            << ", rotated[0]=" << seq[0] << ", mat[1][1]=" << mat[1][1] << "\n";
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of `std::iota` + `std::rotate` + `std::unique`:
//   1. `std::iota(seq.begin(), seq.end(), 1)` fills `{1, 2, 3, 4, 5}`.
//   2. `std::rotate(seq.begin(), seq.begin() + 2, seq.end())` moves element at
//      index 2 (`3`) to the front -> `{3, 4, 5, 1, 2}`.
//   3. On sorted `{1, 1, 2, 3, 3}`, `std::unique` compacts unique values to
//      indices `0..2` (`{1, 2, 3}`) and `erase()` trims the tail.
// ============================================================================

void runTracedTests() {
  std::cout << "\n--- [Level 2 | Phase 6] Traced Built-in Assertions ---\n";

  std::string s = "HELLO";
  assert(s.substr(2) == "LLO");
  assert(s.substr(2, 2) == "LL");
  assert(s.rfind("HE", 0) == 0);
  assert(pythonStrip("  abc  ") == "abc");

  assert(std::regex_replace("hello", std::regex("h"), "H",
                            std::regex_constants::format_first_only) ==
         "Hello");
  assert(std::regex_replace("hello", std::regex("l"), "L") == "heLLo");

  assert(std::log2(1024.0) == 10.0);
  assert(std::hypot(3.0, 4.0) == 5.0);
  assert(std::gcd(12, 18) == 6 && std::lcm(12, 18) == 36);
  assert(std::clamp(150, 0, 100) == 100);
  assert(std::stoi("42") == 42 && std::to_string(42) == "42");

  std::vector<int> dup = {1, 1, 2, 3, 3};
  dup.erase(std::unique(dup.begin(), dup.end()), dup.end());
  assert((dup == std::vector<int>{1, 2, 3}));

  auto freq = pythonCounter(std::vector<std::string>{"A", "B", "A"});
  assert((dictGetOrDefault<std::string, int>(freq, "A", 0) == 2));
  assert((dictGetOrDefault<std::string, int>(freq, "Z", 0) == 0));

  std::cout << "All O01 built-in assertions passed!\n";
}

int main() {
  std::cout << "====================================================\n";
  std::cout << " O01: Complete Python & C++17 STL Built-ins\n";
  std::cout << "====================================================\n";

  demonstrateStringAndRegexBuiltins();
  demonstrateMathAndNumericBuiltins();
  demonstrateArrayAndMissingStlBuiltins();
  runTracedTests();
  return 0;
}
