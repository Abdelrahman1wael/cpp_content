// J02. Therapy Duration Conversions (Hours, Minutes, Seconds)
// CerebraCare Context: Convert total rehabilitation hours into minutes and
//   seconds for session timers and weekly therapy quota tracking.
// Concepts: Arithmetic unit conversion, integer/floating-point division
// Target Complexity: O(1) time, O(1) space

#include <iostream>

int main() {
    double hours = 1.5; // e.g., 1.5-hour combined PT + OT block
    double minutes = hours * 60.0;
    double seconds = minutes * 60.0;

    std::cout << hours << " hours = " << minutes << " minutes = "
              << seconds << " seconds\n";

    int totalSeconds = 5430;
    int h = totalSeconds / 3600;
    int m = (totalSeconds % 3600) / 60;
    int s = totalSeconds % 60;
    std::cout << totalSeconds << "s formatted -> "
              << h << "h " << m << "m " << s << "s\n";
    return 0;
}
