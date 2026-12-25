// 01_01. Pointers, Memory Management & Sensor Buffer Services
// CerebraCare Context: Manage dynamic Patient records, sensor arrays, and
//   assistive-device objects with buffer resizing and peak-EMG lookup services.
// Concepts: Pointers, pointer arithmetic, new/delete, const, nullptr
// Target Complexity: O(1) pointer ops, O(N) buffer resize & peak search

#include <iostream>
#include <string>

struct PatientRecord {
    std::string name;
    int gmfcsLevel;
    int motorScore;
};

class AssistiveDevice {
public:
    std::string label;
    explicit AssistiveDevice(std::string lbl) : label(std::move(lbl)) {}
    void printStatus() const { std::cout << "Assistive Device Active: " << label << "\n"; }
};

void swapScores(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// --- New Clinical Services ---

int findPeakEmgSampleService(const int* samples, int count) {
    if (!samples || count <= 0) return 0;
    int peak = samples[0];
    for (int i = 1; i < count; ++i) {
        if (samples[i] > peak) peak = samples[i];
    }
    return peak;
}

int* resizeEmgBufferService(int* oldBuf, int oldSize, int newSize) {
    int* newBuf = new int[newSize]{};
    int copyCount = (oldSize < newSize) ? oldSize : newSize;
    for (int i = 0; i < copyCount; ++i) newBuf[i] = oldBuf[i];
    delete[] oldBuf;
    return newBuf;
}

PatientRecord* clonePatientRecordService(const PatientRecord* src) {
    if (!src) return nullptr;
    return new PatientRecord{src->name, src->gmfcsLevel, src->motorScore};
}

int main() {
    int* emgSamples = new int[3]{120, 145, 138};
    emgSamples = resizeEmgBufferService(emgSamples, 3, 5);
    emgSamples[3] = 175;
    emgSamples[4] = 142;

    std::cout << "Peak EMG sample: " << findPeakEmgSampleService(emgSamples, 5) << " uV\n";
    delete[] emgSamples;
    emgSamples = nullptr;

    PatientRecord base{"Kareem", 2, 81};
    PatientRecord* copy = clonePatientRecordService(&base);
    std::cout << "Cloned patient: " << copy->name << " (Score " << copy->motorScore << ")\n";
    delete copy;

    AssistiveDevice* walker = new AssistiveDevice("Posterior Walker - Size M");
    walker->printStatus();
    delete walker;
    return 0;
}
