// 00_02. I/O Formatting, Precision & Clinical Report Services
// CerebraCare Context: Print aligned clinical gait-analysis & spasticity tables,
//   plus summary statistics and high-spasticity alert banners.
// Concepts: <iomanip>, std::setw, std::fixed, std::setprecision, reporting services
// Target Complexity: O(N) to format and summarize N clinical rows

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

struct GaitSession {
    int id;
    std::string patient;
    double cadenceStepsPerMin;
    double strideMeters;
    double ashworthScore;
};

// --- New Clinical Services ---

void printCohortSummaryService(const std::vector<GaitSession>& sessions) {
    if (sessions.empty()) return;
    double sumCadence = 0.0, sumStride = 0.0, maxAshworth = 0.0;
    for (const auto& s : sessions) {
        sumCadence += s.cadenceStepsPerMin;
        sumStride += s.strideMeters;
        maxAshworth = std::max(maxAshworth, s.ashworthScore);
    }
    double n = static_cast<double>(sessions.size());
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n[Cohort Summary] Avg Cadence: " << (sumCadence / n)
              << " spm | Avg Stride: " << (sumStride / n)
              << " m | Peak Ashworth: " << std::setprecision(1) << maxAshworth << "\n";
}

void printSpasticityAlertService(const std::vector<GaitSession>& sessions, double threshold) {
    std::cout << "[Spasticity Alerts >= " << std::fixed << std::setprecision(1) << threshold << "]: ";
    bool any = false;
    for (const auto& s : sessions) {
        if (s.ashworthScore >= threshold) {
            std::cout << s.patient << "(" << s.ashworthScore << ") ";
            any = true;
        }
    }
    if (!any) std::cout << "None";
    std::cout << "\n";
}

int main() {
    std::vector<GaitSession> sessions = {
        {101, "Maya", 88.456, 0.742, 1.5},
        {102, "Omar", 72.129, 0.618, 2.0},
        {103, "Nour", 95.804, 0.815, 1.0}
    };

    std::cout << "=== CerebraCare Gait & Spasticity Report ===\n";
    std::cout << std::left << std::setw(6) << "ID" << std::setw(10) << "Patient"
              << std::right << std::setw(14) << "Cadence(spm)"
              << std::setw(12) << "Stride(m)" << std::setw(12) << "Ashworth\n";
    std::cout << std::string(54, '-') << "\n";

    std::cout << std::fixed << std::setprecision(2);
    for (const auto& s : sessions) {
        std::cout << std::left << std::setw(6) << s.id << std::setw(10) << s.patient
                  << std::right << std::setw(14) << s.cadenceStepsPerMin
                  << std::setw(12) << s.strideMeters
                  << std::setw(12) << std::setprecision(1) << s.ashworthScore
                  << std::setprecision(2) << "\n";
    }

    printCohortSummaryService(sessions);
    printSpasticityAlertService(sessions, 2.0);
    return 0;
}
