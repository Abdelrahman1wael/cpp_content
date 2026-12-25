// ============================================================================
// 00_05. Date, Time (<ctime>) & High-Resolution Timing (<chrono>)
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Wall-Clock Timestamps & Elapsed Duration
//     Phase 1: Wall-Clock Time with std::time_t & std::localtime
//     Phase 2: Formatting Timestamps Safely with std::put_time
//     Phase 3: Measuring Elapsed Execution Time with std::chrono::steady_clock
//
//   LEVEL 2 — Scheduling Windows, Benchmarking & Scoped Timer RAII
//     Phase 4: Business-Hours & Time-Window Validation Helpers
//     Phase 5: RAII ScopedBenchmarkTimer Class
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - All time & duration calculations : O(1) time, O(1) space
// ============================================================================

#include <cassert>     // assert()
#include <chrono>      // std::chrono::steady_clock, duration_cast, microseconds
#include <ctime>       // std::time_t, std::tm, std::localtime
#include <iomanip>     // std::put_time
#include <iostream>    // std::cout
#include <sstream>     // std::ostringstream
#include <string>      // std::string

// ============================================================================
// LEVEL 1 — WALL-CLOCK TIMESTAMPS & STEADY CLOCK
// ============================================================================
//
// WHY ARE THERE TWO DIFFERENT CLOCKS?
//   1. `std::chrono::system_clock` / `std::time(nullptr)`:
//      Wall-clock time (calendar date & time of day). Can jump forward/backward
//      if NTP or daylight saving updates the OS clock!
//   2. `std::chrono::steady_clock`:
//      Monotonic stopwatch that NEVER goes backward. ALWAYS use `steady_clock`
//      for benchmarking, timeouts, and elapsed duration!
// ============================================================================

std::string formatCurrentLocalTimestamp() {
    std::time_t now = std::time(nullptr);
    std::tm* localTm = std::localtime(&now);
    if (!localTm) return "UNKNOWN";
    std::ostringstream oss;
    oss << std::put_time(localTm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

// ============================================================================
// LEVEL 2 — SCHEDULING WINDOWS & RAII BENCHMARK TIMER
// ============================================================================

// Phase 4: Time-window validation & unit conversion helpers
bool isWithinOperatingHours(int hour24, int openHour = 8, int closeHour = 18) {
    return hour24 >= openHour && hour24 <= closeHour;
}

int computeBreakSeconds(int workMinutes, int intensityTier) {
    return workMinutes * 4 + intensityTier * 15;
}

// Phase 5: RAII ScopedBenchmarkTimer — measures any block's runtime automatically
class ScopedBenchmarkTimer {
private:
    std::string label;
    std::chrono::steady_clock::time_point start;
    long long* outMicros;

public:
    explicit ScopedBenchmarkTimer(std::string lbl, long long* storeUs = nullptr)
        : label(std::move(lbl)),
          start(std::chrono::steady_clock::now()),
          outMicros(storeUs) {}

    ~ScopedBenchmarkTimer() {
        auto end = std::chrono::steady_clock::now();
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        if (outMicros) *outMicros = us;
        std::cout << "[Timer: " << label << "] Elapsed = " << us << " us\n";
    }
};

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of `ScopedBenchmarkTimer`:
//   1. Enter inner scope `{ ScopedBenchmarkTimer t("LoopSum", &elapsed); ... }`
//   2. Constructor captures `start = steady_clock::now()`.
//   3. Loop runs 100,000 additions.
//   4. Inner scope exits `}` -> `~ScopedBenchmarkTimer()` runs automatically!
//   5. Destructor computes `end - start`, casts to `microseconds`, stores into
//      `elapsed`, and prints `[Timer: LoopSum] Elapsed = ... us`.
// ============================================================================

void runTracedTimeTests() {
    std::cout << "\n--- [Level 2 | Phase 6] Traced Time & Timer Self-Tests ---\n";

    std::string ts = formatCurrentLocalTimestamp();
    assert(ts.size() == 19); // "YYYY-MM-DD HH:MM:SS"
    assert(isWithinOperatingHours(10) == true);
    assert(isWithinOperatingHours(22) == false);
    assert(computeBreakSeconds(30, 3) == 165);

    long long elapsedUs = -1;
    {
        ScopedBenchmarkTimer timer("100k-Accumulation", &elapsedUs);
        volatile long long acc = 0;
        for (int i = 0; i < 100000; ++i) acc += i;
    }
    assert(elapsedUs >= 0);

    std::cout << "Current Timestamp: " << ts << "\n";
    std::cout << "All date/time assertions passed!\n";
}

int main() {
    std::cout << "====================================================\n";
    std::cout << " 00_05: Date, Time & Benchmarking (2 Levels)\n";
    std::cout << "====================================================\n";

    runTracedTimeTests();
    return 0;
}
