// ============================================================================
// B04. std::map — Ordered Dictionary, C++17 Emplace, Versioned Store & Sweep
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> B Associative
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <iterator>, <map>, <string>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Ordered Map Internals, Lookup Pitfalls & C++17 Insertion APIs
//     Phase 1: operator[] Silent-Insert Pitfall vs find() / at() / count()
//     Phase 2: C++17 try_emplace, insert_or_assign & Structured Bindings
//
//   LEVEL 2 — Safe Erasure, Ordered Bounds, Versioned Store & Sparse Sweep
//     Phase 3: Grouping, Frequency Maps & Safe Loop-Erase on std::map
//     Phase 4: Versioned Key-Value Store (upper_bound + prev) & Tier Lookup
//     Phase 5: Sparse Difference Array (10^9 Coords) & C++17 extract() Rename
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - find / insert / try_emplace / erase / lower_bound : O(log N)
//   - In-order sorted key traversal                     : O(N)
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct Profile {
    std::string name;
    std::string note;
    int tier = 1;

    // Intentionally NO default constructor? No, keep default-constructible for
    // operator[] contrast, and also show a non-default-constructible type below.
    Profile() = default;
    Profile(std::string n, std::string nt, int t = 1)
        : name(std::move(n)), note(std::move(nt)), tier(t) {}
};

// ============================================================================
// LEVEL 1 — PHASE 1: OPERATOR[] PITFALL VS FIND() / AT()
// ============================================================================
// CRITICAL PITFALL OF `m[key]`:
//   If `key` is NOT in `m`, `m[key]` SILENTLY INSERTS `{key, Value{}}`!
//   Consequences:
//     1. Read-only checks like `if (m[999].tier == 0)` pollute the map with
//        ghost entries and bump `m.size()`!
//     2. `m[key]` does NOT compile on a `const std::map&`!
//     3. `m[key]` requires `Value` to be default-constructible.
//
// Safe read patterns:
//   - `auto it = m.find(key); if (it != m.end()) { ... it->second ... }`
//   - `m.at(key)` (works on `const` map, throws `std::out_of_range` if missing)

void demonstrateLookupSafety() {
    std::cout << "=== Phase 1: operator[] Pitfall vs find() ===\n";
    std::map<int, Profile> db;
    db.emplace(101, Profile{"Lina", "Core", 2});

    // Safe read without mutating `db`:
    if (auto it = db.find(999); it != db.end()) { // C++17 init-statement in if!
        std::cout << "  Found 999: " << it->second.name << "\n";
    } else {
        std::cout << "  999 not found; db.size() remains " << db.size() << "\n";
    }
}

// ============================================================================
// LEVEL 1 — PHASE 2: C++17 TRY_EMPLACE & INSERT_OR_ASSIGN
// ============================================================================
// C++17 added two superior insertion methods to `std::map`:
//   1. `m.try_emplace(key, args...)`:
//        - If `key` already exists, does NOTHING and NEVER constructs or moves
//          the `Value` (unlike `m.emplace(key, Value(...))`, which constructs
//          the temporary `Value` even when `key` already exists!).
//   2. `m.insert_or_assign(key, val)`:
//        - Inserts if missing, assigns `val` if present. Works even if `Value`
//          has NO default constructor (unlike `m[key] = val`).

struct NonDefaultRecord {
    std::string label;
    int score;
    NonDefaultRecord() = delete; // Cannot be used with `m[key]`!
    NonDefaultRecord(std::string l, int s) : label(std::move(l)), score(s) {}
};

void demonstrateCpp17Insertions() {
    std::cout << "\n=== Phase 2: C++17 try_emplace & insert_or_assign ===\n";
    std::map<int, NonDefaultRecord> records;

    auto [it1, ins1] = records.try_emplace(10, "Initial", 80);
    auto [it2, ins2] = records.try_emplace(10, "Ignored", 99); // Not overwritten!
    assert(ins1 && !ins2 && it1 == it2 && records.at(10).score == 80);

    auto [it3, ins3] = records.insert_or_assign(10, NonDefaultRecord{"Updated", 95});
    assert(!ins3 && it3->second.label == "Updated" && it3->second.score == 95);

    std::cout << "  Record 10 -> " << records.at(10).label
              << " (" << records.at(10).score << ")\n";
}

// ============================================================================
// LEVEL 2 — PHASE 3: FREQUENCY MAPS, GROUPING & SAFE LOOP-ERASE
// ============================================================================

// [SIMPLE-1] Word/Key frequency counter in sorted key order (O(N log U)).
std::map<std::string, int> countFrequencies(const std::vector<std::string>& words) {
    std::map<std::string, int> freq;
    for (const auto& w : words) {
        ++freq[w]; // Default-initializes int to 0, then increments!
    }
    return freq;
}

// [MEDIUM-1] Erase all entries whose value satisfies `minTier > threshold`:
// Unlike `std::vector`, erasing from `std::map` only invalidates the erased
// node's iterator — all other iterators stay valid!
// Pattern: `it = m.erase(it);` in the erase branch, `++it;` in the else branch.
size_t eraseBelowTier(std::map<int, Profile>& db, int minTier) {
    size_t removed = 0;
    for (auto it = db.begin(); it != db.end();) {
        if (it->second.tier < minTier) {
            it = db.erase(it);
            ++removed;
        } else {
            ++it;
        }
    }
    return removed;
}

// ============================================================================
// LEVEL 2 — PHASE 4: VERSIONED KEY-VALUE STORE & TIER BOUNDS
// ============================================================================

// [HARD-1] Time-Travel / Versioned Key-Value Store (LeetCode 981 Pattern):
//   - `set(key, value, timestamp)`: stores `(timestamp -> value)` in an ordered
//     `std::map<int, std::string>` per key in O(log V).
//   - `getAt(key, timestamp)`: returns the value at the largest `t <= timestamp`
//     (or `""` if no version exists at or before `timestamp`) in O(log V) using
//     `upper_bound(timestamp)` + `std::prev(it)`!
class VersionedStore {
public:
    void set(const std::string& key, int timestamp, std::string value) {
        store_[key][timestamp] = std::move(value);
    }

    std::string getAt(const std::string& key, int timestamp) const {
        auto keyIt = store_.find(key);
        if (keyIt == store_.end()) return "";

        const auto& versions = keyIt->second;
        auto it = versions.upper_bound(timestamp); // First version > timestamp
        if (it == versions.begin()) return "";     // All versions > timestamp
        return std::prev(it)->second;
    }

private:
    std::map<std::string, std::map<int, std::string>> store_;
};

// [MEDIUM-2] Step-Function / Tier Lookup via `upper_bound` + `prev`:
// Example: thresholds `{0 -> "Bronze", 50 -> "Silver", 80 -> "Gold"}`.
// Querying `75` finds `upper_bound(75) -> 80`, steps back to `50 -> "Silver"`.
std::string lookupTier(const std::map<int, std::string>& tiers, int score) {
    if (tiers.empty()) return "";
    auto it = tiers.upper_bound(score);
    if (it == tiers.begin()) return "";
    return std::prev(it)->second;
}

// ============================================================================
// LEVEL 2 — PHASE 5: SPARSE DIFFERENCE ARRAY & C++17 EXTRACT() RENAME
// ============================================================================

// [HARD-2] Sparse Difference-Array Sweep using `std::map<int, int>`:
// When interval coordinates are huge (e.g. `[0 .. 10^9]`), you CANNOT allocate
// a `std::vector<int>(10^9)`. Instead, store ONLY the endpoints in `std::map`!
//   - For each half-open interval `[start, end)`:
//       `diff[start] += 1;`
//       `diff[end]   -= 1;`
//   - Walking `diff` in sorted key order computes the exact peak overlap in
//     O(N log N) time and O(N) space!
int maxOverlapSparseSweep(const std::vector<std::pair<int, int>>& intervals) {
    std::map<int, int> diff;
    for (const auto& [start, end] : intervals) {
        if (start < end) {
            ++diff[start];
            --diff[end];
        }
    }
    int active = 0;
    int best = 0;
    for (const auto& [coord, delta] : diff) {
        (void)coord;
        active += delta;
        best = std::max(best, active);
    }
    return best;
}

// [HARD-3] C++17 `extract()` — Rename a Key In-Place Without Copying Value:
// Normally `std::map` keys are `const`, so renaming `oldKey -> newKey` used
// to require copying/moving the value and allocating a new node.
// `m.extract(oldKey)` unlinks the existing heap node, lets you mutate
// `node.key() = newKey`, and `m.insert(std::move(node))` re-links it with
// ZERO heap allocations and ZERO value copies!
bool renameKeyInPlace(std::map<int, Profile>& db, int oldId, int newId) {
    if (db.find(newId) != db.end()) return false; // Collision guard
    auto node = db.extract(oldId);
    if (node.empty()) return false;
    node.key() = newId;
    db.insert(std::move(node));
    return true;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== Phase 6A: Traced VersionedStore::getAt ===\n";
    // Versions for "cfg": {10: "v1", 25: "v2", 40: "v3"}
    //   getAt("cfg", 5)  -> upper_bound(5) = 10 == begin() -> ""
    //   getAt("cfg", 25) -> upper_bound(25) = 40 -> prev = 25 -> "v2"
    //   getAt("cfg", 30) -> upper_bound(30) = 40 -> prev = 25 -> "v2"
    //   getAt("cfg", 99) -> upper_bound(99) = end -> prev = 40 -> "v3"
    VersionedStore vs;
    vs.set("cfg", 10, "v1");
    vs.set("cfg", 25, "v2");
    vs.set("cfg", 40, "v3");
    std::cout << "  t=5 -> '" << vs.getAt("cfg", 5) << "', "
              << "t=30 -> '" << vs.getAt("cfg", 30) << "', "
              << "t=99 -> '" << vs.getAt("cfg", 99) << "'\n";

    std::cout << "\n=== Phase 6B: Traced Sparse Sweep ===\n";
    // Intervals: [1000000, 3000000), [2000000, 4000000), [2500000, 3500000)
    // diff map (sorted):
    //   1000000: +1 (active=1)
    //   2000000: +1 (active=2)
    //   2500000: +1 (active=3)  <-- peak!
    //   3000000: -1 (active=2)
    //   3500000: -1 (active=1)
    //   4000000: -1 (active=0)
    int peak = maxOverlapSparseSweep({
        {1000000, 3000000}, {2000000, 4000000}, {2500000, 3500000}
    });
    std::cout << "  Peak overlap = " << peak << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    demonstrateCpp17Insertions();

    // Phase 3 tests: Frequency map & safe loop erase
    auto freq = countFrequencies({"beta", "alpha", "beta", "gamma", "alpha"});
    assert(freq["alpha"] == 2 && freq["beta"] == 2 && freq["gamma"] == 1);

    std::map<int, Profile> db;
    db.try_emplace(101, "Lina", "Audio", 3);
    db.try_emplace(102, "Noah", "Large", 1);
    db.try_emplace(103, "Omar", "High", 2);
    assert(eraseBelowTier(db, 2) == 1);
    assert(db.size() == 2 && db.find(102) == db.end());

    // Phase 4 tests: VersionedStore & lookupTier
    VersionedStore vs;
    vs.set("k", 10, "v1");
    vs.set("k", 25, "v2");
    assert(vs.getAt("k", 5) == "");
    assert(vs.getAt("k", 10) == "v1");
    assert(vs.getAt("k", 24) == "v1");
    assert(vs.getAt("k", 25) == "v2");
    assert(vs.getAt("k", 99) == "v2");

    std::map<int, std::string> tiers = {{0, "Bronze"}, {50, "Silver"}, {80, "Gold"}};
    assert(lookupTier(tiers, 75) == "Silver");
    assert(lookupTier(tiers, 80) == "Gold");

    // Phase 5 tests: Sparse sweep & C++17 extract() rename
    assert(maxOverlapSparseSweep({{1, 5}, {2, 6}, {5, 8}}) == 2);
    assert(renameKeyInPlace(db, 101, 201));
    assert(db.find(101) == db.end() && db.at(201).name == "Lina");
    assert(!renameKeyInPlace(db, 201, 103)); // 103 already exists

    std::cout << "\n[PASS] All B04 std::map assertions passed!\n";
}

int main() {
    demonstrateLookupSafety();
    runTracedExamples();
    runSelfTests();
    return 0;
}
