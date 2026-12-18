// A2. Pointers - Linked Session Traversal
// CerebraCare Context: Traverse a singly linked list of therapy sessions and print scores below threshold T.
// Concepts: Singly linked list, nullptr, pointer traversal
// Target Complexity: O(N) time, O(1) space

#include <iostream>

struct SessionNode {
    int score;
    SessionNode* next;
};

void printBelowThreshold(const SessionNode* head, int threshold) {
    const SessionNode* curr = head;
    std::cout << "Scores below " << threshold << ": ";
    while (curr != nullptr) {
        if (curr->score < threshold) std::cout << curr->score << " ";
        curr = curr->next;
    }
    std::cout << "\n";
}

int main() {
    SessionNode* n3 = new SessionNode{9, nullptr};
    SessionNode* n2 = new SessionNode{5, n3};
    SessionNode* n1 = new SessionNode{8, n2};
    printBelowThreshold(n1, 7);
    while (n1) {
        SessionNode* tmp = n1;
        n1 = n1->next;
        delete tmp;
    }
    return 0;
}
