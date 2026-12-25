// 00_04. File Handling - Persistent Patient Session Log Services
// CerebraCare Context: Write, append, query by patient ID, and export
//   flagged low-score sessions from persistent clinical CSV logs.
// Concepts: std::ofstream, std::ifstream, service encapsulation
// Target Complexity: O(L) where L is the number of lines in the log

#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// --- New Clinical Services ---

bool writeLogHeaderService(const std::string& path) {
    std::ofstream out(path);
    if (!out.is_open()) return false;
    out << "PatientID,Activity,DurationMin,MotorScore\n";
    return true;
}

bool appendSessionService(const std::string& path, int patientId,
                          const std::string& activity, int durationMin, int score) {
    std::ofstream out(path, std::ios::app);
    if (!out.is_open()) return false;
    out << patientId << "," << activity << "," << durationMin << "," << score << "\n";
    return true;
}

int countPatientSessionsService(const std::string& path, int targetPatientId) {
    std::ifstream in(path);
    if (!in.is_open()) return 0;
    std::string line;
    std::getline(in, line); // skip header
    int count = 0;
    std::string prefix = std::to_string(targetPatientId) + ",";
    while (std::getline(in, line)) {
        if (line.rfind(prefix, 0) == 0) ++count;
    }
    return count;
}

std::vector<std::string> findLowScoreAlertsService(const std::string& path, int minSafeScore) {
    std::vector<std::string> alerts;
    std::ifstream in(path);
    if (!in.is_open()) return alerts;
    std::string line;
    std::getline(in, line); // skip header
    while (std::getline(in, line)) {
        auto lastComma = line.rfind(',');
        if (lastComma != std::string::npos) {
            int score = std::stoi(line.substr(lastComma + 1));
            if (score < minSafeScore) alerts.push_back(line);
        }
    }
    return alerts;
}

int main() {
    const std::string logPath = "cerebracare_session_log.txt";
    writeLogHeaderService(logPath);
    appendSessionService(logPath, 101, "GaitTraining", 45, 78);
    appendSessionService(logPath, 101, "HandDexterityOT", 30, 82);
    appendSessionService(logPath, 102, "BalanceBoard", 40, 64);

    std::cout << "Patient 101 logged sessions: " << countPatientSessionsService(logPath, 101) << "\n";
    auto alerts = findLowScoreAlertsService(logPath, 70);
    std::cout << "Low-score alerts (<70): " << alerts.size() << "\n";
    for (const auto& a : alerts) std::cout << "  -> " << a << "\n";

    std::remove(logPath.c_str());
    return 0;
}
