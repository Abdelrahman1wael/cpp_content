// Z02. Producer-Consumer Queue - Real-Time EMG Telemetry Pipeline
// CerebraCare Context: Stream EMG microvolt samples from a sensor producer
//   thread to an analyzer consumer thread using std::condition_variable.
// Concepts: std::condition_variable, std::unique_lock, bounded/signaled shutdown
// Complexity: O(1) per frame push/pop.

#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

int main() {
    std::queue<int> q;
    std::mutex mtx;
    std::condition_variable cv;
    bool done = false;

    std::thread producer([&]() {
        for (int sample : {115, 140, 188, 125}) {
            {
                std::lock_guard<std::mutex> lk(mtx);
                q.push(sample);
            }
            cv.notify_one();
        }
        {
            std::lock_guard<std::mutex> lk(mtx);
            done = true;
        }
        cv.notify_one();
    });

    std::thread consumer([&]() {
        while (true) {
            std::unique_lock<std::mutex> lk(mtx);
            cv.wait(lk, [&]() { return !q.empty() || done; });
            while (!q.empty()) {
                int s = q.front();
                q.pop();
                std::cout << "Analyzed EMG frame: " << s << " uV\n";
            }
            if (done) break;
        }
    });

    producer.join();
    consumer.join();
    return 0;
}
