// I02. Singly Linked List - Dynamic Therapy Session Chain
// CerebraCare Context: Maintain an ordered chain of rehabilitation milestones
//   where sessions can be inserted at the head/tail/position or removed dynamically.
// Concepts: Singly linked nodes, head/tail pointers, O(1) front insert, O(N) search/delete
// Target Complexity: Insert head O(1), Insert/Delete at position O(N), Traversal O(N)

#include <iostream>
#include <string>

struct SessionNode {
    int sessionId;
    std::string exercise;
    int score;
    SessionNode* next;

    SessionNode(int id, std::string ex, int sc)
        : sessionId(id), exercise(std::move(ex)), score(sc), next(nullptr) {}
};

class TherapyChain {
private:
    SessionNode* head = nullptr;

public:
    ~TherapyChain() {
        while (head != nullptr) {
            SessionNode* tmp = head;
            head = head->next;
            delete tmp;
        }
    }

    void pushFront(int id, const std::string& exercise, int score) {
        auto* node = new SessionNode(id, exercise, score);
        node->next = head;
        head = node;
    }

    void pushBack(int id, const std::string& exercise, int score) {
        auto* node = new SessionNode(id, exercise, score);
        if (!head) {
            head = node;
            return;
        }
        SessionNode* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = node;
    }

    bool removeById(int id) {
        SessionNode* cur = head;
        SessionNode* prev = nullptr;
        while (cur && cur->sessionId != id) {
            prev = cur;
            cur = cur->next;
        }
        if (!cur) return false;
        if (!prev) head = cur->next;
        else prev->next = cur->next;
        delete cur;
        return true;
    }

    void printChain() const {
        std::cout << "Therapy Chain: ";
        for (SessionNode* cur = head; cur; cur = cur->next) {
            std::cout << "[#" << cur->sessionId << " " << cur->exercise
                      << ":" << cur->score << "] -> ";
        }
        std::cout << "NULL\n";
    }
};

int main() {
    TherapyChain chain;
    chain.pushBack(1, "Stretching", 72);
    chain.pushBack(2, "GaitWalk", 78);
    chain.pushFront(0, "Warmup", 70);
    chain.printChain();

    chain.removeById(1);
    std::cout << "After removing session #1:\n";
    chain.printChain();
    return 0;
}
