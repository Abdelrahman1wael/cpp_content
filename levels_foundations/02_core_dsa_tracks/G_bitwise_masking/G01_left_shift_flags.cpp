// ============================================================================
// G01. Bitwise Flags — Left Shift, Masking, Popcount, Submasks & Packing
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> G Bitwise Masking
// Standard: C++17 (<bitset>, <cassert>, <cstddef>, <cstdint>, <iostream>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Bit Flags, Unsigned Shift Safety & Core Mask Operations
//     Phase 1: `1U << k` vs Signed-Shift UB & Operator Precedence Pitfall
//     Phase 2: Enable, Clear, Toggle, HasAll, HasAny & Branchless Set
//
//   LEVEL 2 — Kernighan Popcount, Submask Enumeration, Packing & Enum Flags
//     Phase 3: Kernighan's `x &= (x - 1)`, Lowest Set Bit & Power-of-2 Check
//     Phase 4: Iterating All Submasks of a Mask (`sub = (sub - 1) & mask`)
//     Phase 5: Bit-Field Packing/Unpacking & Type-Safe `enum class` Flags
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Flag set / clear / toggle / hasAll : O(1)
//   - Kernighan popcount                 : O(number of set bits)
//   - All submasks of a k-bit mask       : O(2^k)
// ============================================================================

#include <bitset>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: UNSIGNED SHIFT SAFETY & CORE FLAG OPERATIONS
// ============================================================================
// TWO CLASSIC C++ BITWISE PITFALLS:
//   1. Signed Shift UB: `1 << 31` shifts into the sign bit of 32-bit signed `int`
//      (Undefined Behavior in C++17!). ALWAYS use unsigned literals: `1U << k`
//      or `uint64_t{1} << k`.
//   2. Operator Precedence: `==` and `!=` bind TIGHTER than `&`, `^`, `|`!
//      `if (mask & FLAG != 0)` parses as `mask & (FLAG != 0)` = `mask & 1` (BUG!).
//      ALWAYS parenthesize: `if ((mask & FLAG) != 0)`.

constexpr uint8_t FLAG_READ    = uint8_t{1} << 0; // 0b0000'0001
constexpr uint8_t FLAG_WRITE   = uint8_t{1} << 1; // 0b0000'0010
constexpr uint8_t FLAG_EXEC    = uint8_t{1} << 2; // 0b0000'0100
constexpr uint8_t FLAG_ADMIN   = uint8_t{1} << 3; // 0b0000'1000
constexpr uint8_t FLAG_AUDIT   = uint8_t{1} << 4; // 0b0001'0000

// [SIMPLE-1] Set, clear, toggle, and query flags in O(1).
constexpr uint8_t enableFlags(uint8_t mask, uint8_t flags) {
    return static_cast<uint8_t>(mask | flags);
}

constexpr uint8_t clearFlags(uint8_t mask, uint8_t flags) {
    return static_cast<uint8_t>(mask & static_cast<uint8_t>(~flags));
}

constexpr uint8_t toggleFlags(uint8_t mask, uint8_t flags) {
    return static_cast<uint8_t>(mask ^ flags);
}

constexpr bool hasAnyFlag(uint8_t mask, uint8_t flags) {
    return (mask & flags) != 0;
}

constexpr bool hasAllFlags(uint8_t mask, uint8_t required) {
    return (mask & required) == required;
}

// [MEDIUM-1] Set or clear `flag` based on boolean `enabled` without branches.
constexpr uint8_t setFlagIf(uint8_t mask, uint8_t flag, bool enabled) {
    return enabled ? enableFlags(mask, flag) : clearFlags(mask, flag);
}

// ============================================================================
// LEVEL 2 — PHASE 3: KERNIGHAN POPCOUNT, LOWEST SET BIT & POWER OF 2
// ============================================================================
// Subtracting 1 from `x` flips the lowest set `1`-bit to `0` and all trailing
// `0`-bits to `1`. Therefore `x & (x - 1)` CLEARS the lowest set bit!
//   Example: x     = 0b1010'1000
//            x - 1 = 0b1010'0111
//        x & (x-1) = 0b1010'0000  (lowest set bit cleared!)

// [MEDIUM-2] Count shared enabled flags between two masks using Kernighan's loop.
int popcountKernighan(uint32_t x) {
    int count = 0;
    while (x != 0) {
        x &= (x - 1U);
        ++count;
    }
    return count;
}

int sharedFlagCount(uint8_t maskA, uint8_t maskB) {
    return popcountKernighan(static_cast<uint32_t>(maskA & maskB));
}

// Isolate ONLY the lowest set bit: `x & (~x + 1U)` (unsigned `-x` equivalent).
constexpr uint32_t lowestSetBit(uint32_t x) {
    return x & (~x + 1U);
}

constexpr bool isPowerOfTwo(uint32_t x) {
    return x != 0 && (x & (x - 1U)) == 0;
}

// ============================================================================
// LEVEL 2 — PHASE 4: ENUMERATING ALL SUBMASKS OF A BITMASK
// ============================================================================
// Classic Bitmask-DP Loop:
//   To visit every non-empty subset `sub` of `mask` in descending order:
//     `for (uint32_t sub = mask; sub > 0; sub = (sub - 1U) & mask)`
//   Why `(sub - 1) & mask`?
//     Subtracting 1 clears the lowest set bit of `sub` and sets all lower bits
//     to 1; `& mask` then strips away any bits that weren't in `mask`!
//   Iterating this across ALL `mask in [0 .. 2^N - 1]` takes O(3^N) total!

std::vector<uint32_t> enumerateSubmasks(uint32_t mask) {
    std::vector<uint32_t> subs;
    for (uint32_t sub = mask; sub > 0; sub = (sub - 1U) & mask) {
        subs.push_back(sub);
    }
    subs.push_back(0); // Include empty subset
    return subs;
}

// ============================================================================
// LEVEL 2 — PHASE 5: BIT-FIELD PACKING & TYPE-SAFE ENUM CLASS FLAGS
// ============================================================================

// [HARD-1] Pack `(major[8], minor[8], patch[16])` into a single `uint32_t`:
constexpr uint32_t packSemVer(uint8_t major, uint8_t minor, uint16_t patch) {
    return (static_cast<uint32_t>(major) << 24) |
           (static_cast<uint32_t>(minor) << 16) |
           static_cast<uint32_t>(patch);
}

constexpr uint8_t unpackMajor(uint32_t packed) {
    return static_cast<uint8_t>((packed >> 24) & 0xFFU);
}
constexpr uint8_t unpackMinor(uint32_t packed) {
    return static_cast<uint8_t>((packed >> 16) & 0xFFU);
}
constexpr uint16_t unpackPatch(uint32_t packed) {
    return static_cast<uint16_t>(packed & 0xFFFFU);
}

// [HARD-2] Type-Safe `enum class` Bitmask (prevents accidental `int` mixing):
enum class Perm : uint8_t {
    None  = 0,
    Read  = 1U << 0,
    Write = 1U << 1,
    Exec  = 1U << 2
};

constexpr Perm operator|(Perm a, Perm b) {
    return static_cast<Perm>(static_cast<uint8_t>(a) | static_cast<uint8_t>(b));
}
constexpr Perm operator&(Perm a, Perm b) {
    return static_cast<Perm>(static_cast<uint8_t>(a) & static_cast<uint8_t>(b));
}
constexpr bool hasPerm(Perm mask, Perm required) {
    return (mask & required) == required;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced Submask Enumeration of 0b1011 (11) ===\n";
    //   sub = 1011 (11)
    //   (1011 - 1) & 1011 = 1010 & 1011 = 1010 (10)
    //   (1010 - 1) & 1011 = 1001 & 1011 = 1001 (9)
    //   (1001 - 1) & 1011 = 1000 & 1011 = 1000 (8)
    //   (1000 - 1) & 1011 = 0111 & 1011 = 0011 (3)
    //   ... -> {11, 10, 9, 8, 3, 2, 1, 0} (2^3 = 8 submasks!)
    auto subs = enumerateSubmasks(0b1011U);
    std::cout << "  Submasks of 1011: ";
    for (uint32_t s : subs) std::cout << std::bitset<4>(s) << " ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced SemVer Packing ===\n";
    uint32_t ver = packSemVer(2, 14, 513);
    std::cout << "  Packed 2.14.513 = 0x" << std::hex << ver << std::dec
              << " -> unpacked: " << static_cast<int>(unpackMajor(ver)) << "."
              << static_cast<int>(unpackMinor(ver)) << "."
              << unpackPatch(ver) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    uint8_t m = 0;
    m = enableFlags(m, FLAG_READ | FLAG_WRITE | FLAG_ADMIN);
    assert(hasAnyFlag(m, FLAG_WRITE) && hasAllFlags(m, FLAG_READ | FLAG_ADMIN));
    assert(!hasAllFlags(m, FLAG_READ | FLAG_EXEC));

    m = toggleFlags(m, FLAG_EXEC);
    assert(hasAnyFlag(m, FLAG_EXEC));
    m = clearFlags(m, FLAG_WRITE);
    assert(!hasAnyFlag(m, FLAG_WRITE));
    m = setFlagIf(m, FLAG_AUDIT, true);
    assert(hasAnyFlag(m, FLAG_AUDIT));

    // Phase 3 tests: Kernighan, lowestSetBit, power of 2
    assert(popcountKernighan(0b10101011U) == 5);
    assert(sharedFlagCount(FLAG_READ | FLAG_WRITE | FLAG_ADMIN,
                           FLAG_WRITE | FLAG_ADMIN | FLAG_AUDIT) == 2);
    assert(lowestSetBit(0b10101000U) == 0b00001000U);
    assert(isPowerOfTwo(1U) && isPowerOfTwo(64U) && !isPowerOfTwo(0U) && !isPowerOfTwo(12U));

    // Phase 4 tests: Submasks
    auto subs = enumerateSubmasks(0b1011U);
    assert((subs == std::vector<uint32_t>{11, 10, 9, 8, 3, 2, 1, 0}));

    // Phase 5 tests: Packing & Enum class
    uint32_t ver = packSemVer(2, 14, 513);
    assert(unpackMajor(ver) == 2 && unpackMinor(ver) == 14 && unpackPatch(ver) == 513);

    Perm p = Perm::Read | Perm::Exec;
    assert(hasPerm(p, Perm::Read) && !hasPerm(p, Perm::Write));

    std::cout << "\n[PASS] All G01 bitwise flag assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
