// ============================================================================
// C01. std::stack — Container Adaptor, Dual-Stack Undo/Redo & Path/Histogram
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> C Adaptors
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <sstream>, <stack>, <string>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Container Adaptor Mechanics & Dual-Stack Undo/Redo
//     Phase 1: Backing Containers (deque vs vector vs list) & Why pop() is void
//     Phase 2: ActionHistoryManager (perform, undo, redo, checkpoint rollback)
//
//   LEVEL 2 — Stateful Undo, Browser Navigation & Classic Stack Patterns
//     Phase 3: Stateful TextEditorHistory (Applying & Reverting Commands)
//     Phase 4: BrowserHistory (visit, back(steps), forward(steps))
//     Phase 5: Canonical Unix Path Simplifier & Largest Rectangle in Histogram
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - push / pop / top / undo / redo : O(1)
//   - simplifyUnixPath / Histogram   : O(N) time, O(N) space
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <stack>
#include <string>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: CONTAINER ADAPTOR MECHANICS & WHY POP() IS VOID
// ============================================================================
// `std::stack<T, Container>` is NOT a standalone container — it is a restricted
// wrapper ("adaptor") around an underlying container (`std::deque<T>` by default):
//   - `std::stack<int>`                   -> backed by `std::deque<int>`
//   - `std::stack<int, std::vector<int>>` -> backed by contiguous `std::vector<int>`
//
// Why does `std::stack::pop()` return `void` instead of `T`?
//   Exception safety! If `pop()` returned `T` by value, it would have to remove
//   the element from the stack BEFORE copying/moving it to the caller; if that
//   copy threw an exception, the element would be permanently lost! Splitting
//   `top()` (read) and `pop()` (discard) makes the stack exception-safe.

void demonstrateStackBackingContainers() {
    std::cout << "=== Phase 1: std::stack Backing Containers ===\n";
    std::stack<int, std::vector<int>> vecStack;
    vecStack.push(10);
    vecStack.emplace(20);
    std::cout << "  vector-backed top=" << vecStack.top()
              << ", size=" << vecStack.size() << "\n";
}

// ============================================================================
// LEVEL 1 — PHASE 2: DUAL-STACK UNDO / REDO MANAGER (SIMPLE -> MEDIUM)
// ============================================================================
// Rules of Dual-Stack Undo/Redo:
//   1. `perform(action)`: push onto `undoStack_` and CLEAR `redoStack_`
//      (starting a new timeline invalidates the old redo branch!).
//   2. `undo()`: pop top from `undoStack_` and push it onto `redoStack_`.
//   3. `redo()`: pop top from `redoStack_` and push it onto `undoStack_`.
//   4. `rollbackToCheckpoint(depth)`: undo until `undoStack_.size() == depth`.

class ActionHistoryManager {
public:
    // [SIMPLE-1] Record a new action (clears redo branch).
    void perform(const std::string& action) {
        undoStack_.push(action);
        while (!redoStack_.empty()) {
            redoStack_.pop();
        }
    }

    // [MEDIUM-1] Undo the latest action and move it to redoStack_.
    bool undo(std::string& undone) {
        if (undoStack_.empty()) return false;
        undone = undoStack_.top();
        undoStack_.pop();
        redoStack_.push(undone);
        return true;
    }

    // [MEDIUM-2] Redo a previously undone action.
    bool redo(std::string& redone) {
        if (redoStack_.empty()) return false;
        redone = redoStack_.top();
        redoStack_.pop();
        undoStack_.push(redone);
        return true;
    }

    // [HARD-1] Roll back until only `targetDepth` baseline steps remain.
    int rollbackToCheckpoint(size_t targetDepth) {
        int rolledBack = 0;
        std::string tmp;
        while (undoStack_.size() > targetDepth && undo(tmp)) {
            ++rolledBack;
        }
        return rolledBack;
    }

    // Non-destructive snapshot (newest first) by copying the adaptor.
    std::vector<std::string> historyNewestFirst() const {
        auto copy = undoStack_;
        std::vector<std::string> out;
        out.reserve(copy.size());
        while (!copy.empty()) {
            out.push_back(copy.top());
            copy.pop();
        }
        return out;
    }

    size_t undoCount() const { return undoStack_.size(); }
    size_t redoCount() const { return redoStack_.size(); }

private:
    std::stack<std::string> undoStack_;
    std::stack<std::string> redoStack_;
};

// ============================================================================
// LEVEL 2 — PHASE 3: STATEFUL COMMAND UNDO / REDO ENGINE (MEDIUM)
// ============================================================================
// In real editors, undo/redo stacks store reversible Commands (deltas) rather
// than plain strings so `undo()` and `redo()` mutate live document state.

struct TextOp {
    enum class Kind { Append, DeleteTail };
    Kind kind;
    std::string text; // Appended text, OR the exact text that was deleted
};

class TextEditorHistory {
public:
    void append(const std::string& s) {
        doc_ += s;
        undo_.push(TextOp{TextOp::Kind::Append, s});
        clearRedo();
    }

    bool deleteLast(size_t count) {
        if (count > doc_.size()) return false;
        std::string removed = doc_.substr(doc_.size() - count);
        doc_.erase(doc_.size() - count);
        undo_.push(TextOp{TextOp::Kind::DeleteTail, std::move(removed)});
        clearRedo();
        return true;
    }

    bool undo() {
        if (undo_.empty()) return false;
        TextOp op = std::move(undo_.top());
        undo_.pop();
        if (op.kind == TextOp::Kind::Append) {
            doc_.erase(doc_.size() - op.text.size());
        } else {
            doc_ += op.text;
        }
        redo_.push(std::move(op));
        return true;
    }

    bool redo() {
        if (redo_.empty()) return false;
        TextOp op = std::move(redo_.top());
        redo_.pop();
        if (op.kind == TextOp::Kind::Append) {
            doc_ += op.text;
        } else {
            doc_.erase(doc_.size() - op.text.size());
        }
        undo_.push(std::move(op));
        return true;
    }

    const std::string& text() const { return doc_; }

private:
    std::string doc_;
    std::stack<TextOp> undo_;
    std::stack<TextOp> redo_;

    void clearRedo() {
        while (!redo_.empty()) redo_.pop();
    }
};

// ============================================================================
// LEVEL 2 — PHASE 4: BROWSER HISTORY (BACK / FORWARD STEPS)
// ============================================================================

class BrowserHistory {
public:
    explicit BrowserHistory(std::string homepage) : current_(std::move(homepage)) {}

    void visit(std::string url) {
        back_.push(std::move(current_));
        current_ = std::move(url);
        while (!forward_.empty()) forward_.pop();
    }

    std::string back(size_t steps) {
        while (steps-- > 0 && !back_.empty()) {
            forward_.push(std::move(current_));
            current_ = std::move(back_.top());
            back_.pop();
        }
        return current_;
    }

    std::string forward(size_t steps) {
        while (steps-- > 0 && !forward_.empty()) {
            back_.push(std::move(current_));
            current_ = std::move(forward_.top());
            forward_.pop();
        }
        return current_;
    }

    const std::string& current() const { return current_; }

private:
    std::string current_;
    std::stack<std::string> back_;
    std::stack<std::string> forward_;
};

// ============================================================================
// LEVEL 2 — PHASE 5: CLASSIC STACK ALGORITHMS (UNIX PATH & HISTOGRAM)
// ============================================================================

// [HARD-2] Canonical Unix Path Simplifier (LeetCode 71):
// Given e.g. `"/a/./b/../../c/"`, split on `'/'`:
//   - `""` or `"."` -> ignore
//   - `".."`        -> pop from segment stack (if non-empty)
//   - anything else -> push onto segment stack
// Complexity: O(N) time, O(N) space.
std::string simplifyUnixPath(const std::string& path) {
    std::vector<std::string> segs; // Using vector as stack for easy forward join
    std::istringstream iss(path);
    std::string token;

    while (std::getline(iss, token, '/')) {
        if (token.empty() || token == ".") {
            continue;
        } else if (token == "..") {
            if (!segs.empty()) segs.pop_back();
        } else {
            segs.push_back(std::move(token));
        }
    }

    if (segs.empty()) return "/";
    std::string out;
    for (const auto& s : segs) {
        out += '/';
        out += s;
    }
    return out;
}

// [HARD-3] Largest Rectangle in Histogram (LeetCode 84) in O(N) time:
// Maintains a monotonic increasing stack of bar indices.
// Whenever `heights[i] < heights[st.top()]`, bar `h = heights[st.top()]` has
// found its right boundary `i` and its left boundary `newTop` (or -1 if empty),
// so its maximal rectangle width is `i - leftBound - 1`!
long long largestRectangleArea(const std::vector<int>& heights) {
    std::stack<size_t> st;
    long long best = 0;
    const size_t n = heights.size();

    for (size_t i = 0; i <= n; ++i) {
        int curHeight = (i == n) ? 0 : heights[i]; // Sentinel 0 flushes stack
        while (!st.empty() && curHeight < heights[st.top()]) {
            long long h = heights[st.top()];
            st.pop();
            size_t width = st.empty() ? i : (i - st.top() - 1);
            best = std::max(best, h * static_cast<long long>(width));
        }
        st.push(i);
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== Phase 6A: Traced ActionHistoryManager ===\n";
    // 1. perform("Init"), perform("Resize"), perform("Color")
    //    undoStack = ["Init", "Resize", "Color"], redoStack = []
    // 2. undo() -> pops "Color" -> undo=["Init","Resize"], redo=["Color"]
    // 3. redo() -> pops "Color" -> undo=["Init","Resize","Color"], redo=[]
    // 4. rollbackToCheckpoint(1) -> undoes "Color", "Resize" -> undo=["Init"]
    ActionHistoryManager mgr;
    mgr.perform("Init");
    mgr.perform("Resize");
    mgr.perform("Color");

    std::string act;
    if (mgr.undo(act)) std::cout << "  Undid : " << act << "\n";
    if (mgr.redo(act)) std::cout << "  Redid : " << act << "\n";
    int rolled = mgr.rollbackToCheckpoint(1);
    std::cout << "  Rolled back " << rolled << " steps; top="
              << mgr.historyNewestFirst().front() << "\n";

    std::cout << "\n=== Phase 6B: Traced Largest Rectangle Histogram ===\n";
    // Heights: [2, 1, 5, 6, 2, 3]
    //   i=2 (h=5), i=3 (h=6): stack=[1, 2, 3]
    //   i=4 (h=2 < 6): pop 3 (h=6), width = 4 - 2 - 1 = 1 -> area = 6
    //                  pop 2 (h=5), width = 4 - 1 - 1 = 2 -> area = 10  <-- MAX!
    std::cout << "  Max area for [2,1,5,6,2,3] = "
              << largestRectangleArea({2, 1, 5, 6, 2, 3}) << "\n";
}

void runSelfTests() {
    // Phase 2 tests: ActionHistoryManager
    ActionHistoryManager mgr;
    mgr.perform("A");
    mgr.perform("B");
    mgr.perform("C");
    std::string out;
    assert(mgr.undo(out) && out == "C");
    assert(mgr.undo(out) && out == "B");
    assert(mgr.redo(out) && out == "B");
    mgr.perform("D"); // Clears redo("C")!
    assert(mgr.redoCount() == 0 && !mgr.redo(out));
    assert(mgr.rollbackToCheckpoint(1) == 2 && mgr.undoCount() == 1);

    // Phase 3 tests: TextEditorHistory
    TextEditorHistory ed;
    ed.append("Hello");
    ed.append(" World");
    assert(ed.text() == "Hello World");
    assert(ed.deleteLast(6) && ed.text() == "Hello");
    assert(ed.undo() && ed.text() == "Hello World");
    assert(ed.undo() && ed.text() == "Hello");
    assert(ed.redo() && ed.text() == "Hello World");

    // Phase 4 tests: BrowserHistory
    BrowserHistory bh("home.org");
    bh.visit("docs.org");
    bh.visit("api.org");
    assert(bh.back(1) == "docs.org");
    assert(bh.forward(1) == "api.org");
    bh.back(1);
    bh.visit("blog.org"); // Clears forward("api.org")
    assert(bh.forward(2) == "blog.org");
    assert(bh.back(5) == "home.org");

    // Phase 5 tests: Unix Path & Histogram
    assert(simplifyUnixPath("/a/./b/../../c/") == "/c");
    assert(simplifyUnixPath("/../") == "/");
    assert(simplifyUnixPath("/home//foo/") == "/home/foo");
    assert(largestRectangleArea({2, 1, 5, 6, 2, 3}) == 10);
    assert(largestRectangleArea({2, 4}) == 4);

    std::cout << "\n[PASS] All C01 std::stack assertions passed!\n";
}

int main() {
    demonstrateStackBackingContainers();
    runTracedExamples();
    runSelfTests();
    return 0;
}
