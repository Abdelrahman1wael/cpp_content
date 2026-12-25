// K01. Factorial & Fibonacci - Recursive vs Iterative Progression
// CerebraCare Context: Model combinatorial exercise permutations (factorial)
//   and progressive step-load targets (Fibonacci) while comparing O(2^N) vs O(N).
// Concepts: Base case, recursive tree vs iterative DP, time complexity trade-offs
// Target Complexity: Factorial O(N), Fibonacci recursive O(2^N), iterative O(N)

#include <iostream>
#include <vector>

long long factorial(int n) {
    return (n <= 1) ? 1 : static_cast<long long>(n) * factorial(n - 1);
}

int fibonacciRecursive(int n) {
    if (n <= 1) return n;
    return fibonacciRecursive(n - 1) + fibonacciRecursive(n - 2);
}

std::vector<int> fibonacciIterative(int count) {
    std::vector<int> seq;
    if (count <= 0) return seq;
    seq.push_back(0);
    if (count == 1) return seq;
    seq.push_back(1);
    for (int i = 2; i < count; ++i) {
        seq.push_back(seq[i - 1] + seq[i - 2]);
    }
    return seq;
}

int main() {
    std::cout << "Exercise permutations (5!): " << factorial(5) << "\n";
    std::cout << "Fib(6) recursive          : " << fibonacciRecursive(6) << "\n";
    std::cout << "Progressive load targets  : ";
    for (int v : fibonacciIterative(8)) std::cout << v << " ";
    std::cout << "\n";
    return 0;
}
