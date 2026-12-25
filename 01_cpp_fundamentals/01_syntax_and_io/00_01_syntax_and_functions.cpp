// 00_01. C++ Syntax, Control Flow, Functions & Intake Services
// CerebraCare Context: Classify GMFCS I-V tiers, project & update motor scores,
//   and provide clinical intake services (weekly frequency, progress %, goal check).
// Concepts: Primitive types, switch, loops, references, overloading, clinical services
// Target Complexity: O(N) for session loop, O(1) for service helpers

#include <iostream>
#include <string>
#include <vector>

std::string classifyGmfcsTier(int gmfcsLevel) {
    switch (gmfcsLevel) {
        case 1: return "Level I  - Walks without limitations";
        case 2: return "Level II - Walks with limitations (stairs/uneven terrain)";
        case 3: return "Level III- Walks using a hand-held mobility device";
        case 4: return "Level IV - Self-mobility with limitations (powered mobility)";
        case 5: return "Level V  - Transported in a manual wheelchair";
        default: return "Unknown GMFCS Level";
    }
}

int projectNextScore(int currentScore, int weeklyGain = 3) {
    return (currentScore + weeklyGain > 100) ? 100 : currentScore + weeklyGain;
}

void applyTherapyBonus(int& motorScore, int bonus) {
    motorScore = (motorScore + bonus > 100) ? 100 : motorScore + bonus;
}

int totalTherapyMinutes(int sessions, int minutesPerSession) {
    return sessions * minutesPerSession;
}

double totalTherapyMinutes(double hours) {
    return hours * 60.0;
}

// --- New Clinical Services ---

// Service 1: Recommend weekly PT/OT frequency based on GMFCS severity
int recommendSessionFrequency(int gmfcsLevel) {
    if (gmfcsLevel <= 1) return 2;
    if (gmfcsLevel <= 3) return 4;
    return 5;
}

// Service 2: Calculate percentage improvement from baseline to current score
double calculateWeeklyProgressPercent(int baselineScore, int currentScore) {
    if (baselineScore <= 0) return 0.0;
    return (static_cast<double>(currentScore - baselineScore) / baselineScore) * 100.0;
}

// Service 3: Check if patient achieved their target motor score
bool isGoalAchieved(int currentScore, int targetScore) {
    return currentScore >= targetScore;
}

int main() {
    std::string patientName = "Layla";
    int gmfcsLevel = 2;
    int baselineScore = 70;
    int motorScore = 74;

    std::cout << "=== CerebraCare Patient Intake & Services ===\n";
    std::cout << "Patient: " << patientName << "\n";
    std::cout << "Profile: " << classifyGmfcsTier(gmfcsLevel) << "\n";
    std::cout << "Recommended Weekly Sessions : " << recommendSessionFrequency(gmfcsLevel) << "/week\n";

    applyTherapyBonus(motorScore, 6);
    std::cout << "Updated Score               : " << motorScore << "\n";
    std::cout << "Progress vs Baseline        : +"
              << calculateWeeklyProgressPercent(baselineScore, motorScore) << "%\n";
    std::cout << "Target (80) Achieved?       : " << (isGoalAchieved(motorScore, 80) ? "Yes" : "No") << "\n";

    std::cout << "Weekly PT (4 x 45 min)      : " << totalTherapyMinutes(4, 45) << " min\n";
    std::cout << "Home OT (1.5 hr)            : " << totalTherapyMinutes(1.5) << " min\n";
    return 0;
}
