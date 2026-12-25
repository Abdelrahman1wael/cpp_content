// ============================================================================
// 00_02. C++ I/O Formatting, Stream State & Precision Control
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Foundations & Stream Manipulators
//     Phase 1: Stream Flags (Sticky vs Non-Sticky Manipulators)
//     Phase 2: Width, Alignment & Fill Characters (setw, left, right, setfill)
//     Phase 3: Floating-Point Modes (fixed, scientific, defaultfloat, setprecision)
//
//   LEVEL 2 — Applied Formatting, RAII Guards & Table Rendering
//     Phase 4: Number Bases, Signs & Booleans (hex, oct, showbase, boolalpha)
//     Phase 5: RAII Stream-State Guard & Generic Inventory Table Renderer
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - Formatting a single value   : O(1) time, O(1) space
//   - Rendering an N-row table    : O(N) time, O(1) extra space
// ============================================================================

#include <cassert>     // assert()
#include <iomanip>     // std::setw, std::setfill, std::setprecision, std::fixed
#include <ios>         // std::ios_base::fmtflags
#include <iostream>    // std::cout
#include <sstream>     // std::ostringstream (used to test formatted output)
#include <string>      // std::string
#include <vector>      // std::vector

// ============================================================================
// LEVEL 1 — FOUNDATIONS & STREAM MANIPULATORS
// ============================================================================

// ----------------------------------------------------------------------------
// PHASE 1: Sticky vs Non-Sticky Manipulators
// ----------------------------------------------------------------------------
// Every std::ostream (like std::cout or std::ostringstream) stores internal
// formatting state (flags, precision, fill character, width).
//
// CRITICAL RULE:
//   - STICKY (persist until changed):
//       std::left, std::right, std::internal, std::fixed, std::scientific,
//       std::setprecision(n), std::setfill(ch), std::boolalpha, std::hex
//   - NON-STICKY (apply ONLY to the very next output item, then reset to 0!):
//       std::setw(n)
//
// If you forget that `setw` resets after ONE item, columns misalign!
// ----------------------------------------------------------------------------

void demonstrateStickyVsNonSticky() {
    std::cout << "\n--- [Level 1 | Phase 1] Sticky vs Non-Sticky ---\n";

    // std::setfill('*') is sticky, std::setw(6) applies ONLY to 42!
    std::cout << "With setw(6) on 42, then 7 without setw: "
              << std::setfill('*') << std::setw(6) << 42 << " | " << 7 << "\n";

    // Reset fill character back to space so later output isn't filled with '*'!
    std::cout << std::setfill(' ');
}

// ----------------------------------------------------------------------------
// PHASE 2: Width, Alignment & Padding
// ----------------------------------------------------------------------------
//   - std::left     : Pads on the right  ("Item      ")
//   - std::right    : Pads on the left   ("      42.5")  [default for numbers]
//   - std::internal : Sign/base on left, padding in middle, digits on right
//                     e.g. "-   42.50" or "0x00ff"
// ----------------------------------------------------------------------------

void demonstrateAlignmentModes() {
    std::cout << "\n--- [Level 1 | Phase 2] Alignment Modes ---\n";
    std::cout << "Left     : [" << std::left     << std::setw(10) << "Code"  << "]\n";
    std::cout << "Right    : [" << std::right    << std::setw(10) << 42      << "]\n";
    std::cout << "Internal : [" << std::internal << std::setw(10) << -42     << "]\n";
    std::cout << std::right; // Restore default right alignment
}

// ----------------------------------------------------------------------------
// PHASE 3: Floating-Point Modes & Precision Rules
// ----------------------------------------------------------------------------
// What `std::setprecision(k)` means depends on the active floatfield mode:
//   1. defaultfloat (initial): k = total SIGNIFICANT digits (e.g., 123.45 -> 123.5 for k=4)
//   2. std::fixed            : k = digits AFTER the decimal point (e.g., 123.4500 for k=4)
//   3. std::scientific       : k = digits AFTER decimal in mantissa (e.g., 1.2345e+02)
//
// Pitfall: Using `setprecision(2)` WITHOUT `std::fixed` prints `1234.5` as `1.2e+03`!
// Always pair `std::fixed << std::setprecision(2)` for currency or fixed metrics.
// ----------------------------------------------------------------------------

void demonstrateFloatingPointModes() {
    std::cout << "\n--- [Level 1 | Phase 3] Floating-Point Modes ---\n";
    double val = 123.456789;

    std::cout << std::defaultfloat << std::setprecision(4)
              << "defaultfloat (4 sig figs) : " << val << "\n";
    std::cout << std::fixed << std::setprecision(2)
              << "fixed        (2 decimals) : " << val << "\n";
    std::cout << std::scientific << std::setprecision(3)
              << "scientific   (3 decimals) : " << val << "\n";

    // Restore default float mode and precision (6)
    std::cout << std::defaultfloat << std::setprecision(6);
}

// ============================================================================
// LEVEL 2 — APPLIED FORMATTING, RAII GUARDS & TABLE ENGINE
// ============================================================================

// ----------------------------------------------------------------------------
// PHASE 4: Number Bases, Signs & Booleans
// ----------------------------------------------------------------------------
void demonstrateBasesAndFlags() {
    std::cout << "\n--- [Level 2 | Phase 4] Bases, Signs & Booleans ---\n";
    int code = 255;
    std::cout << std::showbase
              << "Dec: " << std::dec << code
              << " | Hex: " << std::hex << code
              << " | Oct: " << std::oct << code << "\n";

    std::cout << std::dec << std::noshowbase;
    std::cout << "Boolean alpha : " << std::boolalpha << true << " / " << false << "\n";
    std::cout << "Positive sign : " << std::showpos << 15 << ", " << -15 << "\n";
    std::cout << std::noboolalpha << std::noshowpos;
}

// ----------------------------------------------------------------------------
// PHASE 5: RAII Stream-State Guard & Generic Table Renderer
// ----------------------------------------------------------------------------
// Problem: Functions that modify stream flags (like std::fixed or std::hex)
//   accidentally leak those settings to the caller's std::cout!
// Solution: An RAII `StreamStateGuard` saves flags, precision, and fill char
//   in its constructor and automatically restores them in its destructor.
// ----------------------------------------------------------------------------

class StreamStateGuard {
private:
    std::ostream& os;
    std::ios_base::fmtflags savedFlags;
    std::streamsize savedPrecision;
    char savedFill;

public:
    explicit StreamStateGuard(std::ostream& stream)
        : os(stream),
          savedFlags(stream.flags()),
          savedPrecision(stream.precision()),
          savedFill(stream.fill()) {}

    ~StreamStateGuard() {
        os.flags(savedFlags);
        os.precision(savedPrecision);
        os.fill(savedFill);
    }

    StreamStateGuard(const StreamStateGuard&) = delete;
    StreamStateGuard& operator=(const StreamStateGuard&) = delete;
};

struct ProductRow {
    int sku;
    std::string name;
    int stock;
    double unitPrice;
    bool inStock;
};

void renderInventoryTable(std::ostream& os, const std::vector<ProductRow>& rows) {
    StreamStateGuard guard(os); // Automatically restores `os` state on return!

    os << std::left
       << std::setw(8)  << "SKU"
       << std::setw(18) << "Product"
       << std::right
       << std::setw(8)  << "Stock"
       << std::setw(12) << "Price($)"
       << std::setw(11) << "Available" << "\n";
    os << std::string(57, '-') << "\n";

    os << std::fixed << std::setprecision(2) << std::boolalpha;
    double totalValue = 0.0;

    for (const auto& r : rows) {
        totalValue += static_cast<double>(r.stock) * r.unitPrice;
        os << std::left
           << std::setw(8)  << r.sku
           << std::setw(18) << r.name
           << std::right
           << std::setw(8)  << r.stock
           << std::setw(12) << r.unitPrice
           << std::setw(11) << r.inStock << "\n";
    }

    os << std::string(57, '-') << "\n";
    os << "Total Inventory Value: $" << totalValue << "\n";
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Let's trace EXACTLY what happens character-by-character when formatting a row!
//
// Input row: {sku = 42, name = "Keyboard", stock = 5, unitPrice = 79.5, inStock = true}
//
// Step 1: `os << std::left << std::setw(8) << 42`
//   - Active alignment: LEFT. Fill: ' '. Width: 8 (for THIS item only).
//   - "42" has length 2 -> needs 8 - 2 = 6 padding spaces on the RIGHT.
//   - Output: "42      " (8 chars). Width resets to 0!
//
// Step 2: `<< std::setw(18) << "Keyboard"`
//   - Active alignment: STILL LEFT (sticky!). Width: 18.
//   - "Keyboard" has length 8 -> needs 18 - 8 = 10 spaces on the RIGHT.
//   - Output: "Keyboard          " (18 chars). Width resets to 0!
//
// Step 3: `<< std::right << std::setw(8) << 5`
//   - Active alignment switches to RIGHT (sticky). Width: 8.
//   - "5" has length 1 -> needs 7 spaces on the LEFT.
//   - Output: "       5" (8 chars). Width resets to 0!
//
// Step 4: `<< std::setw(12) << 79.5`
//   - Active alignment: RIGHT. `std::fixed` + `setprecision(2)` are active.
//   - 79.5 formats as "79.50" (length 5) -> needs 12 - 5 = 7 spaces on the LEFT.
//   - Output: "       79.50" (12 chars).
//
// Step 5: `<< std::setw(11) << true`
//   - Active alignment: RIGHT. `std::boolalpha` is active.
//   - true formats as "true" (length 4) -> needs 11 - 4 = 7 spaces on the LEFT.
//   - Output: "       true" (11 chars).
//
// Step 6: `renderInventoryTable` returns -> `~StreamStateGuard()` runs!
//   - `os` is restored to its original flags, precision (6), and fill (' ').
//   - Subsequent `os << true` prints "1" (NOT "true"!) and `os << 12.3456`
//     prints "12.3456" (NOT "12.35"!).
// ============================================================================

std::string formatZeroPaddedId(int id, int width) {
    std::ostringstream oss;
    oss << std::right << std::setfill('0') << std::setw(width) << id;
    return oss.str();
}

void runTracedFormattingTests() {
    std::cout << "\n--- [Level 2 | Phase 6] Traced Formatting & Self-Tests ---\n";

    // 1. Test zero-padded ID formatting
    assert(formatZeroPaddedId(42, 5) == "00042");
    assert(formatZeroPaddedId(12345, 5) == "12345");

    // 2. Test RAII StreamStateGuard restores stream state after renderInventoryTable
    std::ostringstream testStream;
    testStream << 1.23456 << " "; // defaultfloat, precision 6
    renderInventoryTable(testStream, {{42, "Keyboard", 5, 79.5, true}});
    testStream << true; // Should still be "1", not "true"!

    std::string rendered = testStream.str();
    assert(rendered.find("79.50") != std::string::npos);
    assert(rendered.find("Total Inventory Value: $397.50") != std::string::npos);
    assert(rendered.back() == '1'); // Proves boolalpha did NOT leak!

    // 3. Print live table to std::cout
    std::vector<ProductRow> catalog = {
        {101, "Mechanical Keyb", 12, 89.99, true},
        {102, "USB-C Hub",        0, 34.50, false},
        {103, "4K Monitor",       4, 349.00, true}
    };
    renderInventoryTable(std::cout, catalog);
    std::cout << "All formatting assertions passed!\n";
}

int main() {
    std::cout << "====================================================\n";
    std::cout << " 00_02: C++ I/O Formatting & Precision (2 Levels)\n";
    std::cout << "====================================================\n";

    // Level 1
    demonstrateStickyVsNonSticky();
    demonstrateAlignmentModes();
    demonstrateFloatingPointModes();

    // Level 2
    demonstrateBasesAndFlags();
    runTracedFormattingTests();
    return 0;
}
