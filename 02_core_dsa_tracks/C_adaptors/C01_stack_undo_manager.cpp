// C1. Stack - Multi-Step Rehab Undo/Redo Manager (Simple -> Medium -> Hard)
// CerebraCare Context: Support undo, redo, and safe checkpoint restoration for
//   therapist-configured gait/orthosis adjustments during a Cerebral Palsy session.
// Concepts: Dual-stack undo/redo pattern, LIFO, non-destructive inspection
// Target Complexity: O(1) push/undo/redo, O(N) history print

#include <iostream>
#include <stack>
#include <string>

class RehabActionManager {
private:
    std::stack<std::string> undoStack;
    std::stack<std::string> redoStack;

public:
    // [SIMPLE] Record a new clinical adjustment (clears redo branch)
    void perform(const std::string& action) {
        undoStack.push(action);
        while (!redoStack.empty()) redoStack.pop();
    }

    // [MEDIUM] Undo the latest adjustment and save it for redo
    bool undo(std::string& undone) {
        if (undoStack.empty()) return false;
        undone = undoStack.top();
        undoStack.pop();
        redoStack.push(undone);
        return true;
    }

    // [MEDIUM] Redo a previously undone adjustment
    bool redo(std::string& redone) {
        if (redoStack.empty()) return false;
        redone = redoStack.top();
        redoStack.pop();
        undoStack.push(redone);
        return true;
    }

    // [HARD] Roll back until only `targetDepth` baseline steps remain
    int rollbackToCheckpoint(size_t targetDepth) {
        int rolledBack = 0;
        std::string tmp;
        while (undoStack.size() > targetDepth && undo(tmp)) {
            ++rolledBack;
        }
        return rolledBack;
    }

    void printHistory() const {
        auto copy = undoStack;
        std::cout << "Active Stack (newest first): ";
        while (!copy.empty()) {
            std::cout << "[" << copy.top() << "] ";
            copy.pop();
        }
        std::cout << "\n";
    }
};

int main() {
    RehabActionManager mgr;
    mgr.perform("AFO-Fitted");
    mgr.perform("Walker-Height+2cm");
    mgr.perform("Treadmill-1.2kmh");
    mgr.printHistory();

    std::string act;
    if (mgr.undo(act)) std::cout << "Undid : " << act << "\n";
    if (mgr.redo(act)) std::cout << "Redid : " << act << "\n";
    std::cout << "Rolled back " << mgr.rollbackToCheckpoint(1) << " steps to baseline.\n";
    mgr.printHistory();
    return 0;
}
