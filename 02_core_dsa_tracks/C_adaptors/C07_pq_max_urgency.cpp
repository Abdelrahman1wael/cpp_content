// C7. Priority Queue - Max-Heap Urgency Triage
// CerebraCare Context: Schedule activities using a custom comparator so highest priority runs first.
// Concepts: std::priority_queue, custom functor
// Target Complexity: O(log N) push/pop

#include <iostream>
#include <queue>
#include <vector>
#include <string>

struct Activity {
    std::string name;
    int priority;
};

struct MaxPriority {
    bool operator()(const Activity& a, const Activity& b) const {
        return a.priority < b.priority;
    }
};

int main() {
    std::priority_queue<Activity, std::vector<Activity>, MaxPriority> pq;
    pq.push({"ColorMatch", 2});
    pq.push({"MotorControl", 5});
    pq.push({"MemoryGrid", 4});
    std::cout << "Top priority: " << pq.top().name << "\n";
    return 0;
}
