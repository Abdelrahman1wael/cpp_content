// J07. Number Theory & Digit Utilities
// CerebraCare Context: Foundational numeric checks (primality, parity, digit
//   sum/reversal, perfect/Armstrong/Adam/Ulam numbers, XOR swap) used in
//   patient ID checksums and algorithmic drills.
// Concepts: Modular arithmetic, sqrt(N) primality, digit extraction, XOR swap
// Target Complexity: Primality O(sqrt N), Digit ops O(log10 N), Parity/Swap O(1)

#include <cmath>
#include <iostream>
#include <unordered_set>
#include <vector>

bool isEven(int n) { return (n % 2) == 0; }

bool isPrime(int n) {
    if (n <= 1) return false;
    for (int i = 2; i * i <= n; ++i) {
        if (n % i == 0) return false;
    }
    return true;
}

int sumOfDigits(int n) {
    n = std::abs(n);
    int sum = 0;
    while (n > 0) { sum += n % 10; n /= 10; }
    return sum;
}

int reverseNumber(int n) {
    int rev = 0;
    while (n > 0) { rev = rev * 10 + (n % 10); n /= 10; }
    return rev;
}

bool isPerfectNumber(int n) {
    if (n <= 1) return false;
    int sum = 1;
    for (int i = 2; i * i <= n; ++i) {
        if (n % i == 0) {
            sum += i;
            if (i != n / i) sum += n / i;
        }
    }
    return sum == n;
}

bool isArmstrong(int n) {
    int digits = 0, tmp = n;
    while (tmp > 0) { ++digits; tmp /= 10; }
    int sum = 0;
    tmp = n;
    while (tmp > 0) {
        sum += static_cast<int>(std::pow(tmp % 10, digits));
        tmp /= 10;
    }
    return sum == n;
}

bool isAdamNumber(int n) {
    int sq = n * n;
    int revSq = reverseNumber(n) * reverseNumber(n);
    return reverseNumber(sq) == revSq;
}

std::vector<int> generateUlam(int count) {
    std::vector<int> ulam = {1, 2};
    std::unordered_set<int> seen = {1, 2};
    for (int candidate = 3; static_cast<int>(ulam.size()) < count; ++candidate) {
        int ways = 0;
        for (int x : ulam) {
            int y = candidate - x;
            if (y > x && seen.count(y)) ++ways;
            if (ways > 1) break;
        }
        if (ways == 1) {
            ulam.push_back(candidate);
            seen.insert(candidate);
        }
    }
    return ulam;
}

int main() {
    std::cout << "28 is even? " << isEven(28) << ", perfect? " << isPerfectNumber(28) << "\n";
    std::cout << "29 is prime? " << isPrime(29) << "\n";
    std::cout << "153 is Armstrong? " << isArmstrong(153) << "\n";
    std::cout << "12 is Adam? " << isAdamNumber(12) << "\n";
    std::cout << "Sum of digits(456): " << sumOfDigits(456)
              << ", Reverse(456): " << reverseNumber(456) << "\n";

    int a = 15, b = 27;
    a ^= b; b ^= a; a ^= b; // Swap without temporary variable
    std::cout << "After XOR swap: a=" << a << ", b=" << b << "\n";

    std::cout << "First 8 Ulam numbers: ";
    for (int u : generateUlam(8)) std::cout << u << " ";
    std::cout << "\n";
    return 0;
}
