// M04. Sieve of Eratosthenes & Modular Patient ID Checksums
// CerebraCare Context: Precompute prime tables via the Sieve of Eratosthenes and
//   validate CerebraCare patient IDs using weighted modular checksums.
// Concepts: Sieve of Eratosthenes O(N log log N), modular arithmetic checksum
// Target Complexity: Sieve O(N log log N), Checksum O(D) for D digits

#include <iostream>
#include <string>
#include <vector>

std::vector<int> sievePrimes(int limit) {
    std::vector<bool> isPrime(limit + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int p = 2; p * p <= limit; ++p) {
        if (isPrime[p]) {
            for (int m = p * p; m <= limit; m += p) isPrime[m] = false;
        }
    }
    std::vector<int> primes;
    for (int i = 2; i <= limit; ++i) {
        if (isPrime[i]) primes.push_back(i);
    }
    return primes;
}

int computeMod11Checksum(const std::string& digits) {
    int sum = 0;
    for (size_t i = 0; i < digits.size(); ++i) {
        sum += (digits[i] - '0') * static_cast<int>(i + 1);
    }
    return sum % 11;
}

int main() {
    auto primes = sievePrimes(30);
    std::cout << "Primes <= 30: ";
    for (int p : primes) std::cout << p << " ";
    std::cout << "\nID '1042' mod-11 checksum digit: " << computeMod11Checksum("1042") << "\n";
    return 0;
}
