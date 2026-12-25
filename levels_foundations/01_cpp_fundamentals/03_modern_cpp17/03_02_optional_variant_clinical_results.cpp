// ============================================================================
// 03_02. Modern C++17: std::optional, std::variant & Type-Safe Visitation
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Foundations of Nullable & Sum Types
//     Phase 1: Why Sentinel Values (-1, "", nullptr) Fail & How std::optional Fixes It
//     Phase 2: Core std::optional API (has_value, value_or, emplace, reset, nullopt)
//     Phase 3: Type-Safe Tagged Unions with std::variant (holds_alternative, get_if)
//
//   LEVEL 2 — Visitation, Pattern Matching & Configuration Engine
//     Phase 4: Exhaustive Pattern Matching with std::visit & `overloaded` Lambdas
//     Phase 5: Generic Key-Value Configuration Store & Safe Parser Service
//     Phase 6: Step-by-Step Comment-Traced Walkthrough & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - std::optional / std::variant access : O(1) time, O(1) stack space (no heap!)
//   - Config lookup                       : O(1) average via unordered_map
// ============================================================================

#include <cassert>       // assert()
#include <iostream>      // std::cout
#include <optional>      // std::optional, std::nullopt
#include <string>        // std::string
#include <type_traits>   // std::is_same_v, std::decay_t
#include <unordered_map> // std::unordered_map
#include <variant>       // std::variant, std::visit, std::get_if, std::holds_alternative

// ============================================================================
// LEVEL 1 — FOUNDATIONS OF NULLABLE & SUM TYPES
// ============================================================================

// ----------------------------------------------------------------------------
// PHASE 1 & 2: std::optional<T> — Explicit "Value or Nothing"
// ----------------------------------------------------------------------------
// Historically, C/C++ functions returned sentinel values like -1 or "" to mean
// "not found". That breaks when -1 or "" is actually a valid result!
//
// `std::optional<T>` holds EITHER a `T` OR `std::nullopt` (empty) inline on
// the stack—no heap allocation, zero ambiguity.
//
// Key Operations:
//   - `if (opt)` or `opt.has_value()` -> check if present
//   - `*opt` or `opt.value()`         -> access (value() throws bad_optional_access if empty)
//   - `opt.value_or(fallback)`        -> safe default without branching
//   - `opt.reset()`                   -> destroy contained value, set to nullopt
// ----------------------------------------------------------------------------

std::optional<double> safeDivide(double numerator, double denominator) {
    if (denominator == 0.0) {
        return std::nullopt; // Division by zero is explicitly "no result"
    }
    return numerator / denominator;
}

std::optional<int> parseNonNegativeInt(const std::string& text) {
    if (text.empty()) return std::nullopt;
    for (unsigned char c : text) {
        if (!std::isdigit(c)) return std::nullopt;
    }
    return std::stoi(text);
}

void demonstrateOptionalBasics() {
    std::cout << "\n--- [Level 1 | Phase 1-2] std::optional Basics ---\n";
    auto ok = safeDivide(10.0, 4.0);
    auto bad = safeDivide(10.0, 0.0);

    std::cout << "10 / 4 = " << ok.value_or(-1.0) << "\n";
    std::cout << "10 / 0 = " << (bad.has_value() ? std::to_string(*bad) : "undefined") << "\n";

    std::optional<std::string> note;
    note.emplace("Initial value");
    std::cout << "Emplaced note: " << *note << "\n";
    note.reset();
    std::cout << "After reset, has_value: " << note.has_value() << "\n";
}

// ----------------------------------------------------------------------------
// PHASE 3: std::variant<Ts...> — Type-Safe Tagged Union
// ----------------------------------------------------------------------------
// A C `union` doesn't remember which type is currently stored, causing silent
// memory corruption if you read the wrong member.
//
// `std::variant<int, double, std::string>` stores:
//   1. Enough aligned stack bytes for the LARGEST alternative type.
//   2. A type-index (`var.index()` -> 0, 1, or 2) tracking the active type.
//
// Safe Accessors:
//   - `std::holds_alternative<T>(v)` -> bool
//   - `std::get_if<T>(&v)`           -> returns `T*` or `nullptr` (never throws!)
//   - `std::get<T>(v)`               -> returns `T&` or throws `std::bad_variant_access`
// ----------------------------------------------------------------------------

using ConfigValue = std::variant<int, double, bool, std::string>;

void demonstrateVariantBasics() {
    std::cout << "\n--- [Level 1 | Phase 3] std::variant Basics ---\n";
    ConfigValue val = 42;
    std::cout << "Active index: " << val.index()
              << " (is int? " << std::holds_alternative<int>(val) << ")\n";

    val = std::string("production");
    if (const auto* pStr = std::get_if<std::string>(&val)) {
        std::cout << "Safely read string: " << *pStr << "\n";
    }
}

// ============================================================================
// LEVEL 2 — VISITATION, PATTERN MATCHING & CONFIGURATION ENGINE
// ============================================================================

// ----------------------------------------------------------------------------
// PHASE 4: Exhaustive Pattern Matching with `std::visit` & `overloaded`
// ----------------------------------------------------------------------------
// `std::visit(visitor, variant)` dispatches at compile-time to the exact
// overload matching the runtime active type. If you forget a type, the code
// FAILS TO COMPILE—giving you compiler-enforced exhaustiveness!
//
// The classic C++17 `overloaded` helper inherits from multiple lambdas:
// ----------------------------------------------------------------------------

template <class... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};
template <class... Ts>
overloaded(Ts...) -> overloaded<Ts...>; // C++17 class template argument deduction (CTAD)

std::string describeConfigValue(const ConfigValue& val) {
    return std::visit(overloaded{
        [](int v)                { return "int(" + std::to_string(v) + ")"; },
        [](double v)             { return "double(" + std::to_string(v) + ")"; },
        [](bool v)               { return std::string("bool(") + (v ? "true" : "false") + ")"; },
        [](const std::string& v) { return "string(\"" + v + "\")"; }
    }, val);
}

// ----------------------------------------------------------------------------
// PHASE 5: Generic Key-Value Configuration Store & Safe Parser Service
// ----------------------------------------------------------------------------
// Combines std::optional + std::variant into a practical ConfigStore:
//   - `set(key, value)` stores any ConfigValue
//   - `getAs<T>(key)` returns std::optional<T> (nullopt if missing OR wrong type!)
//   - `parseLiteral(str)` converts raw text ("true", "42", "3.14", "hello")
//     into the best-matching ConfigValue.
// ----------------------------------------------------------------------------

class ConfigStore {
private:
    std::unordered_map<std::string, ConfigValue> entries;

public:
    void set(std::string key, ConfigValue value) {
        entries[std::move(key)] = std::move(value);
    }

    std::optional<ConfigValue> getRaw(const std::string& key) const {
        auto it = entries.find(key);
        if (it == entries.end()) return std::nullopt;
        return it->second;
    }

    template <typename T>
    std::optional<T> getAs(const std::string& key) const {
        auto it = entries.find(key);
        if (it == entries.end()) return std::nullopt;
        if (const auto* ptr = std::get_if<T>(&it->second)) {
            return *ptr;
        }
        return std::nullopt; // Key exists, but holds a different type
    }

    static ConfigValue parseLiteral(const std::string& raw) {
        if (raw == "true") return true;
        if (raw == "false") return false;
        if (auto intOpt = parseNonNegativeInt(raw)) return *intOpt;
        if (raw.find('.') != std::string::npos) {
            try {
                size_t idx = 0;
                double d = std::stod(raw, &idx);
                if (idx == raw.size()) return d;
            } catch (...) {
            }
        }
        return raw;
    }
};

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// Let's trace `ConfigStore::getAs<int>("port")` and `std::visit` step by step!
//
// Suppose `store` has:
//   "port" -> ConfigValue(int(8080))   [index = 0]
//   "host" -> ConfigValue("localhost") [index = 3]
//
// Trace 1: `store.getAs<int>("port")`
//   1. `entries.find("port")` finds iterator to `ConfigValue(8080)`.
//   2. `std::get_if<int>(&it->second)` checks `index() == 0`:
//      - True! Returns non-null `const int*` pointing to 8080.
//   3. Returns `std::optional<int>(8080)` -> `has_value() == true`, `*res == 8080`.
//
// Trace 2: `store.getAs<int>("host")` (Type Mismatch!)
//   1. `entries.find("host")` finds iterator to `ConfigValue("localhost")`.
//   2. `std::get_if<int>(&it->second)` checks `index() == 0`:
//      - False! Active index is 3 (`std::string`), so `get_if` returns `nullptr`.
//   3. Function returns `std::nullopt` cleanly—no exception, no UB!
//
// Trace 3: `describeConfigValue(ConfigValue(true))`
//   1. Active index is 2 (`bool`).
//   2. `std::visit` inspects index 2 in a compile-time jump table and calls
//      the `[](bool v)` lambda in `overloaded{...}` with `v = true`.
//   3. Returns `"bool(true)"`.
// ============================================================================

void runTracedTests() {
    std::cout << "\n--- [Level 2 | Phase 6] Traced Example & Assertions ---\n";

    // 1. Optional division & parsing tests
    assert(safeDivide(20.0, 5.0).value_or(0.0) == 4.0);
    assert(!safeDivide(20.0, 0.0).has_value());
    assert(parseNonNegativeInt("42").value_or(-1) == 42);
    assert(!parseNonNegativeInt("42abc").has_value());

    // 2. ConfigStore type-safe lookup & mismatch tests
    ConfigStore cfg;
    cfg.set("port", ConfigStore::parseLiteral("8080"));
    cfg.set("ratio", ConfigStore::parseLiteral("0.75"));
    cfg.set("debug", ConfigStore::parseLiteral("true"));
    cfg.set("env", ConfigStore::parseLiteral("staging"));

    assert(cfg.getAs<int>("port").value_or(0) == 8080);
    assert(!cfg.getAs<int>("env").has_value());        // Type mismatch -> nullopt
    assert(!cfg.getAs<int>("missing").has_value());    // Missing key   -> nullopt
    assert(cfg.getAs<bool>("debug").value_or(false) == true);
    assert(cfg.getAs<std::string>("env").value_or("") == "staging");

    // 3. std::visit exhaustive formatting tests
    assert(describeConfigValue(*cfg.getRaw("port")) == "int(8080)");
    assert(describeConfigValue(*cfg.getRaw("debug")) == "bool(true)");
    assert(describeConfigValue(*cfg.getRaw("env")) == "string(\"staging\")");

    std::cout << "Parsed config values:\n";
    for (const auto& key : {"port", "ratio", "debug", "env"}) {
        std::cout << "  " << key << " -> " << describeConfigValue(*cfg.getRaw(key)) << "\n";
    }
    std::cout << "All optional/variant assertions passed!\n";
}

int main() {
    std::cout << "====================================================\n";
    std::cout << " 03_02: std::optional & std::variant (2 Levels)\n";
    std::cout << "====================================================\n";

    // Level 1
    demonstrateOptionalBasics();
    demonstrateVariantBasics();

    // Level 2
    runTracedTests();
    return 0;
}
