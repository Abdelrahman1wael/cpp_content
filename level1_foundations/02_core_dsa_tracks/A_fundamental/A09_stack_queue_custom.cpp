// ============================================================================
// A09. Custom Stack & Queue — Ring Buffer, Two-Stack Queue & Monotonic Stack
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> A Fundamental
// Standard: C++17 (<cassert>, <cstddef>, <iostream>, <queue>, <stack>, <string>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Custom Stack (LIFO) & Circular Ring-Buffer Queue (FIFO)
//     Phase 1: Array-Backed Stack, LinkedStack & O(1) MinStack
//     Phase 2: Fixed-Capacity CircularQueue (Modular Wraparound, Zero Shifts)
//
//   LEVEL 2 — Adapter Patterns & Classic Stack/Queue Algorithms
//     Phase 3: TwoStackQueue (Amortized O(1) Dequeue Proof & Implementation)
//     Phase 4: TwoQueueStack (Contrast: Why One Operation Must Be O(N))
//     Phase 5: Balanced Brackets, RPN Evaluator, Monotonic Stack & Stream Avg
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - SimpleStack / MinStack / CircularQueue : O(1) push / pop / top / getMin
//   - TwoStackQueue                          : O(1) amortized push & pop
//   - Balanced Brackets / RPN / Monotonic    : O(N) time, O(N) space
// ============================================================================

#include <cassert>
#include <cstddef>
#include <iostream>
#include <queue>
#include <stack>
#include <string>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: SIMPLE STACK, LINKED STACK & O(1) MIN-STACK
// ============================================================================

// [SIMPLE-1] Array-backed LIFO Stack (mirrors std::stack<int, std::vector<int>>).
class SimpleStack {
public:
    void push(int x) { data_.push_back(x); }

    int pop() {
        assert(!data_.empty());
        int v = data_.back();
        data_.pop_back();
        return v;
    }

    int top() const {
        assert(!data_.empty());
        return data_.back();
    }

    bool empty() const { return data_.empty(); }
    size_t size() const { return data_.size(); }

private:
    std::vector<int> data_;
};

// [SIMPLE-2] Singly-linked LIFO Stack (no contiguous reallocation spikes).
class LinkedStack {
private:
    struct Node {
        int val;
        Node* next;
    };
    Node* head_ = nullptr;
    size_t size_ = 0;

public:
    ~LinkedStack() {
        while (head_) {
            Node* tmp = head_;
            head_ = head_->next;
            delete tmp;
        }
    }

    LinkedStack() = default;
    LinkedStack(const LinkedStack&) = delete;
    LinkedStack& operator=(const LinkedStack&) = delete;

    void push(int x) {
        head_ = new Node{x, head_};
        ++size_;
    }

    int pop() {
        assert(head_ != nullptr);
        Node* doomed = head_;
        int v = doomed->val;
        head_ = head_->next;
        delete doomed;
        --size_;
        return v;
    }

    int top() const {
        assert(head_ != nullptr);
        return head_->val;
    }

    bool empty() const { return head_ == nullptr; }
    size_t size() const { return size_; }
};

// [MEDIUM-1] MinStack — Supports push, pop, top, AND getMin() all in O(1):
// Store `(value, currentMinSoFar)` on each push, OR maintain a secondary stack
// `mins_` that pushes `x` whenever `mins_.empty() || x <= mins_.top()`.
class MinStack {
public:
    void push(int x) {
        vals_.push_back(x);
        if (mins_.empty() || x <= mins_.back()) {
            mins_.push_back(x);
        }
    }

    void pop() {
        assert(!vals_.empty());
        if (vals_.back() == mins_.back()) {
            mins_.pop_back();
        }
        vals_.pop_back();
    }

    int top() const {
        assert(!vals_.empty());
        return vals_.back();
    }

    int getMin() const {
        assert(!mins_.empty());
        return mins_.back();
    }

    bool empty() const { return vals_.empty(); }

private:
    std::vector<int> vals_;
    std::vector<int> mins_;
};

// ============================================================================
// LEVEL 1 — PHASE 2: CIRCULAR RING-BUFFER QUEUE (FIFO, ZERO SHIFTS)
// ============================================================================
// Why NOT use `std::vector::erase(v.begin())` for a queue?
//   Erasing index 0 shifts every remaining element left -> O(N) per dequeue!
// Solution: Ring Buffer of fixed capacity `cap_`:
//   - `head_`  points to the oldest element (front).
//   - `tail_`  points to the next free write slot (back).
//   - `count_` tracks how many items are currently stored (avoids head==tail
//              ambiguity between empty and full!).
//   - Advance index via `(idx + 1) % cap_`.
// Complexity: O(1) enqueue, O(1) dequeue, zero heap allocations after init!

class CircularQueue {
public:
    explicit CircularQueue(size_t capacity)
        : buf_(capacity, 0), cap_(capacity) {
        assert(capacity > 0);
    }

    bool enqueue(int x) {
        if (full()) return false;
        buf_[tail_] = x;
        tail_ = (tail_ + 1) % cap_;
        ++count_;
        return true;
    }

    bool dequeue(int& out) {
        if (empty()) return false;
        out = buf_[head_];
        head_ = (head_ + 1) % cap_;
        --count_;
        return true;
    }

    int front() const {
        assert(!empty());
        return buf_[head_];
    }

    bool empty() const { return count_ == 0; }
    bool full() const { return count_ == cap_; }
    size_t size() const { return count_; }

private:
    std::vector<int> buf_;
    size_t cap_;
    size_t head_ = 0;
    size_t tail_ = 0;
    size_t count_ = 0;
};

// ============================================================================
// LEVEL 2 — PHASE 3: TWO-STACK QUEUE (AMORTIZED O(1) DEQUEUE)
// ============================================================================
// Classic Interview Pattern: Queue built from 2 Stacks (`inStack_` + `outStack_`):
//   - `push(x)` always pushes onto `inStack_` in O(1).
//   - `pop()` / `front()` pops from `outStack_`. ONLY when `outStack_` is
//     empty do we pour every element from `inStack_` into `outStack_`, which
//     reverses their order from LIFO to FIFO!
//
// AMORTIZED O(1) PROOF:
//   Each element is:
//     1. Pushed onto `inStack_` once (1 op)
//     2. Moved from `inStack_` to `outStack_` at most once (2 ops)
//     3. Popped from `outStack_` once (1 op)
//   Total work per element over its entire lifetime <= 4 O(1) operations!

class TwoStackQueue {
public:
    void push(int x) { inStack_.push(x); }

    int pop() {
        transferIfNeeded();
        return outStack_.pop();
    }

    int front() {
        transferIfNeeded();
        return outStack_.top();
    }

    bool empty() const { return inStack_.empty() && outStack_.empty(); }
    size_t size() const { return inStack_.size() + outStack_.size(); }

private:
    SimpleStack inStack_;
    SimpleStack outStack_;

    void transferIfNeeded() {
        if (outStack_.empty()) {
            while (!inStack_.empty()) {
                outStack_.push(inStack_.pop());
            }
        }
    }
};

// ============================================================================
// LEVEL 2 — PHASE 4: TWO-QUEUE STACK (CONTRASTING ADAPTER)
// ============================================================================
// Building a LIFO Stack from FIFO Queues:
//   Unlike TwoStackQueue, a queue cannot reverse order by pouring once!
//   So on `push(x)` into a single queue `q_`, we push `x` and rotate all
//   `size - 1` previous elements behind `x`:
//     - `push(x)`: O(N) time
//     - `pop()` / `top()`: O(1) time

class QueueBackedStack {
public:
    void push(int x) {
        const size_t prevSize = q_.size();
        q_.push(x);
        for (size_t i = 0; i < prevSize; ++i) {
            q_.push(q_.front());
            q_.pop();
        }
    }

    int pop() {
        assert(!q_.empty());
        int v = q_.front();
        q_.pop();
        return v;
    }

    int top() const {
        assert(!q_.empty());
        return q_.front();
    }

    bool empty() const { return q_.empty(); }

private:
    std::queue<int> q_;
};

// ============================================================================
// LEVEL 2 — PHASE 5: CLASSIC STACK & QUEUE ALGORITHMS (MEDIUM -> HARD)
// ============================================================================

// [MEDIUM-2] Balanced Brackets Validator `()`, `[]`, `{}` in O(N) time.
bool isBalancedBrackets(const std::string& s) {
    std::stack<char> st;
    for (char ch : s) {
        if (ch == '(' || ch == '[' || ch == '{') {
            st.push(ch);
        } else if (ch == ')' || ch == ']' || ch == '}') {
            if (st.empty()) return false;
            char open = st.top();
            st.pop();
            if ((ch == ')' && open != '(') ||
                (ch == ']' && open != '[') ||
                (ch == '}' && open != '{')) {
                return false;
            }
        }
    }
    return st.empty();
}

// [MEDIUM-3] Reverse Polish Notation (Postfix) Expression Evaluator:
// Example: `{"2", "1", "+", "3", "*"}` -> `(2 + 1) * 3 = 9`.
// Complexity: O(N) time, O(N) space.
int evalRpn(const std::vector<std::string>& tokens) {
    std::stack<int> st;
    for (const std::string& tok : tokens) {
        if (tok == "+" || tok == "-" || tok == "*" || tok == "/") {
            assert(st.size() >= 2);
            int rhs = st.top();
            st.pop();
            int lhs = st.top();
            st.pop();
            if (tok == "+") st.push(lhs + rhs);
            else if (tok == "-") st.push(lhs - rhs);
            else if (tok == "*") st.push(lhs * rhs);
            else {
                assert(rhs != 0);
                st.push(lhs / rhs);
            }
        } else {
            st.push(std::stoi(tok));
        }
    }
    assert(st.size() == 1);
    return st.top();
}

// [HARD-1] Monotonic Decreasing Stack — Next Greater Element to the Right:
// For each index `i`, find the first index `j > i` with `nums[j] > nums[i]`
// (or -1 if none exists).
// Each index is pushed onto `st` once and popped at most once -> O(N) total!
std::vector<int> nextGreaterElements(const std::vector<int>& nums) {
    std::vector<int> ans(nums.size(), -1);
    std::stack<size_t> st; // Stores indices whose values are strictly decreasing
    for (size_t i = 0; i < nums.size(); ++i) {
        while (!st.empty() && nums[i] > nums[st.top()]) {
            ans[st.top()] = nums[i];
            st.pop();
        }
        st.push(i);
    }
    return ans;
}

// [HARD-2] Fixed-Window Moving Average Stream using `std::queue` in O(1)/call:
class MovingAverage {
public:
    explicit MovingAverage(size_t windowSize) : cap_(windowSize) {
        assert(windowSize > 0);
    }

    double next(int val) {
        if (q_.size() == cap_) {
            sum_ -= q_.front();
            q_.pop();
        }
        q_.push(val);
        sum_ += val;
        return static_cast<double>(sum_) / static_cast<double>(q_.size());
    }

private:
    size_t cap_;
    std::queue<int> q_;
    long long sum_ = 0;
};

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced TwoStackQueue ===\n";
    // 1. push(10), push(20) -> inStack=[10, 20], outStack=[]
    // 2. pop() -> outStack empty, pour inStack -> outStack=[20, 10] -> pop 10!
    // 3. push(30) -> inStack=[30], outStack=[20]
    // 4. pop() -> outStack non-empty -> pops 20 in O(1) without touching inStack!
    TwoStackQueue q;
    q.push(10);
    q.push(20);
    std::cout << "  pop 1 -> " << q.pop() << "\n";
    q.push(30);
    std::cout << "  pop 2 -> " << q.pop() << ", pop 3 -> " << q.pop() << "\n";

    std::cout << "\n=== Phase 6B: Traced Monotonic Stack (Next Greater) ===\n";
    // Input: [2, 1, 5, 3, 6]
    //   i=0 (2): st=[0]
    //   i=1 (1): 1 <= nums[0](2) -> st=[0, 1]
    //   i=2 (5): 5 > nums[1](1) -> ans[1]=5, pop 1
    //            5 > nums[0](2) -> ans[0]=5, pop 0 -> st=[2]
    //   i=3 (3): 3 <= nums[2](5) -> st=[2, 3]
    //   i=4 (6): 6 > nums[3](3) -> ans[3]=6, pop 3
    //            6 > nums[2](5) -> ans[2]=6, pop 2 -> st=[4]
    //   Output: [5, 5, 6, 6, -1]
    auto nge = nextGreaterElements({2, 1, 5, 3, 6});
    std::cout << "  Next greater: ";
    for (int v : nge) std::cout << v << " ";
    std::cout << "\n";
}

void runSelfTests() {
    // Phase 1 tests: SimpleStack, LinkedStack, MinStack
    LinkedStack ls;
    ls.push(10);
    ls.push(20);
    assert(ls.size() == 2 && ls.top() == 20 && ls.pop() == 20 && ls.pop() == 10);
    assert(ls.empty());

    MinStack ms;
    ms.push(5);
    ms.push(3);
    ms.push(7);
    ms.push(3);
    assert(ms.getMin() == 3);
    ms.pop(); // pops second 3
    assert(ms.getMin() == 3);
    ms.pop(); // pops 7
    ms.pop(); // pops first 3
    assert(ms.getMin() == 5);

    // Phase 2 tests: CircularQueue wraparound
    CircularQueue cq(3);
    assert(cq.enqueue(1) && cq.enqueue(2) && cq.enqueue(3));
    assert(!cq.enqueue(4)); // full
    int out = 0;
    assert(cq.dequeue(out) && out == 1);
    assert(cq.enqueue(4)); // wraps tail_ to index 0!
    assert(cq.front() == 2 && cq.size() == 3);
    assert(cq.dequeue(out) && out == 2);
    assert(cq.dequeue(out) && out == 3);
    assert(cq.dequeue(out) && out == 4);
    assert(cq.empty());

    // Phase 3 & 4 tests: TwoStackQueue & QueueBackedStack
    TwoStackQueue tsq;
    tsq.push(10);
    tsq.push(20);
    assert(tsq.pop() == 10);
    tsq.push(30);
    assert(tsq.front() == 20 && tsq.pop() == 20 && tsq.pop() == 30 && tsq.empty());

    QueueBackedStack qbs;
    qbs.push(1);
    qbs.push(2);
    qbs.push(3);
    assert(qbs.top() == 3 && qbs.pop() == 3 && qbs.pop() == 2 && qbs.pop() == 1);

    // Phase 5 tests: Brackets, RPN, Monotonic Stack, MovingAverage
    assert(isBalancedBrackets("({[]})"));
    assert(!isBalancedBrackets("([)]"));
    assert(!isBalancedBrackets("((("));

    assert(evalRpn({"2", "1", "+", "3", "*"}) == 9);
    assert(evalRpn({"4", "13", "5", "/", "+"}) == 6);
    assert((nextGreaterElements({2, 1, 5, 3, 6}) == std::vector<int>{5, 5, 6, 6, -1}));

    MovingAverage ma(3);
    assert(ma.next(1) == 1.0);
    assert(ma.next(10) == 5.5);
    assert(ma.next(3) > 4.66 && ma.next(5) == 6.0); // (10 + 3 + 5) / 3 == 6.0

    std::cout << "\n[PASS] All A09 stack & queue assertions passed!\n";
}

int main() {
    std::cout << "=== A09: Stack, Queue & Monotonic Patterns (2 Levels) ===\n";
    runTracedExamples();
    runSelfTests();
    return 0;
}
