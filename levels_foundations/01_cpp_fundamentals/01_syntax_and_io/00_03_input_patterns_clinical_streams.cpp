// ============================================================================
// 00_03. C++ Input Streams, Tokenizing, Validation & Aggregation
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Foundations of Stream Input & Tokenizing
//     Phase 1: Extraction Operator (>>) vs std::getline() & Whitespace Pitfalls
//     Phase 2: Count-Prefixed, Sentinel-Terminated & EOF Stream Patterns
//     Phase 3: Delimited Parsing (CSV / TSV) with std::istringstream
//
//   LEVEL 2 — Robust Parsing, Validation & Aggregation Engine
//     Phase 4: Safe Numeric Conversion & Malformed-Line Recovery
//     Phase 5: Generic Record Parser & Category Aggregation Service
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Parsing N lines / tokens : O(total characters) time, O(N) space
//   - Category aggregation     : O(N log K) for K distinct categories
// ============================================================================

#include <cassert>  // assert()
#include <iostream> // std::cout
#include <map>      // std::map
#include <optional> // std::optional
#include <sstream>  // std::istringstream
#include <string>   // std::string, std::getline
#include <vector>   // std::vector

// ============================================================================
// LEVEL 1 — FOUNDATIONS OF STREAM INPUT & TOKENIZING
// ============================================================================

// ----------------------------------------------------------------------------
// PHASE 1: operator>> vs std::getline() & The Newline Pitfall
// ----------------------------------------------------------------------------
//   1. `stream >> var` skips leading whitespace (' ', '\t', '\n') and stops at
//      the next whitespace. It leaves the trailing '\n' in the buffer!
//   2. `std::getline(stream, line)` reads up to '\n' and consumes '\n'.
//
// CLASSIC PITFALL:
//   int n; stream >> n;
//   std::string line; std::getline(stream, line); // BUG! Reads empty ""!
//   FIX: Call `stream.ignore(std::numeric_limits<std::streamsize>::max(),
//   '\n');`
//        or `std::getline(stream >> std::ws, line);` to skip leftover
//        whitespace.
// ----------------------------------------------------------------------------

void demonstrateWhitespacePitfall() {
  std::cout << "\n--- [Level 1 | Phase 1] >> vs getline() ---\n";
  std::istringstream iss("3\nAlpha Task\nBeta Task\nGamma Task\n");
  int count = 0;
  iss >> count;

  std::string line;
  std::getline(iss >> std::ws, line); // `std::ws` consumes the leftover '\n'!
  std::cout << "Count: " << count << ", First line: \"" << line << "\"\n";
}

// ----------------------------------------------------------------------------
// PHASE 2: Standard Competitive & File Input Patterns
// ----------------------------------------------------------------------------
//   Pattern 2A (Count-prefixed): First integer N, followed by N values.
//   Pattern 2B (EOF-terminated): Read `while (stream >> x)` until
//   end-of-stream. Pattern 2C (Sentinel):       Read until a magic stop value
//   (e.g., -1 or "END").
// ----------------------------------------------------------------------------

double averageCountPrefixed(std::istream &in) {
  int n = 0;
  if (!(in >> n) || n <= 0)
    return 0.0;
  long long sum = 0;
  int val = 0, readCount = 0;
  for (int i = 0; i < n && (in >> val); ++i) {
    sum += val;
    ++readCount;
  }
  return readCount > 0 ? static_cast<double>(sum) / readCount : 0.0;
}

int countUntilSentinel(std::istream &in, int sentinel) {
  int x = 0, count = 0;
  while ((in >> x) && x != sentinel) {
    ++count;
  }
  return count;
}

// ----------------------------------------------------------------------------
// PHASE 3: Delimited CSV Parsing with std::istringstream
// ----------------------------------------------------------------------------
// `std::getline(lineStream, field, ',')` splits a line by ',' one field at a
// time.
// ----------------------------------------------------------------------------

struct OrderRecord {
  int id;
  std::string category;
  int amount;
};

// ============================================================================
// LEVEL 2 — ROBUST PARSING, VALIDATION & AGGREGATION ENGINE
// ============================================================================

// ----------------------------------------------------------------------------
// PHASE 4: Safe Integer Parsing (No Crashes on Bad Input)
// ----------------------------------------------------------------------------
// `std::stoi("12abc")` silently parses `12` unless you check `pos == s.size()`,
// and `std::stoi("abc")` throws `std::invalid_argument`!
// Wrapping it in `std::optional<int>` prevents partial parses and crashes.
// ----------------------------------------------------------------------------

std::optional<int> tryParseInt(const std::string &s) {
  if (s.empty())
    return std::nullopt;
  try {
    size_t pos = 0;
    int val = std::stoi(s, &pos);
    if (pos != s.size())
      return std::nullopt; // Reject trailing characters
    return val;
  } catch (...) {
    return std::nullopt;
  }
}

// ----------------------------------------------------------------------------
// PHASE 5: Generic CSV Parser, Validator & Aggregator Service
// ----------------------------------------------------------------------------

bool isValidOrder(const OrderRecord &r) {
  return r.id > 0 && !r.category.empty() && r.amount >= 0;
}

std::vector<OrderRecord> parseOrdersCsv(const std::string &csvText) {
  std::istringstream stream(csvText);
  std::vector<OrderRecord> orders;
  std::string line;

  while (std::getline(stream, line)) {
    if (line.empty())
      continue;
    std::istringstream lineSs(line);
    std::string idStr, cat, amtStr;

    if (std::getline(lineSs, idStr, ',') && std::getline(lineSs, cat, ',') &&
        std::getline(lineSs, amtStr, ',')) {
      auto idOpt = tryParseInt(idStr);
      auto amtOpt = tryParseInt(amtStr);
      if (idOpt && amtOpt) {
        OrderRecord rec{*idOpt, cat, *amtOpt};
        if (isValidOrder(rec))
          orders.push_back(std::move(rec));
      }
    }
  }
  return orders;
}

std::map<std::string, double>
averageAmountByCategory(const std::vector<OrderRecord> &orders) {
  std::map<std::string, std::pair<long long, int>> acc;
  for (const auto &o : orders) {
    acc[o.category].first += o.amount;
    acc[o.category].second += 1;
  }
  std::map<std::string, double> result;
  for (const auto &[cat, pair] : acc) {
    result[cat] = static_cast<double>(pair.first) / pair.second;
  }
  return result;
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Let's trace `parseOrdersCsv` on:
//   "101,Books,40\n102,Games,60\nBAD,Books,10\n103,Books,80\n"
//
//   Line 1: "101,Books,40"
//     - getline(..., ',') -> idStr="101", cat="Books", amtStr="40"
//     - tryParseInt("101") -> 101; tryParseInt("40") -> 40.
//     - isValidOrder({101, "Books", 40}) -> true -> PUSHED.
//
//   Line 2: "102,Games,60"
//     - id=102, cat="Games", amt=60 -> valid -> PUSHED.
//
//   Line 3: "BAD,Books,10"
//     - tryParseInt("BAD") -> std::nullopt -> SAFELY SKIPPED (no crash!).
//
//   Line 4: "103,Books,80"
//     - id=103, cat="Books", amt=80 -> valid -> PUSHED.
//
//   `averageAmountByCategory(orders)`:
//     - "Books": sum = 40 + 80 = 120, count = 2 -> avg = 60.0
//     - "Games": sum = 60, count = 1           -> avg = 60.0
// ============================================================================

void runTracedTests() {
  std::cout
      << "\n--- [Level 2 | Phase 6] Traced Stream Parsing & Self-Tests ---\n";

  std::istringstream s1("4 10 20 30 40");
  assert(averageCountPrefixed(s1) == 25.0);

  std::istringstream s2("5 12 9 -1 99");
  assert(countUntilSentinel(s2, -1) == 3);

  assert(tryParseInt("123").value_or(-1) == 123);
  assert(!tryParseInt("12x").has_value());

  std::string csv = "101,Books,40\n102,Games,60\nBAD,Books,10\n103,Books,80\n";
  auto orders = parseOrdersCsv(csv);
  assert(orders.size() == 3);

  auto avgs = averageAmountByCategory(orders);
  assert(avgs["Books"] == 60.0);
  assert(avgs["Games"] == 60.0);

  std::cout << "Parsed " << orders.size()
            << " valid orders; Books avg = " << avgs["Books"] << "\n";
  std::cout << "All stream parsing assertions passed!\n";
}

int main() {
  std::cout << "====================================================\n";
  std::cout << " 00_03: C++ Input Streams & CSV Parsing (2 Levels)\n";
  std::cout << "====================================================\n";

  demonstrateWhitespacePitfall();
  runTracedTests();
  return 0;
}
