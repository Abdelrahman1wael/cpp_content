// I03. Doubly Linked List - Bidirectional Therapy Session Navigator
// CerebraCare Context: Allow clinicians to step forward and backward through
//   a patient's recorded rehabilitation sessions (prev/next pointers).
// Concepts: Doubly linked nodes, head/tail pointers, bidirectional traversal
// Target Complexity: O(1) pushFront/pushBack, O(N) forward/backward traversal

#include <iostream>
#include <string>

struct DoubleNode {
    std::string label;
    DoubleNode* prev = nullptr;
    DoubleNode* next = nullptr;
    explicit DoubleNode(std::string lbl) : label(std::move(lbl)) {}
};

class SessionNavigator {
private:
    DoubleNode* head = nullptr;
    DoubleNode* tail = nullptr;

public:
    ~SessionNavigator() {
        while (head) {
            DoubleNode* nxt = head->next;
            delete head;
            head = nxt;
        }
    }

    void append(const std::string& label) {
        auto* node = new DoubleNode(label);
        if (!tail) {
            head = tail = node;
            return;
        }
        tail->next = node;
        node->prev = tail;
        tail = node;
    }

    void printForward() const {
        std::cout << "Forward : ";
        for (DoubleNode* c = head; c; c = c->next) std::cout << "[" << c->label << "] ";
        std::cout << "\n";
    }

    void printBackward() const {
        std::cout << "Backward: ";
        for (DoubleNode* c = tail; c; c = c->prev) std::cout << "[" << c->label << "] ";
        std::cout << "\n";
    }
};

int main() {
    SessionNavigator nav;
    nav.append("Week1-Eval");
    nav.append("Week2-Gait");
    nav.append("Week3-Balance");
    nav.printForward();
    nav.printBackward();
    return 0;
}
