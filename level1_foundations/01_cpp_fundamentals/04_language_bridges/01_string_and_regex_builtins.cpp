// ============================================================================
// 01. String & Regex Built-in Functions — Deep C++17 Guide
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Core String Operations & Character Manipulation
//     Phase 1: Construction, Concatenation, Indentation & Padding
//     Phase 2: Substring, Find, Rfind, Replace & Case Conversion
//     Phase 3: Split & Join Pipelines (istringstream & ostringstream)
//
//   LEVEL 2 — String Utilities, Regex & Safe Parsing
//     Phase 4: Custom Trimming (`find_first_not_of` / `find_last_not_of`)
//     Phase 5: Prefix/Suffix Checks, Character Classes & `std::regex`
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - substr / find / rfind / trim / split / join : O(N) time
//   - regex_match / regex_replace                 : O(N) typical for simple patterns
// ============================================================================

#include <algorithm>   // std::replace, std::transform, std::reverse, std::all_of
#include <cassert>     // assert()
#include <cctype>      // std::toupper, std::tolower, std::islower, std::isupper, std::isalpha
#include <iostream>    // std::cout
#include <regex>       // std::regex, std::regex_match, std::regex_replace, format_first_only
#include <sstream>     // std::ostringstream, std::istringstream
#include <string>      // std::string, std::getline
#include <vector>      // std::vector

// ============================================================================
// LEVEL 1 — CORE STRING OPERATIONS
// ============================================================================
//
// PITFALLS TO AVOID IN C++ STRINGS:
//   1. `std::string::find()` returns `std::string::npos` (size_t(-1)), NOT -1!
//      Always store results in `size_t` and compare against `std::string::npos`.
//   2. `std::toupper(c)` has UNDEFINED BEHAVIOR if `c` is a negative `char`!
//      Always cast to `unsigned char` inside a lambda:
//        `[](unsigned char c) { return static_cast<char>(std::toupper(c)); }`
//   3. `substr(pos, len)` takes `(startIndex, length)`, NOT `(start, end)`!
// ============================================================================

std::vector<std::string> splitString(const std::string& str, char delim) {
    std::vector<std::string> result;
    std::istringstream ss(str);
    std::string token;
    while (std::getline(ss, token, delim)) {
        result.push_back(token);
    }
    return result;
}

std::string joinStrings(const std::vector<std::string>& words, const std::string& sep) {
    std::ostringstream joined;
    for (size_t i = 0; i < words.size(); ++i) {
        if (i > 0) joined << sep;
        joined << words[i];
    }
    return joined.str();
}

std::string toUpperStr(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return s;
}

std::string toLowerStr(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

std::string padRight(std::string s, size_t targetWidth, char fillChar = ' ') {
    if (s.size() < targetWidth) {
        s.append(targetWidth - s.size(), fillChar);
    }
    return s;
}

// ============================================================================
// LEVEL 2 — UTILITIES, TRIMMING & REGEX
// ============================================================================

// Phase 4: Safe Trimming (handles all-whitespace or empty string without crashing!)
std::string trimChars(const std::string& txt, const std::string& chars = " \t\n\r") {
    size_t first = txt.find_first_not_of(chars);
    if (first == std::string::npos) return ""; // Entire string is trim characters!
    size_t last = txt.find_last_not_of(chars);
    return txt.substr(first, last - first + 1);
}

// Phase 5: Prefix / Suffix / Character Classification / Regex
bool startsWith(const std::string& s, const std::string& prefix) {
    return s.size() >= prefix.size() && s.rfind(prefix, 0) == 0;
}

bool endsWith(const std::string& s, const std::string& suffix) {
    return s.size() >= suffix.size() &&
           s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
}

bool isAllAlphabetic(const std::string& s) {
    return !s.empty() && std::all_of(s.begin(), s.end(),
                                     [](unsigned char c) { return std::isalpha(c); });
}

int countMatchingIds(const std::vector<std::string>& ids) {
    const std::regex pattern("ID-[0-9]{4}");
    int count = 0;
    for (const auto& id : ids) {
        if (std::regex_match(id, pattern)) ++count;
    }
    return count;
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Trace of `trimChars("....banana....", ".,grt")`:
//   Index:  0 1 2 3 4 5 6 7 8 9 10 11 12 13
//   Char :  . . . . b a n a n a  .  .  .  .
//   1. `find_first_not_of(".,grt")`:
//      - Index 0..3 are '.' (in ".,grt") -> skipped.
//      - Index 4 is 'b' (NOT in ".,grt") -> `first = 4`.
//   2. `find_last_not_of(".,grt")`:
//      - Index 13..10 are '.' -> skipped.
//      - Index 9 is 'a' (NOT in ".,grt") -> `last = 9`.
//   3. `substr(first, last - first + 1)` -> `substr(4, 9 - 4 + 1)` -> `substr(4, 6)`
//      -> `"banana"`!
// ============================================================================

int main() {
    std::cout << "=== 01: String & Regex Built-ins (2 Levels) ===\n";

    std::string base = "hello";
    std::vector<char> chars(base.begin(), base.end());
    assert(chars.size() == 5 && chars[0] == 'h' && chars[4] == 'o');
    assert(padRight(base, 8) == "hello   ");
    assert(base.find_last_of('l') == 3);
    assert(base.substr(2) == "llo" && base.substr(2, 2) == "ll");

    std::string rev = base;
    std::reverse(rev.begin(), rev.end());
    assert(rev == "olleh");

    assert(trimChars("  banana  ") == "banana");
    assert(trimChars(".....") == "" || trimChars(".....", ".") == "");
    assert(trimChars("....banana....", ".,grt") == "banana");
    assert(startsWith("banana", "ban") && endsWith("banana", "na"));
    assert(isAllAlphabetic("banana") && !isAllAlphabetic("ban123"));
    assert(toUpperStr("hello") == "HELLO" && toLowerStr("HELLO") == "hello");
    assert((splitString("a,b,c", ',') == std::vector<std::string>{"a", "b", "c"}));
    assert(joinStrings({"hello", "world", "cpp"}, ", ") == "hello, world, cpp");
    assert(countMatchingIds({"ID-1042", "BAD-99", "ID-0007"}) == 2);
    assert(std::regex_replace("hello", std::regex("h"), "H",
                              std::regex_constants::format_first_only) == "Hello");
    assert(std::regex_replace("hello", std::regex("l"), "L") == "heLLo");

    std::cout << "All string & regex assertions passed!\n";
    return 0;
}
