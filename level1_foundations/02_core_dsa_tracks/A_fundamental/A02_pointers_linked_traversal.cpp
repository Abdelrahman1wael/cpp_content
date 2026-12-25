// ============================================================================
// A02. Pointers — Linked List Traversal, Two-Pointer & In-Place Rewiring
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> A Fundamental
// Standard: C++17 (<cassert>, <cstddef>, <iostream>, <utility>, <vector>)
//
// WHAT THIS FILE COVERS:
//   1. Singly Linked List Anatomy: Node layout, cache vs O(1) splicing, dummy head
//   2. [SIMPLE]   pushFront, pushBack, length, threshold scan, safe freeList
//   3. [MEDIUM]   Adjacent-pair drop count, fast/slow middle, K-th from end
//   4. [MEDIUM]   Dummy-head removal (removeAllWithValue) without edge-case bugs
//   5. [HARD]     In-place 3-pointer reversal & partial sublist reversal [L..R]
//   6. [HARD]     Floyd's Tortoise & Hare cycle detection + cycle entry proof
//   7. [HARD]     In-place merge of two sorted linked lists (O(1) extra space)
//   8. Step-by-step traced walkthroughs & leak-free <cassert> self-test suite
// ============================================================================

#include <cassert>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

struct ListNode {
    int key;
    int value;
    ListNode* next;
};

// ============================================================================
// SECTION 1: SIMPLE OPERATIONS & SAFE LIFECYCLE
// ============================================================================
// Unlike std::vector (contiguous array), a singly linked list allocates each
// node independently on the heap and links them via `next` pointers:
//   head -> [k1|v1|*] -> [k2|v2|*] -> [k3|v3|nullptr]
//
// Trade-offs:
//   + O(1) insertion/removal when you already hold the predecessor pointer.
//   + No reallocation/copying of existing elements when growing.
//   - O(N) random access (must walk `next` pointers sequentially).
//   - Poor CPU cache locality ("pointer chasing") + 1 pointer overhead/node.

// [SIMPLE-1] Prepend a node at the front in O(1) time.
void pushFront(ListNode*& head, int key, int value) {
    head = new ListNode{key, value, head};
}

// [SIMPLE-2] Append a node at the back in O(N) time (no tail pointer).
void pushBack(ListNode*& head, int key, int value) {
    ListNode* node = new ListNode{key, value, nullptr};
    if (!head) {
        head = node;
        return;
    }
    ListNode* curr = head;
    while (curr->next != nullptr) {
        curr = curr->next;
    }
    curr->next = node;
}

// Helper: build a list from (key, value) pairs preserving order.
ListNode* buildList(const std::vector<std::pair<int, int>>& items) {
    ListNode dummy{0, 0, nullptr};
    ListNode* tail = &dummy;
    for (const auto& [k, v] : items) {
        tail->next = new ListNode{k, v, nullptr};
        tail = tail->next;
    }
    return dummy.next;
}

// [SIMPLE-3] Count nodes in O(N) time, O(1) space.
size_t listLength(const ListNode* head) {
    size_t count = 0;
    for (const ListNode* curr = head; curr != nullptr; curr = curr->next) {
        ++count;
    }
    return count;
}

// [SIMPLE-4] Collect keys of all nodes whose `value < threshold`.
std::vector<int> keysBelowThreshold(const ListNode* head, int threshold) {
    std::vector<int> result;
    for (const ListNode* curr = head; curr != nullptr; curr = curr->next) {
        if (curr->value < threshold) {
            result.push_back(curr->key);
        }
    }
    return result;
}

// [SIMPLE-5] Free every node in the list and reset `head` to nullptr.
void freeList(ListNode*& head) {
    while (head != nullptr) {
        ListNode* doomed = head;
        head = head->next;
        delete doomed;
    }
}

// ============================================================================
// SECTION 2: MEDIUM PATTERNS (TWO-POINTERS & DUMMY SENTINEL)
// ============================================================================

// [MEDIUM-1] Adjacent-pair traversal:
// Count how many consecutive pairs satisfy `curr->next->value < curr->value - minDrop`.
// Complexity: O(N) time, O(1) space.
int countSignificantDrops(const ListNode* head, int minDrop) {
    int drops = 0;
    for (const ListNode* curr = head; curr && curr->next; curr = curr->next) {
        if (curr->next->value < curr->value - minDrop) {
            ++drops;
        }
    }
    return drops;
}

// [MEDIUM-2] Fast/Slow pointer middle node:
// `slow` moves 1 step per iteration; `fast` moves 2 steps.
// When `fast` reaches the end:
//   - Odd length (e.g. 5 nodes: 1,2,3,4,5): `slow` is at node 3 (exact middle).
//   - Even length (e.g. 4 nodes: 1,2,3,4): `slow` is at node 3 (upper middle).
// Complexity: O(N) time, O(1) space.
const ListNode* findMiddleNode(const ListNode* head) {
    const ListNode* slow = head;
    const ListNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

// [MEDIUM-3] Find the K-th node from the end (1-indexed: k=1 is the last node)
// in a SINGLE pass without computing length first.
// Technique:
//   1. Advance `lead` by `k` steps. If `lead` hits nullptr early, list has < k nodes.
//   2. Advance `lead` and `follow` together until `lead == nullptr`.
//   3. `follow` now sits exactly `k` nodes before nullptr!
// Complexity: O(N) time, O(1) space.
const ListNode* findKthFromEnd(const ListNode* head, size_t k) {
    if (k == 0) return nullptr;
    const ListNode* lead = head;
    for (size_t i = 0; i < k; ++i) {
        if (!lead) return nullptr; // Fewer than k nodes
        lead = lead->next;
    }
    const ListNode* follow = head;
    while (lead != nullptr) {
        lead = lead->next;
        follow = follow->next;
    }
    return follow;
}

// [MEDIUM-4] Dummy Sentinel Pattern — Remove all nodes with `key == targetKey`:
// Why use a stack-allocated dummy node `ListNode dummy{0, 0, head}`?
//   Deleting the head node normally requires a special `if (curr == head)` branch.
//   With `dummy.next = head`, EVERY real node (including the old head!) has a
//   predecessor `prev`, so one uniform loop handles all deletions cleanly.
// Complexity: O(N) time, O(1) extra space.
ListNode* removeAllWithKey(ListNode* head, int targetKey) {
    ListNode dummy{0, 0, head};
    ListNode* prev = &dummy;
    while (prev->next != nullptr) {
        if (prev->next->key == targetKey) {
            ListNode* doomed = prev->next;
            prev->next = doomed->next;
            delete doomed;
        } else {
            prev = prev->next;
        }
    }
    return dummy.next;
}

// ============================================================================
// SECTION 3: HARD PATTERNS (IN-PLACE REVERSAL, CYCLE DETECTION, MERGE)
// ============================================================================

// [HARD-1] Iterative 3-pointer in-place reversal:
// Reverses `head` by flipping each `curr->next` pointer to point to `prev`.
// Crucial order inside the loop:
//   1. Save `nxt = curr->next` BEFORE overwriting `curr->next`!
//   2. Reverse link: `curr->next = prev`
//   3. Advance `prev = curr` and `curr = nxt`
// Complexity: O(N) time, O(1) space.
ListNode* reverseList(ListNode* head) {
    ListNode* prev = nullptr;
    ListNode* curr = head;
    while (curr != nullptr) {
        ListNode* nxt = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nxt;
    }
    return prev;
}

// [HARD-2] Reverse only the 1-indexed sublist [left .. right] in-place:
// Technique (Head-insertion within the sublist):
//   Let `pre` point to node `left - 1` (using a dummy node so left==1 works).
//   Let `curr` point to node `left`.
//   Repeat `(right - left)` times:
//     - Detach `move = curr->next`
//     - Splice `move` right after `pre`!
// Complexity: O(N) time, O(1) space.
ListNode* reverseSublist(ListNode* head, size_t left, size_t right) {
    if (!head || left >= right) return head;

    ListNode dummy{0, 0, head};
    ListNode* pre = &dummy;
    for (size_t i = 1; i < left && pre->next; ++i) {
        pre = pre->next;
    }

    ListNode* curr = pre->next;
    for (size_t i = 0; i < right - left && curr && curr->next; ++i) {
        ListNode* move = curr->next;
        curr->next = move->next;
        move->next = pre->next;
        pre->next = move;
    }
    return dummy.next;
}

// [HARD-3] Floyd's Tortoise & Hare Cycle Detection + Entry Finder:
// Returns the first node of the cycle if one exists, or `nullptr` if acyclic.
//
// Mathematical Proof (why resetting `slow = head` finds the cycle entry):
//   Let `L` = distance from head to cycle entry,
//       `C` = cycle length,
//       `x` = distance from cycle entry to meeting point.
//   When `slow` and `fast` first meet:
//     distance(slow) = L + x
//     distance(fast) = 2 * distance(slow) = L + x + k*C  (for some integer k >= 1)
//   Subtracting: L + x = k*C  =>  L = k*C - x = (k - 1)*C + (C - x).
//   Therefore, walking `L` steps from `head` and walking `L` steps from the
//   meeting point (which is `C - x` steps before the entry) MUST collide at
//   the exact cycle entry!
// Complexity: O(N) time, O(1) space.
ListNode* findCycleStart(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    bool hasCycle = false;

    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            hasCycle = true;
            break;
        }
    }
    if (!hasCycle) return nullptr;

    slow = head;
    while (slow != fast) {
        slow = slow->next;
        fast = fast->next;
    }
    return slow;
}

// [HARD-4] In-place merge of two sorted linked lists (sorted by `key` ascending):
// Re-links existing nodes using a dummy sentinel; allocates ZERO new heap nodes.
// Note: consumes ownership of both input lists and returns the merged head.
// Complexity: O(N + M) time, O(1) extra space.
ListNode* mergeSortedLists(ListNode* a, ListNode* b) {
    ListNode dummy{0, 0, nullptr};
    ListNode* tail = &dummy;

    while (a != nullptr && b != nullptr) {
        if (a->key <= b->key) {
            tail->next = a;
            a = a->next;
        } else {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }
    tail->next = (a != nullptr) ? a : b;
    return dummy.next;
}

// ============================================================================
// SECTION 4: STEP-BY-STEP TRACED WALKTHROUGHS
// ============================================================================

void printList(const char* label, const ListNode* head) {
    std::cout << "  " << label << ": ";
    for (const ListNode* curr = head; curr != nullptr; curr = curr->next) {
        std::cout << "(" << curr->key << ":" << curr->value << ")";
        if (curr->next) std::cout << " -> ";
    }
    std::cout << " -> null\n";
}

void runTracedExamples() {
    std::cout << "=== 1. Traced Example A: Iterative 3-Pointer Reversal ===\n";
    // List: 1 -> 2 -> 3 -> 4 -> null
    // Trace:
    //   Init:  prev=null, curr=1
    //   Iter1: nxt=2, 1->null, prev=1, curr=2   | reversed: 1->null
    //   Iter2: nxt=3, 2->1,    prev=2, curr=3   | reversed: 2->1->null
    //   Iter3: nxt=4, 3->2,    prev=3, curr=4   | reversed: 3->2->1->null
    //   Iter4: nxt=null, 4->3, prev=4, curr=null| reversed: 4->3->2->1->null
    // Return prev (node 4).
    ListNode* listA = buildList({{1, 78}, {2, 65}, {3, 74}, {4, 82}});
    printList("Before reverse", listA);
    listA = reverseList(listA);
    printList("After reverse ", listA);
    freeList(listA);

    std::cout << "\n=== 2. Traced Example B: K-th From End (k=2) ===\n";
    // List: 10 -> 20 -> 30 -> 40 -> 50 -> null
    // Step 1 (advance `lead` 2 steps): lead=30, follow=10
    // Step 2 (advance together until lead==null):
    //   lead=40, follow=20
    //   lead=50, follow=30
    //   lead=null, follow=40  -> Stop! Node 40 is 2nd from end.
    ListNode* listB = buildList({{10, 1}, {20, 2}, {30, 3}, {40, 4}, {50, 5}});
    const ListNode* kth = findKthFromEnd(listB, 2);
    std::cout << "  2nd from end: key=" << kth->key << "\n";
    freeList(listB);

    std::cout << "\n=== 3. Traced Example C: Floyd's Cycle Entry ===\n";
    // Build 1 -> 2 -> 3 -> 4 -> 5, then link 5->next = 3 (cycle of length 3: 3->4->5->3).
    // Phase 1 (meet inside cycle):
    //   t=1: slow=2, fast=3
    //   t=2: slow=3, fast=5
    //   t=3: slow=4, fast=4 -> MEET at node 4!
    // Phase 2 (reset slow=1, keep fast=4, advance both by 1):
    //   t=1: slow=2, fast=5
    //   t=2: slow=3, fast=3 -> COLLIDE at cycle entry node 3!
    ListNode* n5 = new ListNode{5, 50, nullptr};
    ListNode* n4 = new ListNode{4, 40, n5};
    ListNode* n3 = new ListNode{3, 30, n4};
    ListNode* n2 = new ListNode{2, 20, n3};
    ListNode* n1 = new ListNode{1, 10, n2};
    n5->next = n3; // Create cycle

    ListNode* entry = findCycleStart(n1);
    std::cout << "  Detected cycle entry at key=" << entry->key << "\n";
    n5->next = nullptr; // Break cycle before freeing!
    freeList(n1);
}

// ============================================================================
// SECTION 5: SELF-TESTS (<cassert>)
// ============================================================================

void runSelfTests() {
    // Test 1: pushFront, pushBack, length, keysBelowThreshold
    ListNode* h = nullptr;
    pushFront(h, 2, 65);
    pushFront(h, 1, 78);
    pushBack(h, 3, 74);
    pushBack(h, 4, 82);
    assert(listLength(h) == 4);
    assert((keysBelowThreshold(h, 75) == std::vector<int>{2, 3}));

    // Test 2: countSignificantDrops (78 -> 65 is a 13-pt drop > 5)
    assert(countSignificantDrops(h, 5) == 1);

    // Test 3: findMiddleNode & findKthFromEnd
    assert(findMiddleNode(h)->key == 3); // 4 nodes -> upper middle is 3rd node
    assert(findKthFromEnd(h, 1)->key == 4);
    assert(findKthFromEnd(h, 2)->key == 3);
    assert(findKthFromEnd(h, 4)->key == 1);
    assert(findKthFromEnd(h, 5) == nullptr);
    assert(findKthFromEnd(h, 0) == nullptr);

    // Test 4: reverseList & reverseSublist
    h = reverseList(h); // 4 -> 3 -> 2 -> 1
    assert(h->key == 4 && findKthFromEnd(h, 1)->key == 1);
    h = reverseSublist(h, 2, 3); // 4 -> 2 -> 3 -> 1
    assert(h->key == 4 && h->next->key == 2 && h->next->next->key == 3);

    // Test 5: removeAllWithKey (including head & tail removal)
    h = removeAllWithKey(h, 4); // 2 -> 3 -> 1
    h = removeAllWithKey(h, 1); // 2 -> 3
    assert(listLength(h) == 2 && h->key == 2 && h->next->key == 3);
    freeList(h);
    assert(h == nullptr);

    // Test 6: mergeSortedLists
    ListNode* a = buildList({{1, 10}, {4, 40}, {6, 60}});
    ListNode* b = buildList({{2, 20}, {3, 30}, {5, 50}});
    ListNode* m = mergeSortedLists(a, b);
    assert(listLength(m) == 6);
    int expectedKey = 1;
    for (const ListNode* p = m; p != nullptr; p = p->next) {
        assert(p->key == expectedKey++);
    }
    freeList(m);

    // Test 7: Acyclic vs Cyclic list detection
    ListNode* acyc = buildList({{1, 1}, {2, 2}, {3, 3}});
    assert(findCycleStart(acyc) == nullptr);
    freeList(acyc);

    ListNode* c3 = new ListNode{3, 3, nullptr};
    ListNode* c2 = new ListNode{2, 2, c3};
    ListNode* c1 = new ListNode{1, 1, c2};
    c3->next = c2; // Cycle at node 2
    assert(findCycleStart(c1) == c2);
    c3->next = nullptr; // Break cycle before freeing
    freeList(c1);

    std::cout << "\n[PASS] All linked-traversal self-tests passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
