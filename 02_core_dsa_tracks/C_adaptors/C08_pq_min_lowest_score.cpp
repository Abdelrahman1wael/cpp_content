// C8. Priority Queue - Min-Heap Lowest Score First
// CerebraCare Context: Prioritize exercises where the patient currently has the lowest score.
// Concepts: Min-heap comparator in std::priority_queue
// Target Complexity: O(log N) push/pop

#include <iostream>
#include <queue>
#include <vector>
#include <string>

struct ExerciseScore {
    std::string name;
    int score;
};

struct LowestFirst {
    bool operator()(const ExerciseScore& a, const ExerciseScore& b) const {
        return a.score > b.score;
    }
};

int main() {
    std::priority_queue<ExerciseScore, std::vector<ExerciseScore>, LowestFirst> pq;
    pq.push({"Maze", 85});
    pq.push({"FingerTap", 42});
    pq.push({"Memory", 68});
    std::cout << "Needs most practice: " << pq.top().name << " (" << pq.top().score << ")\n";
    return 0;
}
