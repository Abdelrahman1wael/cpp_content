// C5. Queue - Round-Robin Assisted Therapy
// CerebraCare Context: Rotate patients in 10-minute therapy slices until all remaining minutes finish.
// Concepts: Round-robin queue scheduling
// Target Complexity: O(TotalMinutes / Slice)

#include <iostream>
#include <queue>
#include <string>

struct SessionReq {
    std::string patient;
    int minutesLeft;
};

int main() {
    std::queue<SessionReq> q;
    q.push({"Maya", 25});
    q.push({"Ali", 10});
    while (!q.empty()) {
        auto cur = q.front();
        q.pop();
        int slice = std::min(10, cur.minutesLeft);
        cur.minutesLeft -= slice;
        std::cout << cur.patient << " trained " << slice << "m (left: " << cur.minutesLeft << "m)\n";
        if (cur.minutesLeft > 0) q.push(cur);
    }
    return 0;
}
