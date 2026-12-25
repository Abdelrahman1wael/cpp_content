// ============================================================================
// C06. std::queue & Adaptors — Container Init, Move Semantics & Custom Backing
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> C Adaptors
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <deque>, <iostream>,
// <iterator>, <list>, <queue>, <stack>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Constructing Adaptors from Existing Containers (Copy vs Move)
//     Phase 1: Copy Init O(N) vs std::move Init O(1) & C++17 CTAD
//     Phase 2: Building queue from vector & O(N) Heapify in priority_queue
//
//   LEVEL 2 — Protected `c` Access, Custom Backing & Batch Queue Algorithms
//     Phase 3: Accessing Protected Member `c` (Non-Destructive Inspection &
//     Clear) Phase 4: Writing a Custom Minimal Backing Container for std::queue
//     Phase 5: Batch-Seeded Queue Algorithms (Reverse First K & Interleave
//     Halves) Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - Copy-constructing adaptor from container : O(N)
//   - Move-constructing adaptor from container : O(1) (pointer/handle steal!)
//   - priority_queue(cmp, std::move(vec))      : O(N) Floyd heapify
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <deque>
#include <iostream>
#include <iterator>
#include <list>
#include <queue>
#include <string>
#include <utility>
#include <vector>


  // ============================================================================
  // LEVEL 1 — PHASE 1: COPY INIT O(N) VS MOVE INIT O(1) & C++17 CTAD
  // ============================================================================
  // Every STL container adaptor (`std::queue`, `std::stack`,
  // `std::priority_queue`) stores an instance of its underlying container as a
  // `protected` member `c`.
  //
  // Constructors:
  //   1. `std::queue<int> q(dq);`            -> COPIES `dq` into `q.c` in O(N).
  //   2. `std::queue<int> q(std::move(dq));` -> MOVES `dq` into `q.c` in O(1)!
  //   3. C++17 CTAD: `std::queue q(dq);`     -> deduces `std::queue<int,
  //   std::deque<int>>`.

  void demonstrateCopyVsMoveInit() {
    std::cout << "=== Phase 1: Copy Init O(N) vs Move Init O(1) ===\n";

    std::deque<int> sourceCopy = {10, 20, 30};
    std::queue<int, std::deque<int>> qCopy(sourceCopy); // O(N) copy
    assert(sourceCopy.size() == 3 && qCopy.size() == 3);

    std::deque<int> sourceMove = {10, 20, 30, 40};
    std::queue qMoved(std::move(sourceMove)); // C++17 CTAD + O(1) move!
    assert(qMoved.size() == 4 && qMoved.front() == 10 && qMoved.back() == 40);
    std::cout << "  qMoved front=" << qMoved.front()
              << ", size=" << qMoved.size() << "\n";
  }

  // ============================================================================
  // LEVEL 1 — PHASE 2: VECTOR-TO-QUEUE BRIDGE & O(N) PRIORITY_QUEUE HEAPIFY
  // ============================================================================

  // [SIMPLE-1] Construct a `std::queue<T>` from an existing `std::vector<T>`
  // by moving elements into a `std::deque<T>` and moving the deque into
  // `queue`.
  template <typename T>
  std::queue<T> makeQueueFromVector(std::vector<T> items) {
    std::deque<T> dq(std::make_move_iterator(items.begin()),
                     std::make_move_iterator(items.end()));
    return std::queue<T>(std::move(dq)); // O(1) move into queue
  }

  // [MEDIUM-1] O(N) Heap Construction via `std::priority_queue` Container Init:
  // Pushing N elements one-by-one into `priority_queue` costs O(N log N).
  // Passing an existing `std::vector` to `std::priority_queue`'s constructor
  // runs `std::make_heap` (Floyd's algorithm) in O(N) time!
  std::priority_queue<int> makeMaxHeapLinear(std::vector<int> values) {
    return std::priority_queue<int>(std::less<int>{}, std::move(values));
  }

  // ============================================================================
  // LEVEL 2 — PHASE 3: PROTECTED MEMBER `c` (INSPECT & CLEAR IN O(1)/O(N))
  // ============================================================================
  // Why does `std::queue` make its underlying container `protected: Container
  // c;` instead of `private`?
  //   Specifically so subclasses can access `this->c` when needed for:
  //     - Non-destructive iteration without copying the whole queue!
  //     - O(N) `clear()` without a `while (!empty()) pop();` loop!
  //     - `reserve()` on a `vector`-backed `std::stack` or
  //     `std::priority_queue`!

  template <typename T, typename Container = std::deque<T>>
  class InspectableQueue : public std::queue<T, Container> {
  public:
    using std::queue<T, Container>::queue; // Inherit all constructors!

    const Container &underlying() const { return this->c; }

    void clear() { this->c.clear(); }

    template <typename Pred> bool anyMatch(Pred pred) const {
      return std::any_of(this->c.begin(), this->c.end(), pred);
    }
  };

  // ============================================================================
  // LEVEL 2 — PHASE 4: CUSTOM MINIMAL BACKING CONTAINER FOR STD::QUEUE
  // ============================================================================
  // What methods MUST a custom container provide to back `std::queue<T,
  // MyCont>`?
  //   - Type aliases: `value_type`, `reference`, `const_reference`, `size_type`
  //   - Methods: `empty()`, `size()`, `front()`, `back()`, `push_back(...)`,
  //   `pop_front()`
  //
  // Below is a minimal fixed-capacity `RingBuffer<T, Cap>` that satisfies those
  // exact requirements, letting `std::queue<int, RingBuffer<int, 8>>` work with
  // ZERO dynamic heap allocations!

  template <typename T, size_t Cap> class RingBuffer {
  public:
    using value_type = T;
    using reference = T &;
    using const_reference = const T &;
    using size_type = size_t;

    bool empty() const { return count_ == 0; }
    size_type size() const { return count_; }

    reference front() {
      assert(count_ > 0);
      return data_[head_];
    }
    const_reference front() const {
      assert(count_ > 0);
      return data_[head_];
    }

    reference back() {
      assert(count_ > 0);
      return data_[(tail_ + Cap - 1) % Cap];
    }
    const_reference back() const {
      assert(count_ > 0);
      return data_[(tail_ + Cap - 1) % Cap];
    }

    void push_back(const T &val) {
      assert(count_ < Cap);
      data_[tail_] = val;
      tail_ = (tail_ + 1) % Cap;
      ++count_;
    }

    void push_back(T &&val) {
      assert(count_ < Cap);
      data_[tail_] = std::move(val);
      tail_ = (tail_ + 1) % Cap;
      ++count_;
    }

    void pop_front() {
      assert(count_ > 0);
      head_ = (head_ + 1) % Cap;
      --count_;
    }

  private:
    T data_[Cap]{};
    size_t head_ = 0;
    size_t tail_ = 0;
    size_t count_ = 0;
  };

  // ============================================================================
  // LEVEL 2 — PHASE 5: BATCH-SEEDED QUEUE ALGORITHMS (HARD)
  // ============================================================================

  // [HARD-1] Reverse the first `k` elements of `q`, keeping the remaining
  // `N - k` elements in their original relative order!
  // Complexity: O(N) time, O(K) auxiliary stack space.
  void reverseFirstK(std::queue<int> & q, size_t k) {
    if (k <= 1 || k > q.size())
      return;
    std::stack<int> st;
    for (size_t i = 0; i < k; ++i) {
      st.push(q.front());
      q.pop();
    }
    while (!st.empty()) {
      q.push(st.top());
      st.pop();
    }
    const size_t tailCount = q.size() - k;
    for (size_t i = 0; i < tailCount; ++i) {
      q.push(q.front());
      q.pop();
    }
  }

  // [HARD-2] Interleave the first half of an even-sized queue with the second
  // half: Input:  [1, 2, 3, 4, 5, 6] Output: [1, 4, 2, 5, 3, 6] Technique
  // (using 1 auxiliary stack in O(N) time):
  //   1. Push first half [1, 2, 3] to stack -> stack top=3, q=[4, 5, 6]
  //   2. Enqueue stack back to q            -> q=[4, 5, 6, 3, 2, 1]
  //   3. Rotate first half [4, 5, 6] to back-> q=[3, 2, 1, 4, 5, 6]
  //   4. Push first half [3, 2, 1] to stack -> stack top=1, q=[4, 5, 6]
  //   5. Interleave: pop stack (1), pop q (4), repeat!
  void interleaveHalves(std::queue<int> & q) {
    assert(q.size() % 2 == 0);
    if (q.size() <= 2)
      return;

    const size_t half = q.size() / 2;
    std::stack<int> st;

    for (size_t i = 0; i < half; ++i) {
      st.push(q.front());
      q.pop();
    }
    while (!st.empty()) {
      q.push(st.top());
      st.pop();
    }
    for (size_t i = 0; i < half; ++i) {
      q.push(q.front());
      q.pop();
    }
    for (size_t i = 0; i < half; ++i) {
      st.push(q.front());
      q.pop();
    }

    while (!st.empty()) {
      q.push(st.top());
      st.pop();
      q.push(q.front());
      q.pop();
    }
  }

  // ============================================================================
  // LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
  // ============================================================================

  template <typename Q> std::vector<int> drainToVector(Q q) {
    std::vector<int> out;
    while (!q.empty()) {
      out.push_back(q.front());
      q.pop();
    }
    return out;
  }

  void runTracedExamples() {
    std::cout << "\n=== Phase 6A: Traced `reverseFirstK({10,20,30,40,50}, "
                 "k=3)` ===\n";
    // 1. Pop 3 into stack: st=[10,20,30(top)], q=[40,50]
    // 2. Push stack to q:  q=[40,50,30,20,10]
    // 3. Rotate N-k=2:     q=[30,20,10,40,50]
    auto q = makeQueueFromVector<int>({10, 20, 30, 40, 50});
    reverseFirstK(q, 3);
    std::cout << "  After reverseFirstK(3): ";
    for (int x : drainToVector(q))
      std::cout << x << " ";
    std::cout << "\n";
  }

  void runSelfTests() {
    // Phase 1 & 2 tests
    auto q1 = makeQueueFromVector<int>({10, 20, 30});
    assert((drainToVector(q1) == std::vector<int>{10, 20, 30}));

    auto pq = makeMaxHeapLinear({4, 15, 7, 2, 20});
    assert(pq.top() == 20);

    // Phase 3 tests: InspectableQueue accessing protected `c`
    std::deque<int> init = {5, 12, 19};
    InspectableQueue<int> iq(std::move(init));
    assert(iq.anyMatch([](int x) { return x > 15; }));
    assert(iq.underlying().size() == 3);
    iq.clear();
    assert(iq.empty());

    // Phase 4 tests: Custom RingBuffer backing std::queue
    std::queue<int, RingBuffer<int, 4>> ringQ;
    ringQ.push(1);
    ringQ.push(2);
    ringQ.push(3);
    assert(ringQ.front() == 1 && ringQ.back() == 3);
    ringQ.pop();
    ringQ.push(4);
    ringQ.push(5); // Wraps around without heap allocation
    assert((drainToVector(ringQ) == std::vector<int>{2, 3, 4, 5}));

    // Phase 5 tests: reverseFirstK & interleaveHalves
    auto qRev = makeQueueFromVector<int>({10, 20, 30, 40, 50});
    reverseFirstK(qRev, 3);
    assert((drainToVector(qRev) == std::vector<int>{30, 20, 10, 40, 50}));

    auto qInt = makeQueueFromVector<int>({1, 2, 3, 4, 5, 6});
    interleaveHalves(qInt);
    assert((drainToVector(qInt) == std::vector<int>{1, 4, 2, 5, 3, 6}));

    std::cout
        << "\n[PASS] All C06 container-init & adaptor assertions passed!\n";
  }

  int main() {
    demonstrateCopyVsMoveInit();
    runTracedExamples();
    runSelfTests();
    return 0;
  }
