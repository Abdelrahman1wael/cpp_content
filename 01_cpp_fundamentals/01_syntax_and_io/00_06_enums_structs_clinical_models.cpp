// 00_06. Enums, Structs & Clinical Triage Services
// CerebraCare Context: Model Cerebral Palsy clinical subtypes, recommend tailored
//   therapy tracks, count mobility-aid needs, and compute subtype averages.
// Concepts: enum class, struct methods, clinical classification services
// Target Complexity: O(N) for roster aggregation, O(1) per patient

#include <iostream>
#include <map>
#include <string>
#include <vector>

enum class CpSubtype { Spastic, Dyskinetic, Ataxic, Mixed };

std::string subtypeToString(CpSubtype type) {
    switch (type) {
        case CpSubtype::Spastic:    return "Spastic";
        case CpSubtype::Dyskinetic: return "Dyskinetic";
        case CpSubtype::Ataxic:     return "Ataxic";
        case CpSubtype::Mixed:      return "Mixed";
    }
    return "Unknown";
}

struct PatientAssessment {
    int id;
    std::string name;
    CpSubtype subtype;
    int gmfcsLevel;
    int motorScore;

    bool needsMobilityAid() const { return gmfcsLevel >= 3; }

    void printSummary() const {
        std::cout << "ID " << id << " | " << name
                  << " | Type: " << subtypeToString(subtype)
                  << " | GMFCS-" << gmfcsLevel
                  << " | Score: " << motorScore
                  << (needsMobilityAid() ? " [Mobility Aid]" : " [Independent]") << "\n";
    }
};

// --- New Clinical Services ---

std::string recommendTherapyFocusService(const PatientAssessment& p) {
    if (p.subtype == CpSubtype::Spastic) return "Stretching + Gait Symmetry";
    if (p.subtype == CpSubtype::Dyskinetic) return "Postural Stabilization + AAC";
    if (p.subtype == CpSubtype::Ataxic) return "Balance Board + Core Control";
    return "Multidisciplinary PT + OT";
}

int countMobilityAidPatientsService(const std::vector<PatientAssessment>& clinic) {
    int count = 0;
    for (const auto& p : clinic) {
        if (p.needsMobilityAid()) ++count;
    }
    return count;
}

std::map<std::string, double> averageScoreBySubtypeService(const std::vector<PatientAssessment>& clinic) {
    std::map<std::string, std::pair<int, int>> acc;
    for (const auto& p : clinic) {
        std::string key = subtypeToString(p.subtype);
        acc[key].first += p.motorScore;
        acc[key].second += 1;
    }
    std::map<std::string, double> out;
    for (const auto& [k, v] : acc) out[k] = static_cast<double>(v.first) / v.second;
    return out;
}

int main() {
    std::vector<PatientAssessment> clinic = {
        {101, "Maya",   CpSubtype::Spastic,    2, 82},
        {102, "Omar",   CpSubtype::Dyskinetic, 3, 68},
        {103, "Nour",   CpSubtype::Ataxic,     1, 90},
        {104, "Kareem", CpSubtype::Mixed,      4, 54}
    };

    std::cout << "=== CerebraCare Clinical Roster & Services ===\n";
    for (const auto& p : clinic) {
        p.printSummary();
        std::cout << "   Recommended Focus: " << recommendTherapyFocusService(p) << "\n";
    }
    std::cout << "Patients needing mobility aids: " << countMobilityAidPatientsService(clinic) << "\n";
    return 0;
}
