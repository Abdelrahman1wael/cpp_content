// A2. Pointers - Linked Session Traversal & Analytics (Simple -> Medium -> Hard)
// CerebraCare Context: Track a patient's chronological therapy sessions in a
//   singly linked list: flag low-score sessions, detect regressions, and reverse history.
// Concepts: Singly linked list, pointer traversal, in-place reversal, two-pointer middle
// Target Complexity: O(N) time, O(1) extra space

#include <iostream>
#include <string>

struct SessionNode {
    int day;
    int score;
    SessionNode* next;
};

// [SIMPLE] Append a new session at the front (O(1))
void pushFront(SessionNode*& head, int day, int score) {
    head = new SessionNode{day, score, head};
}

// [SIMPLE] Print all sessions below a clinical threshold
void printBelowThreshold(const SessionNode* head, int threshold) {
    std::cout << "Sessions below " << threshold << ": ";
    for (const SessionNode* curr = head; curr != nullptr; curr = curr->next) {
        if (curr->score < threshold) {
            std::cout << "(Day " << curr->day << ": " << curr->score << ") ";
        }
    }
    std::cout << "\n";
}

// [MEDIUM] Count consecutive regressions (score drops > 5 points)
int countScoreRegressions(const SessionNode* head) {
    int drops = 0;
    for (const SessionNode* curr = head; curr && curr->next; curr = curr->next) {
        if (curr->next->score < curr->score - 5) ++drops;
    }
    return drops;
}

// [MEDIUM] Find the middle session node using fast/slow pointers
const SessionNode* findMiddleSession(const SessionNode* head) {
    const SessionNode* slow = head;
    const SessionNode* fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

// [HARD] Reverse the linked list in-place so chronological order flips
SessionNode* reverseSessions(SessionNode* head) {
    SessionNode* prev = nullptr;
    SessionNode* curr = head;
    while (curr != nullptr) {
        SessionNode* nxt = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nxt;
    }
    return prev;
}

void freeList(SessionNode*& head) {
    while (head) {
        SessionNode* tmp = head;
        head = head->next;
        delete tmp;
    }
}

int main() {
    SessionNode* head = nullptr;
    pushFront(head, 4, 82);
    pushFront(head, 3, 74);
    pushFront(head, 2, 65);
    pushFront(head, 1, 78);

    printBelowThreshold(head, 75);
    std::cout << "Significant regressions (>5pt drop): " << countScoreRegressions(head) << "\n";
    if (const SessionNode* mid = findMiddleSession(head)) {
        std::cout << "Median-position session: Day " << mid->day << " (" << mid->score << ")\n";
    }
    head = reverseSessions(head);
    std::cout << "Newest-first head: Day " << head->day << " (" << head->score << ")\n";
    freeList(head);
    return 0;
}
