// ============================================================================
// G04. Bitwise XOR (`^`) — Toggle, Single Number I/II/III, Subarray XOR & Trie
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> G Bitwise Masking
// Standard: C++17 (<algorithm>, <array>, <cassert>, <cstddef>, <cstdint>, <iostream>, <unordered_map>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — XOR Algebra, Toggling & Single/Missing Cancellation
//     Phase 1: Self-Inverse (`x ^ x == 0`), Prefix XOR(1..N) in O(1) & Swap Pitfall
//     Phase 2: Single Number I (2x Pairs) & Overflow-Free Missing Number [0..N]
//
//   LEVEL 2 — Single Number II/III, Subarray XOR == K & Binary Trie
//     Phase 3: Single Number III (Two Uniques via Lowest Differing Bit) & II (3x)
//     Phase 4: Count Contiguous Subarrays With XOR == K (O(N) Prefix + Map)
//     Phase 5: Maximum XOR of Two Numbers via 31-Bit Binary Trie (O(31 * N))
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Toggle / XOR(1..N)              : O(1)
//   - Single Number I/II/III / SubXOR : O(N) time, O(1) or O(N) space
//   - Maximum XOR Pair (Binary Trie)  : O(31 * N) time
// ============================================================================

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1 & 2: XOR ALGEBRA, TOGGLE & CANCELLATION (SIMPLE -> MED)
// ============================================================================
// Core Algebraic Laws of XOR (`^`):
//   1. Self-inverse : `x ^ x == 0`
//   2. Identity     : `x ^ 0 == x`
//   3. Commutative & Associative: order of XORing does NOT matter!
//
// XOR Swap (`a ^= b; b ^= a; a ^= b;`) Pitfall:
//   If `a` and `b` are aliases to the SAME memory location (`&a == &b`),
//   `a ^= a` zeroes it out! Always prefer `std::swap(a, b)`.

// [SIMPLE-1] Prefix XOR `1 ^ 2 ^ ... ^ n` in O(1) via mod-4 periodicity:
//   n % 4 == 0 -> n | n % 4 == 1 -> 1 | n % 4 == 2 -> n + 1 | n % 4 == 3 -> 0
constexpr uint64_t xorOneToN(uint64_t n) {
    switch (n & 3ULL) {
        case 0: return n;
        case 1: return 1ULL;
        case 2: return n + 1ULL;
        default: return 0ULL;
    }
}

// Range XOR `[L .. R]` in O(1): `xorOneToN(R) ^ xorOneToN(L - 1)`
constexpr uint64_t xorRange(uint64_t L, uint64_t R) {
    return xorOneToN(R) ^ (L > 0 ? xorOneToN(L - 1ULL) : 0ULL);
}

// [SIMPLE-2] Single Number I (every element appears twice except one):
int singleNumberTwice(const std::vector<int>& nums) {
    int acc = 0;
    for (int x : nums) acc ^= x;
    return acc;
}

// [SIMPLE-3] Missing Number in `[0 .. N]` without integer overflow:
int findMissingZeroToN(const std::vector<int>& nums) {
    int x = static_cast<int>(nums.size());
    for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
        x ^= i ^ nums[static_cast<size_t>(i)];
    }
    return x;
}

// ============================================================================
// LEVEL 2 — PHASE 3: SINGLE NUMBER III (2 UNIQUES) & SINGLE NUMBER II (3X)
// ============================================================================

// [HARD-1] Single Number III (LeetCode 260):
// Every element appears twice EXCEPT two distinct elements `a` and `b`.
//   1. XOR everything -> `xorAll = a ^ b` (guaranteed != 0 since a != b).
//   2. Isolate the lowest set bit `diffBit = xorAll & (~xorAll + 1U)` where `a`
//      and `b` MUST differ (one has bit=1, the other has bit=0).
//   3. Partition numbers by `(x & diffBit) != 0` and XOR each group separately!
std::pair<int, int> twoUniqueNumbers(const std::vector<int>& nums) {
    uint32_t xorAll = 0;
    for (int x : nums) xorAll ^= static_cast<uint32_t>(x);

    uint32_t diffBit = xorAll & (~xorAll + 1U);
    uint32_t groupA = 0;
    uint32_t groupB = 0;
    for (int x : nums) {
        uint32_t ux = static_cast<uint32_t>(x);
        if (ux & diffBit) groupA ^= ux;
        else groupB ^= ux;
    }
    int a = static_cast<int>(groupA);
    int b = static_cast<int>(groupB);
    if (a > b) std::swap(a, b);
    return {a, b};
}

// [HARD-2] Single Number II (LeetCode 137 — every element 3x except one):
// Two-bit mod-3 counter per bit position in O(N) time and O(1) space:
//   `ones = (ones ^ x) & ~twos;`
//   `twos = (twos ^ x) & ~ones;`
int singleNumberThreeTimes(const std::vector<int>& nums) {
    uint32_t ones = 0;
    uint32_t twos = 0;
    for (int x : nums) {
        uint32_t ux = static_cast<uint32_t>(x);
        ones = (ones ^ ux) & ~twos;
        twos = (twos ^ ux) & ~ones;
    }
    return static_cast<int>(ones);
}

// ============================================================================
// LEVEL 2 — PHASE 4: COUNT SUBARRAYS WITH XOR == K (O(N))
// ============================================================================
// `xor(j..i) == k`  <=>  `pref[i] ^ pref[j - 1] == k`
//                   <=>  `pref[j - 1] == pref[i] ^ k`!

long long countSubarraysWithXorK(const std::vector<int>& nums, int k) {
    std::unordered_map<int, int> freq;
    freq.reserve(nums.size() + 1);
    freq[0] = 1;

    int pref = 0;
    long long total = 0;
    for (int x : nums) {
        pref ^= x;
        if (auto it = freq.find(pref ^ k); it != freq.end()) {
            total += it->second;
        }
        ++freq[pref];
    }
    return total;
}

// ============================================================================
// LEVEL 2 — PHASE 5: MAXIMUM XOR PAIR VIA 31-BIT BINARY TRIE
// ============================================================================
// Classic Hard Pattern (LeetCode 421):
//   Insert every number (MSB bit 30 down to LSB bit 0) into a flat-vector
//   Binary Trie. To maximize `x ^ y`, at each bit `b` of `x`, greedily walk
//   the OPPOSITE child `1 - bit` if it exists!

int maxXorPairTrie(const std::vector<int>& nums) {
    if (nums.size() < 2) return 0;
    struct TrieNode {
        int child[2] = {-1, -1};
    };
    std::vector<TrieNode> trie(1);
    trie.reserve(nums.size() * 32 + 1);

    auto insert = [&](int num) {
        int cur = 0;
        for (int b = 30; b >= 0; --b) {
            int bit = (num >> b) & 1;
            if (trie[static_cast<size_t>(cur)].child[bit] == -1) {
                trie[static_cast<size_t>(cur)].child[bit] =
                    static_cast<int>(trie.size());
                trie.emplace_back();
            }
            cur = trie[static_cast<size_t>(cur)].child[bit];
        }
    };

    auto queryBestXor = [&](int num) {
        int cur = 0;
        int ans = 0;
        for (int b = 30; b >= 0; --b) {
            int bit = (num >> b) & 1;
            int want = 1 - bit;
            if (trie[static_cast<size_t>(cur)].child[want] != -1) {
                ans |= (1 << b);
                cur = trie[static_cast<size_t>(cur)].child[want];
            } else {
                cur = trie[static_cast<size_t>(cur)].child[bit];
            }
        }
        return ans;
    };

    insert(nums[0]);
    int best = 0;
    for (size_t i = 1; i < nums.size(); ++i) {
        best = std::max(best, queryBestXor(nums[i]));
        insert(nums[i]);
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced Toggle & `twoUniqueNumbers({1,2,1,3,2,5})` ===\n";
    uint8_t mask = 1U << 1;
    mask ^= (1U << 1); // 0
    mask ^= (1U << 1); // 2
    assert(mask == 2);

    // xorAll = 3 ^ 5 = 6 (0b110), diffBit = 0b010 (bit 1)
    // Group (bit1 == 1): {2, 2, 3} -> XOR = 3
    // Group (bit1 == 0): {1, 1, 5} -> XOR = 5
    auto [u1, u2] = twoUniqueNumbers({1, 2, 1, 3, 2, 5});
    std::cout << "  Two uniques = (" << u1 << ", " << u2 << ")\n";

    std::cout << "\n=== Phase 6B: Traced `maxXorPairTrie({3, 10, 5, 25, 2, 8})` ===\n";
    // 5 (00101) ^ 25 (11001) = 28 (11100)!
    std::cout << "  Max XOR pair = "
              << maxXorPairTrie({3, 10, 5, 25, 2, 8}) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    assert(xorOneToN(4) == 4 && xorOneToN(5) == 1 && xorOneToN(6) == 7);
    assert(xorRange(3, 5) == (3 ^ 4 ^ 5));
    assert(singleNumberTwice({4, 1, 2, 1, 2}) == 4);
    assert(findMissingZeroToN({3, 0, 1}) == 2);

    // Phase 3 tests: Single Number II & III
    assert((twoUniqueNumbers({1, 2, 1, 3, 2, 5}) == std::pair<int, int>{3, 5}));
    assert(singleNumberThreeTimes({0, 1, 0, 1, 0, 1, 99}) == 99);

    // Phase 4 tests: Subarrays XOR == K
    assert(countSubarraysWithXorK({4, 2, 2, 6, 4}, 6) == 4);
    assert(countSubarraysWithXorK({5, 6, 7, 8, 9}, 5) == 2);

    // Phase 5 tests: Max XOR Binary Trie
    assert(maxXorPairTrie({3, 10, 5, 25, 2, 8}) == 28);
    assert(maxXorPairTrie({14, 70, 53, 83, 49, 91, 36, 80, 92, 51, 66, 70}) == 127);

    std::cout << "\n[PASS] All G04 bitwise-XOR assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
