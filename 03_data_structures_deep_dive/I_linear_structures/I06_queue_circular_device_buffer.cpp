// I05. Circular Queue - Wearable EMG/IMU Ring Buffer
// CerebraCare Context: Stream continuous wearable sensor frames into a fixed-size
//   ring buffer without shifting elements in memory.
// Concepts: Modulo wrap-around `(idx + 1) % capacity`, full/empty distinction
// Target Complexity: O(1) enqueue and dequeue, O(K) space for K-slot buffer

#include <iostream>
#include <vector>

class SensorRingBuffer {
private:
    std::vector<int> slots;
    int head = 0;
    int tail = 0;
    int count = 0;
    int capacity;

public:
    explicit SensorRingBuffer(int cap) : slots(cap, 0), capacity(cap) {}

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == capacity; }

    bool pushFrame(int emgMicrovolts) {
        if (isFull()) return false;
        slots[tail] = emgMicrovolts;
        tail = (tail + 1) % capacity;
        ++count;
        return true;
    }

    bool popFrame(int& emgMicrovolts) {
        if (isEmpty()) return false;
        emgMicrovolts = slots[head];
        head = (head + 1) % capacity;
        --count;
        return true;
    }
};

int main() {
    SensorRingBuffer ring(4);
    ring.pushFrame(110);
    ring.pushFrame(135);
    ring.pushFrame(150);

    int frame = 0;
    ring.popFrame(frame);
    std::cout << "Processed oldest EMG frame: " << frame << " uV\n";

    // Wraps around into freed slot 0
    ring.pushFrame(162);
    ring.pushFrame(148);

    std::cout << "Remaining buffered frames: ";
    while (ring.popFrame(frame)) {
        std::cout << frame << " ";
    }
    std::cout << "\n";
    return 0;
}
