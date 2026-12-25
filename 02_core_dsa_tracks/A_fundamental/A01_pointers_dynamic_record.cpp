// A1. Pointers - Dynamic Patient Record & Memory Lifecycle (Simple -> Medium -> Hard)
// CerebraCare Context: Manage Cerebral Palsy patient records on the heap,
//   adjust GMFCS-weighted motor scores, and clone/merge assessment snapshots safely.
// Concepts: Heap allocation, -> operator, deep copy, array of pointers, RAII cleanup
// Target Complexity: O(1) per record update, O(N) for cohort average

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Patient {
    int id;
    std::string name;
    int gmfcsLevel; // 1..5
    int motorScore; // 0..100
};

// [SIMPLE] Allocate a single Patient on the heap
Patient* createPatient(int id, const std::string& name, int gmfcs, int score) {
    return new Patient{id, name, gmfcs, std::clamp(score, 0, 100)};
}

// [SIMPLE] Update motorScore safely via pointer
void applyMotorGain(Patient* p, int delta) {
    if (!p) return;
    p->motorScore = std::clamp(p->motorScore + delta, 0, 100);
}

// [MEDIUM] Deep-copy a Patient record so edits don't mutate the baseline snapshot
Patient* clonePatientSnapshot(const Patient* src) {
    if (!src) return nullptr;
    return new Patient{src->id, src->name + " (Snapshot)", src->gmfcsLevel, src->motorScore};
}

// [MEDIUM] Compute average motor score across a pointer-based cohort
double cohortAverageScore(const std::vector<Patient*>& cohort) {
    if (cohort.empty()) return 0.0;
    double sum = 0.0;
    int count = 0;
    for (const Patient* p : cohort) {
        if (p) {
            sum += p->motorScore;
            ++count;
        }
    }
    return count > 0 ? sum / count : 0.0;
}

// [HARD] Find highest-priority patient needing assistive review (highest GMFCS, lowest score)
Patient* findHighestNeedPatient(const std::vector<Patient*>& cohort) {
    Patient* best = nullptr;
    for (Patient* p : cohort) {
        if (!p) continue;
        if (!best || p->gmfcsLevel > best->gmfcsLevel ||
            (p->gmfcsLevel == best->gmfcsLevel && p->motorScore < best->motorScore)) {
            best = p;
        }
    }
    return best;
}

void freeCohort(std::vector<Patient*>& cohort) {
    for (Patient*& p : cohort) {
        delete p;
        p = nullptr;
    }
    cohort.clear();
}

int main() {
    std::vector<Patient*> cohort = {
        createPatient(101, "Maya", 2, 78),
        createPatient(102, "Omar", 3, 64),
        createPatient(103, "Kareem", 4, 52)
    };

    applyMotorGain(cohort[0], 5);
    Patient* snap = clonePatientSnapshot(cohort[0]);
    std::cout << "Updated: " << cohort[0]->name << " -> " << cohort[0]->motorScore << "\n";
    std::cout << "Snapshot: " << snap->name << " -> " << snap->motorScore << "\n";
    std::cout << "Cohort Avg Score: " << cohortAverageScore(cohort) << "\n";

    if (Patient* urgent = findHighestNeedPatient(cohort)) {
        std::cout << "Highest-need patient: " << urgent->name
                  << " (GMFCS-" << urgent->gmfcsLevel << ", Score " << urgent->motorScore << ")\n";
    }

    delete snap;
    freeCohort(cohort);
    return 0;
}
