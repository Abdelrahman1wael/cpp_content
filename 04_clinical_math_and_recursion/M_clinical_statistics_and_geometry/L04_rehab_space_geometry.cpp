// J04. Geometry - Rehabilitation Mat & Gait-Lab Floor Zones
// CerebraCare Context: Compute areas and perimeters of therapy mats, balance
//   zones, and parallel-bar walkways (rectangle, square, triangle, circle, trapezoid).
// Concepts: Geometric formulas, <cmath>, M_PI / pi constant
// Target Complexity: O(1) per calculation

#include <cmath>
#include <iomanip>
#include <iostream>

constexpr double kPi = 3.14159265358979323846;

double rectangleArea(double w, double h) { return w * h; }
double rectanglePerimeter(double w, double h) { return 2.0 * (w + h); }
double triangleArea(double base, double height) { return 0.5 * base * height; }
double circleArea(double r) { return kPi * r * r; }
double trapezoidArea(double a, double b, double h) { return 0.5 * (a + b) * h; }

int main() {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "=== CerebraCare Rehab Zone Dimensions ===\n";
    std::cout << "Gait Walkway (6.0m x 1.5m) Area      : " << rectangleArea(6.0, 1.5) << " m^2\n";
    std::cout << "Gait Walkway Perimeter               : " << rectanglePerimeter(6.0, 1.5) << " m\n";
    std::cout << "Balance Ramp Triangle (2.0m x 0.8m)  : " << triangleArea(2.0, 0.8) << " m^2\n";
    std::cout << "Circular Turn Mat (r=1.2m) Area      : " << circleArea(1.2) << " m^2\n";
    std::cout << "Trapezoid Therapy Mat (2, 3, h=1.5)  : " << trapezoidArea(2.0, 3.0, 1.5) << " m^2\n";
    return 0;
}
