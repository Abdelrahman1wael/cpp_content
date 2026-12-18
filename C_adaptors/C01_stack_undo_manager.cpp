// C1. Stack - Multi-Step Undo Manager
// CerebraCare Context: Support push, pop, top, and non-destructive history display via temporary copy.
// Concepts: std::stack, LIFO, copy traversal
// Target Complexity: O(1) push/pop, O(N) display

#include <iostream>
#include <stack>
#include <string>

void printHistory(std::stack<std::string> copy) {
    std::cout << "History (newest first): ";
    while (!copy.empty()) {
        std::cout << copy.top() << " | ";
        copy.pop();
    }
    std::cout << "\n";
}

int main() {
    std::stack<std::string> undo;
    undo.push("MoveUp");
    undo.push("MoveRight");
    undo.push("PickStar");
    printHistory(undo);
    std::cout << "Undoing: " << undo.top() << "\n";
    undo.pop();
    std::cout << "Remaining steps: " << undo.size() << "\n";
    return 0;
}
