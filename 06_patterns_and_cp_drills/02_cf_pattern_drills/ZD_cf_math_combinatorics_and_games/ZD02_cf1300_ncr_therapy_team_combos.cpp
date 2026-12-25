// ZD02. [CF ~1300] Care-Team Combinatorics (nCr mod 1e9+7) (Simple -> Medium -> Hard)
// CerebraCare Context: Count how many distinct K-member multidisciplinary care
//   teams can be formed from N specialists using Pascal DP and Fermat's Theorem.
// Concepts: Combinatorics, Pascal's triangle DP, modular inverse via Fermat
// Complexity: O(N^2) Pascal, O(N + log M) Fermat nCr

#include <iostream>
#include <vector>

constexpr long long kMod = 1000000007LL;

// [SIMPLE] Direct small nCr without overflow
long long nCrSmall(int n, int r) {
    if (r < 0 || r > n) return 0;
    if (r > n - r) r = n - r;
    long long res = 1;
    for (int i = 1; i <= r; ++i) {
        res = res * (n - r + i) / i;
    }
    return res;
}

// [MEDIUM] Pascal's Triangle DP table mod 1e9+7
std::vector<std::vector<long long>> buildPascal(int maxN) {
    std::vector<std::vector<long long>> c(maxN + 1, std::vector<long long>(maxN + 1, 0));
    for (int i = 0; i <= maxN; ++i) {
        c[i][0] = c[i][i] = 1;
        for (int j = 1; j < i; ++j) {
            c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % kMod;
        }
    }
    return c;
}

// [HARD] Modular nCr using precomputed factorials & Fermat's Little Theorem
long long modPow(long long a, long long e) {
    long long res = 1;
    a %= kMod;
    while (e > 0) {
        if (e & 1) res = (res * a) % kMod;
        a = (a * a) % kMod;
        e >>= 1;
    }
    return res;
}

long long nCrFermat(int n, int r) {
    if (r < 0 || r > n) return 0;
    std::vector<long long> fact(n + 1, 1);
    for (int i = 1; i <= n; ++i) fact[i] = (fact[i - 1] * i) % kMod;
    long long denom = (fact[r] * fact[n - r]) % kMod;
    return (fact[n] * modPow(denom, kMod - 2)) % kMod;
}

int main() {
    auto pascal = buildPascal(10);
    std::cout << "C(10, 3) small/Pascal/Fermat: " << nCrSmall(10, 3) << " / "
              << pascal[10][3] << " / " << nCrFermat(10, 3) << "\n";
    return 0;
}
