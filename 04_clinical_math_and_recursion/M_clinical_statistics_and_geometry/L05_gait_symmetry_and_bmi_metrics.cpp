// L05. Gait Symmetry Index, Stride Velocity & Clinical Z-Score
// CerebraCare Context: Evaluate hemiplegic/diplegic gait asymmetry between left
//   and right legs and compute how many standard deviations a score is from cohort norm.
// Concepts: Symmetry Index (Robinson formula), gait velocity, Z-score
// Target Complexity: O(1)

#include <cmath>
#include <iomanip>
#include <iostream>

// Robinson Symmetry Index (%): 0% = perfect symmetry between left & right steps
double gaitSymmetryIndexPercent(double leftStepCm, double rightStepCm) {
    double avg = 0.5 * (leftStepCm + rightStepCm);
    if (avg <= 0.0) return 0.0;
    return (std::abs(leftStepCm - rightStepCm) / avg) * 100.0;
}

double clinicalZScore(double patientScore, double cohortMean, double cohortStdDev) {
    return (cohortStdDev > 0.0) ? (patientScore - cohortMean) / cohortStdDev : 0.0;
}

int main() {
    std::cout << std::fixed << std::setprecision(2);
    double leftStep = 44.0, rightStep = 50.0;
    std::cout << "Gait Symmetry Index: " << gaitSymmetryIndexPercent(leftStep, rightStep) << "%\n";
    std::cout << "Patient Z-Score    : " << clinicalZScore(84.0, 75.0, 6.0) << " SD\n";
    return 0;
}
