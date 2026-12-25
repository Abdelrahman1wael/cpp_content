// J03. Binary Max-Heap - Urgent Patient Triage Scheduler
// CerebraCare Context: Implement a custom array-backed max-heap to always
//   extract the highest-urgency Cerebral Palsy patient in O(log N) time.
// Concepts: Complete binary tree in vector, siftUp, siftDown, heapify
// Target Complexity: O(log N) push/pop, O(1) peekMax

#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct TriageCase {
    int urgency;
    std::string patientName;
};

class UrgencyMaxHeap {
private:
    std::vector<TriageCase> heap;

    void siftUp(size_t i) {
        while (i > 0) {
            size_t parent = (i - 1) / 2;
            if (heap[i].urgency <= heap[parent].urgency) break;
            std::swap(heap[i], heap[parent]);
            i = parent;
        }
    }

    void siftDown(size_t i) {
        size_t n = heap.size();
        while (true) {
            size_t left = 2 * i + 1, right = 2 * i + 2, largest = i;
            if (left < n && heap[left].urgency > heap[largest].urgency) largest = left;
            if (right < n && heap[right].urgency > heap[largest].urgency) largest = right;
            if (largest == i) break;
            std::swap(heap[i], heap[largest]);
            i = largest;
        }
    }

public:
    bool empty() const { return heap.empty(); }

    void push(int urgency, const std::string& name) {
        heap.push_back({urgency, name});
        siftUp(heap.size() - 1);
    }

    TriageCase popMax() {
        TriageCase top = heap.front();
        heap.front() = heap.back();
        heap.pop_back();
        if (!heap.empty()) siftDown(0);
        return top;
    }
};

int main() {
    UrgencyMaxHeap pq;
    pq.push(3, "Maya (Routine PT)");
    pq.push(9, "Kareem (Acute Spasm)");
    pq.push(6, "Omar (Brace Refit)");

    std::cout << "=== Triage Dispatch Order ===\n";
    while (!pq.empty()) {
        auto c = pq.popMax();
        std::cout << "Urgency " << c.urgency << " -> " << c.patientName << "\n";
    }
    return 0;
}
