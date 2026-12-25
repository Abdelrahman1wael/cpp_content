// ZD01. [CF ~1100] Modular Schedule Rotations & Binary Exponentiation (Simple -> Medium -> Hard)
// CerebraCare Context: Rotate therapy-station assignments across K stations and
//   compute fast modular powers for cyclic weekly schedule projections.
// Concepts: Modulo wrap-around, std::rotate, binary exponentiation (binpow)
// Complexity: O(N) rotation, O(log E) binpow

#include <algorithm>
#include <iostream>
#include <vector>

// [SIMPLE] Next station index in a cyclic K-station circuit
int nextStation(int cur, int step, int totalStations) {
    return ((cur + step) % totalStations + totalStations) % totalStations;
}

// [MEDIUM] Rotate a therapist roster by `shift` positions
void rotateRoster(std::vector<int>& roster, int shift) {
    if (roster.empty()) return;
    int n = static_cast<int>(roster.size());
    int k = ((shift % n) + n) % n;
    std::rotate(roster.begin(), roster.begin() + k, roster.end());
}

// [HARD] Fast modular exponentiation: (base^exp) % mod in O(log exp)
long long modPow(long long base, long long exp, long long mod) {
    long long res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}

int main() {
    std::vector<int> roster = {101, 102, 103, 104};
    rotateRoster(roster, 1);
    std::cout << "Rotated first therapist: " << roster[0] << "\n";
    std::cout << "Next station from 3 (+2 mod 5): " << nextStation(3, 2, 5) << "\n";
    std::cout << "2^10 mod 1000000007 = " << modPow(2, 10, 1000000007LL) << "\n";
    return 0;
}
