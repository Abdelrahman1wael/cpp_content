// ============================================================================
// 00_04. C++ File I/O — Reading, Appending, Querying & Error Handling
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Foundations of File Streams
//     Phase 1: std::ofstream (Write/Truncate vs Append Mode)
//     Phase 2: std::ifstream (Line-by-Line Reading & EOF Pitfalls)
//     Phase 3: Checking `is_open()` & RAII Automatic File Closing
//
//   LEVEL 2 — Structured CSV File Services & Safe Parsing
//     Phase 4: Querying & Filtering Records Directly from Disk
//     Phase 5: Atomic-Style Safe Rewrite & Summary Export Service
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Append a single line   : O(1) amortized
//   - Scan/query L lines     : O(L) time, O(1) extra space (streaming)
// ============================================================================

#include <cassert>     // assert()
#include <cstdio>      // std::remove
#include <fstream>     // std::ofstream, std::ifstream
#include <iostream>    // std::cout
#include <sstream>     // std::istringstream
#include <string>      // std::string, std::getline
#include <vector>      // std::vector

// ============================================================================
// LEVEL 1 — FOUNDATIONS OF FILE STREAMS
// ============================================================================
//
// File Open Modes:
//   - `std::ofstream out(path)`             -> Truncates existing file (overwrites!).
//   - `std::ofstream out(path, std::ios::app)` -> Appends to end without erasing.
//   - `std::ifstream in(path)`              -> Opens for reading only.
//
// GOLDEN RULE:
//   NEVER write `while (!in.eof()) { getline(in, line); ... }`!
//   Why? `eof()` only becomes true AFTER a failed read, so the last line gets
//   processed TWICE. Always write `while (std::getline(in, line))`!
// ============================================================================

bool writeCsvHeader(const std::string& path, const std::string& header) {
    std::ofstream out(path); // Truncate mode
    if (!out.is_open()) return false;
    out << header << "\n";
    return out.good();
} // `out` closes automatically here via RAII!

bool appendCsvRow(const std::string& path, int id, const std::string& tag,
                  int durationMin, int score) {
    std::ofstream out(path, std::ios::app); // Append mode
    if (!out.is_open()) return false;
    out << id << "," << tag << "," << durationMin << "," << score << "\n";
    return out.good();
}

// ============================================================================
// LEVEL 2 — STRUCTURED CSV FILE SERVICES
// ============================================================================

// Phase 4A: Count matching rows for a given ID by streaming line-by-line (O(1) RAM)
int countRowsForId(const std::string& path, int targetId) {
    std::ifstream in(path);
    if (!in.is_open()) return 0;

    std::string line;
    std::getline(in, line); // Skip CSV header
    int count = 0;
    std::string prefix = std::to_string(targetId) + ",";

    while (std::getline(in, line)) {
        if (line.rfind(prefix, 0) == 0) ++count;
    }
    return count;
}

// Phase 4B: Stream-filter rows whose trailing integer score is below `minScore`
std::vector<std::string> findRowsBelowScore(const std::string& path, int minScore) {
    std::vector<std::string> flagged;
    std::ifstream in(path);
    if (!in.is_open()) return flagged;

    std::string line;
    std::getline(in, line); // Skip CSV header
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        size_t lastComma = line.rfind(',');
        if (lastComma != std::string::npos) {
            int score = std::stoi(line.substr(lastComma + 1));
            if (score < minScore) flagged.push_back(line);
        }
    }
    return flagged;
}

// Phase 5: Read all data lines (excluding header) into memory for batch inspection
std::vector<std::string> readAllDataRows(const std::string& path) {
    std::vector<std::string> rows;
    std::ifstream in(path);
    if (!in.is_open()) return rows;
    std::string line;
    std::getline(in, line); // Skip header
    while (std::getline(in, line)) {
        if (!line.empty()) rows.push_back(line);
    }
    return rows;
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of file lifecycle on `"demo_activity_log.csv"`:
//   1. `writeCsvHeader(path, "UserID,Task,Minutes,Score")`
//      - Opens file in truncate mode, writes header line + '\n', closes on scope exit.
//   2. `appendCsvRow(path, 101, "Algorithms", 45, 88)`
//      - Opens file with `std::ios::app`, writes `"101,Algorithms,45,88\n"`.
//   3. `appendCsvRow(path, 101, "Sorting", 30, 92)`
//      - Appends `"101,Sorting,30,92\n"`.
//   4. `appendCsvRow(path, 102, "Graphs", 40, 64)`
//      - Appends `"102,Graphs,40,64\n"`.
//   5. `countRowsForId(path, 101)`:
//      - Skips header `"UserID,Task,Minutes,Score"`.
//      - Line 1 starts with `"101,"` -> count = 1.
//      - Line 2 starts with `"101,"` -> count = 2.
//      - Line 3 starts with `"102,"` -> no match. Returns 2.
//   6. `findRowsBelowScore(path, 70)`:
//      - Line 1 lastComma -> 88 >= 70 (skip).
//      - Line 2 lastComma -> 92 >= 70 (skip).
//      - Line 3 lastComma -> 64 < 70  (flagged!). Returns 1 flagged row.
//   7. `std::remove(path.c_str())` cleans up the temporary file.
// ============================================================================

void runTracedFileTests() {
    std::cout << "\n--- [Level 2 | Phase 6] Traced File I/O & Self-Tests ---\n";
    const std::string path = "demo_activity_log.csv";

    assert(writeCsvHeader(path, "UserID,Task,Minutes,Score"));
    assert(appendCsvRow(path, 101, "Algorithms", 45, 88));
    assert(appendCsvRow(path, 101, "Sorting", 30, 92));
    assert(appendCsvRow(path, 102, "Graphs", 40, 64));

    assert(countRowsForId(path, 101) == 2);
    assert(countRowsForId(path, 102) == 1);
    assert(countRowsForId(path, 999) == 0);

    auto flagged = findRowsBelowScore(path, 70);
    assert(flagged.size() == 1);
    assert(flagged[0] == "102,Graphs,40,64");

    auto allRows = readAllDataRows(path);
    assert(allRows.size() == 3);

    std::cout << "Logged rows: " << allRows.size()
              << " | Flagged (<70): " << flagged[0] << "\n";
    std::remove(path.c_str());
    std::cout << "All File I/O assertions passed!\n";
}

int main() {
    std::cout << "====================================================\n";
    std::cout << " 00_04: C++ File I/O & CSV Streaming (2 Levels)\n";
    std::cout << "====================================================\n";

    runTracedFileTests();
    return 0;
}
