// ZD03. [CF ~1500] Nim Game Theory - Gamified Rehab Turn Strategy (Simple -> Medium -> Hard)
// CerebraCare Context: In a gamified pediatric PT session (two-player token
//   pickup across N exercise stations), determine winning states via Nim XOR sum.
// Concepts: Sprague-Grundy / Nim XOR sum, optimal winning move
// Complexity: O(N) time, O(1) extra space

#include <iostream>
#include <utility>
#include <vector>

// [SIMPLE] Single-pile game: first player wins iff pile > 0
bool firstWinsSinglePile(int tokens) { return tokens > 0; }

// [MEDIUM] Multi-pile Nim: first player has winning strategy iff XOR sum != 0
int nimXorSum(const std::vector<int>& piles) {
    int x = 0;
    for (int p : piles) x ^= p;
    return x;
}

// [HARD] Find a winning move (pileIndex, tokensToRemove), or {-1, 0} if losing
std::pair<int, int> findWinningMove(const std::vector<int>& piles) {
    int x = nimXorSum(piles);
    if (x == 0) return {-1, 0};
    for (size_t i = 0; i < piles.size(); ++i) {
        int target = piles[i] ^ x;
        if (target < piles[i]) {
            return {static_cast<int>(i), piles[i] - target};
        }
    }
    return {-1, 0};
}

int main() {
    std::vector<int> stations = {3, 4, 5};
    auto [idx, removeCnt] = findWinningMove(stations);
    if (idx != -1) {
        std::cout << "Winning move: remove " << removeCnt
                  << " tokens from station " << idx << "\n";
    } else {
        std::cout << "Losing position (XOR=0).\n";
    }
    return 0;
}
