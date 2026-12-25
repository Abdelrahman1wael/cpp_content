// 03_03. Exceptions, RAII Guards & Batch Clinical Import Service
// CerebraCare Context: Validate clinical input bounds with custom exceptions,
//   guarantee Gait-Lab lock release via RAII, and import batches safely.
// Concepts: Custom std::runtime_error, try/catch, RAII scope guard, batch service
// Target Complexity: O(N) batch validation

#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class ClinicalValidationException : public std::invalid_argument {
public:
    explicit ClinicalValidationException(const std::string& msg)
        : std::invalid_argument(msg) {}
};

class SessionLockGuard {
private:
    std::string room;
public:
    explicit SessionLockGuard(std::string r) : room(std::move(r)) {}
    ~SessionLockGuard() = default;
    const std::string& roomName() const { return room; }
};

void recordMotorScore(int gmfcs, int score) {
    SessionLockGuard guard("Gait-Lab-1");
    if (gmfcs < 1 || gmfcs > 5) {
        throw ClinicalValidationException("GMFCS level must be between 1 and 5.");
    }
    if (score < 0 || score > 100) {
        throw ClinicalValidationException("Motor score must be between 0 and 100.");
    }
}

// --- New Clinical Service ---

struct ImportSummary {
    int accepted = 0;
    int rejected = 0;
};

ImportSummary batchImportAssessmentsService(const std::vector<std::pair<int, int>>& records) {
    ImportSummary summary;
    for (const auto& [gmfcs, score] : records) {
        try {
            recordMotorScore(gmfcs, score);
            ++summary.accepted;
        } catch (const ClinicalValidationException& ex) {
            ++summary.rejected;
            std::cout << "[Rejected Record] " << ex.what() << "\n";
        }
    }
    return summary;
}

int main() {
    auto res = batchImportAssessmentsService({{2, 84}, {7, 80}, {3, 72}, {1, 120}});
    std::cout << "Batch Import -> Accepted: " << res.accepted
              << ", Rejected: " << res.rejected << "\n";
    return 0;
}
