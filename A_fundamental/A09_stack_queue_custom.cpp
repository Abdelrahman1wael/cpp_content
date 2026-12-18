// A9. Stack & Queue - Custom Array Implementation
// CerebraCare Context: Implement a custom array-backed Stack (LIFO undo) and circular Queue (FIFO requests).
// Concepts: LIFO vs FIFO, circular buffer wrap-around
// Target Complexity: O(1) per operation

#include <iostream>

class IntStack {
    int data[100];
    int topIdx = -1;
public:
    void push(int v) { if (topIdx < 99) data[++topIdx] = v; }
    int pop() { return topIdx >= 0 ? data[topIdx--] : -1; }
    bool empty() const { return topIdx < 0; }
};

class CircularQueue {
    int data[5];
    int head = 0, tail = 0, count = 0;
public:
    bool push(int v) {
        if (count == 5) return false;
        data[tail] = v;
        tail = (tail + 1) % 5;
        ++count;
        return true;
    }
    int pop() {
        if (count == 0) return -1;
        int v = data[head];
        head = (head + 1) % 5;
        --count;
        return v;
    }
};

int main() {
    IntStack undo;
    undo.push(1); undo.push(2);
    std::cout << "Undo move: " << undo.pop() << "\n";

    CircularQueue reqs;
    reqs.push(101); reqs.push(102);
    std::cout << "Served request: " << reqs.pop() << "\n";
    return 0;
}
