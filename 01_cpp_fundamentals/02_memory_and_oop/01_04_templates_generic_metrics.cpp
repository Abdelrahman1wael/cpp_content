// 01_04. C++ Templates - Generic Clinical Metrics & Normalization Services
// CerebraCare Context: Provide reusable template utilities for clamping scores,
//   buffering telemetry, validating clinical ranges, and normalizing percentages.
// Concepts: Function templates, class templates, generic range validation
// Target Complexity: O(1) clamp/validate/normalize, O(N) average

#include <iostream>
#include <vector>

template <typename T>
T clampMetric(T value, T low, T high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

template <typename T>
class ClinicalBuffer {
private:
    std::vector<T> samples;
public:
    void add(const T& v) { samples.push_back(v); }
    double average() const {
        if (samples.empty()) return 0.0;
        double sum = 0.0;
        for (const auto& s : samples) sum += static_cast<double>(s);
        return sum / static_cast<double>(samples.size());
    }
};

// --- New Clinical Services ---

template <typename T>
class ClinicalRangeValidator {
private:
    T minAllowed;
    T maxAllowed;
public:
    ClinicalRangeValidator(T lo, T hi) : minAllowed(lo), maxAllowed(hi) {}

    bool isInRange(T value) const {
        return value >= minAllowed && value <= maxAllowed;
    }

    double normalizePercent(T value) const {
        if (maxAllowed <= minAllowed) return 0.0;
        T clamped = clampMetric(value, minAllowed, maxAllowed);
        return (static_cast<double>(clamped - minAllowed) /
                static_cast<double>(maxAllowed - minAllowed)) * 100.0;
    }
};

int main() {
    ClinicalRangeValidator<int> motorValidator(0, 100);
    ClinicalRangeValidator<double> ashworthValidator(0.0, 4.0);

    std::cout << "Motor 82 valid? " << (motorValidator.isInRange(82) ? "Yes" : "No") << "\n";
    std::cout << "Ashworth 1.5 normalized: " << ashworthValidator.normalizePercent(1.5) << "%\n";

    ClinicalBuffer<double> cadenceBuf;
    cadenceBuf.add(78.5);
    cadenceBuf.add(82.0);
    std::cout << "Average gait cadence: " << cadenceBuf.average() << " spm\n";
    return 0;
}
