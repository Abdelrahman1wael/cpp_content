// J01. Clinical Statistics - Mean, Median, Mode, Variance & Std Dev
// CerebraCare Context: Analyze weekly motor-assessment or gait-cadence scores
//   for Cerebral Palsy patients to measure central tendency and consistency.
// Concepts: Mean, Median, Mode (unordered_map), Variance, Standard Deviation
// Target Complexity: Mean/Var/Mode O(N), Median O(N log N)

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <unordered_map>
#include <vector>

double computeMean(const std::vector<int>& data) {
    if (data.empty()) return 0.0;
    double sum = 0.0;
    for (int x : data) sum += x;
    return sum / static_cast<double>(data.size());
}

double computeMedian(std::vector<int> data) {
    if (data.empty()) return 0.0;
    std::sort(data.begin(), data.end());
    size_t n = data.size();
    return (n % 2 == 0)
               ? (data[n / 2 - 1] + data[n / 2]) / 2.0
               : static_cast<double>(data[n / 2]);
}

std::vector<int> computeModes(const std::vector<int>& data) {
    std::unordered_map<int, int> freq;
    int maxFreq = 0;
    for (int x : data) maxFreq = std::max(maxFreq, ++freq[x]);
    std::vector<int> modes;
    for (const auto& [val, count] : freq) {
        if (count == maxFreq) modes.push_back(val);
    }
    if (modes.size() == data.size()) return {};
    std::sort(modes.begin(), modes.end());
    return modes;
}

double computeVariance(const std::vector<int>& data, double mean) {
    if (data.empty()) return 0.0;
    double sumSq = 0.0;
    for (int x : data) {
        double diff = x - mean;
        sumSq += diff * diff;
    }
    return sumSq / static_cast<double>(data.size());
}

int main() {
    std::vector<int> cadenceSamples = {72, 75, 75, 78, 80, 80, 80, 83, 86};
    double mean = computeMean(cadenceSamples);
    double median = computeMedian(cadenceSamples);
    auto modes = computeModes(cadenceSamples);
    double variance = computeVariance(cadenceSamples, mean);
    double stdDev = std::sqrt(variance);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "=== CerebraCare Gait Cadence Statistics ===\n";
    std::cout << "Mean    : " << mean << " steps/min\n";
    std::cout << "Median  : " << median << " steps/min\n";
    std::cout << "Mode(s) : ";
    for (int m : modes) std::cout << m << " ";
    std::cout << "\nVariance: " << variance << "\n";
    std::cout << "Std Dev : " << stdDev << "\n";
    return 0;
}
