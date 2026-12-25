// ============================================================================
// A08. Binary Search Tree (BST) — Insert, Delete, Validate, Bounds & LCA
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> A Fundamental
// Standard: C++17 (<cassert>, <cstddef>, <iostream>, <limits>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — BST Invariant, Insert, Search & Ordered Traversals
//     Phase 1: BST Property, Recursive/Iterative Insert, Search & Min/Max
//     Phase 2: Inorder Sorted Yield, K-th Smallest & K-th Largest
//
//   LEVEL 2 — Deletion, Validation, Queries & Balancing
//     Phase 3: BST Deletion (0-Child, 1-Child & 2-Child Inorder Successor)
//     Phase 4: Range-Bounded `isValidBst`, Floor/Ceil & Inorder Successor
//     Phase 5: BST LCA, Pruned Range Query [L..R] & Balanced Build from Sorted
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - insert / search / delete / floor / ceil / LCA : O(H) time
//     (O(log N) when balanced, O(N) worst-case if skewed)
//   - isValidBst / buildBalancedBstFromSorted       : O(N) time
// ============================================================================

#include <cassert>
#include <cstddef>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

struct BstNode {
    int key;
    BstNode* left = nullptr;
    BstNode* right = nullptr;
    explicit BstNode(int k) : key(k) {}
};

void freeBst(BstNode* node) {
    if (!node) return;
    freeBst(node->left);
    freeBst(node->right);
    delete node;
}

// ============================================================================
// LEVEL 1 — PHASE 1: BST INVARIANT, INSERT, SEARCH & MIN/MAX
// ============================================================================
// Strict BST Invariant:
//   For every node `u`:
//     - EVERY key in `u->left`  is strictly `< u->key`
//     - EVERY key in `u->right` is strictly `> u->key`
//   (Notice: "every key in the subtree", NOT just immediate children!)

// [SIMPLE-1] Recursive insert (ignores duplicate keys).
BstNode* insertBst(BstNode* root, int key) {
    if (!root) return new BstNode(key);
    if (key < root->key) {
        root->left = insertBst(root->left, key);
    } else if (key > root->key) {
        root->right = insertBst(root->right, key);
    }
    return root;
}

// [SIMPLE-2] Iterative search in O(H) time and O(1) space (zero stack frames).
bool searchBst(const BstNode* root, int key) {
    const BstNode* curr = root;
    while (curr != nullptr) {
        if (key == curr->key) return true;
        curr = (key < curr->key) ? curr->left : curr->right;
    }
    return false;
}

// [SIMPLE-3] Minimum & Maximum key nodes (walk leftmost / rightmost spine).
const BstNode* minNode(const BstNode* node) {
    if (!node) return nullptr;
    while (node->left != nullptr) node = node->left;
    return node;
}

const BstNode* maxNode(const BstNode* node) {
    if (!node) return nullptr;
    while (node->right != nullptr) node = node->right;
    return node;
}

// ============================================================================
// LEVEL 1 — PHASE 2: INORDER, K-TH SMALLEST & K-TH LARGEST
// ============================================================================
// Inorder traversal (Left -> Root -> Right) visits BST keys in strictly
// ascending sorted order! Reverse inorder (Right -> Root -> Left) visits
// keys in strictly descending order.

void inorderCollect(const BstNode* node, std::vector<int>& out) {
    if (!node) return;
    inorderCollect(node->left, out);
    out.push_back(node->key);
    inorderCollect(node->right, out);
}

// [MEDIUM-1] K-th smallest (1-indexed) with early-stop reference counter `k`.
void kthSmallestHelper(const BstNode* node, int& k, int& ans, bool& found) {
    if (!node || found) return;
    kthSmallestHelper(node->left, k, ans, found);
    if (found) return;
    if (--k == 0) {
        ans = node->key;
        found = true;
        return;
    }
    kthSmallestHelper(node->right, k, ans, found);
}

std::pair<bool, int> kthSmallest(const BstNode* root, int k) {
    if (k <= 0) return {false, 0};
    int ans = 0;
    bool found = false;
    kthSmallestHelper(root, k, ans, found);
    return {found, ans};
}

// [MEDIUM-2] K-th largest (1-indexed) via reverse inorder (Right -> Root -> Left).
void kthLargestHelper(const BstNode* node, int& k, int& ans, bool& found) {
    if (!node || found) return;
    kthLargestHelper(node->right, k, ans, found);
    if (found) return;
    if (--k == 0) {
        ans = node->key;
        found = true;
        return;
    }
    kthLargestHelper(node->left, k, ans, found);
}

std::pair<bool, int> kthLargest(const BstNode* root, int k) {
    if (k <= 0) return {false, 0};
    int ans = 0;
    bool found = false;
    kthLargestHelper(root, k, ans, found);
    return {found, ans};
}

// ============================================================================
// LEVEL 2 — PHASE 3: BST DELETION (ALL 3 CASES)
// ============================================================================
// Deleting `key` from a BST has 3 cases once the target node is located:
//   Case 1 (0 children / leaf): delete node and return `nullptr`.
//   Case 2 (1 child):           delete node and return its single child.
//   Case 3 (2 children):        find the inorder successor `succ` (the minimum
//                               node in `node->right`), copy `succ->key` into
//                               `node->key`, and recursively delete `succ->key`
//                               from `node->right`!
// Complexity: O(H) time.

BstNode* deleteBst(BstNode* root, int key) {
    if (!root) return nullptr;

    if (key < root->key) {
        root->left = deleteBst(root->left, key);
    } else if (key > root->key) {
        root->right = deleteBst(root->right, key);
    } else {
        // Found target node
        if (!root->left) {
            BstNode* rightChild = root->right;
            delete root;
            return rightChild;
        }
        if (!root->right) {
            BstNode* leftChild = root->left;
            delete root;
            return leftChild;
        }
        // Case 3: 2 children -> replace with inorder successor
        const BstNode* succ = minNode(root->right);
        root->key = succ->key;
        root->right = deleteBst(root->right, succ->key);
    }
    return root;
}

// ============================================================================
// LEVEL 2 — PHASE 4: VALIDATION, FLOOR/CEIL & INORDER SUCCESSOR
// ============================================================================

// [MEDIUM-3] Range-Bounded BST Validation:
// Classic pitfall: checking only `node->left->key < node->key < node->right->key`
// FAILS on a tree like `50 -> right=70 -> left=40` (40 < 70 locally, but 40 < 50
// violates the ancestor 50's right-subtree bound!).
// Fix: propagate strict `(lo, hi)` bounds down the recursion.
bool isValidBstRange(const BstNode* node, long long lo, long long hi) {
    if (!node) return true;
    if (node->key <= lo || node->key >= hi) return false;
    return isValidBstRange(node->left, lo, node->key) &&
           isValidBstRange(node->right, node->key, hi);
}

bool isValidBst(const BstNode* root) {
    return isValidBstRange(root,
                           std::numeric_limits<long long>::min(),
                           std::numeric_limits<long long>::max());
}

// [MEDIUM-4] Floor & Ceil in O(H) time, O(1) space:
//   - floorKey(x): largest key in BST <= x.
//   - ceilKey(x) : smallest key in BST >= x.
std::pair<bool, int> floorKey(const BstNode* root, int x) {
    bool found = false;
    int best = 0;
    const BstNode* curr = root;
    while (curr != nullptr) {
        if (curr->key == x) return {true, x};
        if (curr->key < x) {
            best = curr->key; // Candidate <= x; try to find a larger one on right
            found = true;
            curr = curr->right;
        } else {
            curr = curr->left;
        }
    }
    return {found, best};
}

std::pair<bool, int> ceilKey(const BstNode* root, int x) {
    bool found = false;
    int best = 0;
    const BstNode* curr = root;
    while (curr != nullptr) {
        if (curr->key == x) return {true, x};
        if (curr->key > x) {
            best = curr->key; // Candidate >= x; try to find a smaller one on left
            found = true;
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return {found, best};
}

// [HARD-1] Inorder Successor of `target` in O(H) time without parent pointers:
// The smallest key strictly greater than `target` is identical to `ceilKey(root, target + 1)`
// when keys are integers, or equivalently walking down from `root` and recording
// the last node where we branched LEFT (`curr->key > target`).
const BstNode* inorderSuccessor(const BstNode* root, int target) {
    const BstNode* succ = nullptr;
    const BstNode* curr = root;
    while (curr != nullptr) {
        if (curr->key > target) {
            succ = curr;
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return succ;
}

// ============================================================================
// LEVEL 2 — PHASE 5: BST LCA, RANGE QUERY & BALANCED CONSTRUCTION
// ============================================================================

// [HARD-2] Lowest Common Ancestor in a BST in O(H) time, O(1) space:
// Walk down from `root`:
//   - If both `a` and `b` are `< curr->key`, LCA is in `curr->left`.
//   - If both `a` and `b` are `> curr->key`, LCA is in `curr->right`.
//   - Otherwise (`a` and `b` split, or one equals `curr->key`), `curr` IS the LCA!
const BstNode* lowestCommonAncestorBst(const BstNode* root, int a, int b) {
    const BstNode* curr = root;
    while (curr != nullptr) {
        if (a < curr->key && b < curr->key) {
            curr = curr->left;
        } else if (a > curr->key && b > curr->key) {
            curr = curr->right;
        } else {
            return curr;
        }
    }
    return nullptr;
}

// [HARD-3] Pruned Range Query [low, high]:
// Only descends into `left` if `node->key > low`, and into `right` if
// `node->key < high`. Complexity: O(H + K) where K is output size.
void rangeQueryBst(const BstNode* node, int low, int high, std::vector<int>& out) {
    if (!node) return;
    if (node->key > low) rangeQueryBst(node->left, low, high, out);
    if (node->key >= low && node->key <= high) out.push_back(node->key);
    if (node->key < high) rangeQueryBst(node->right, low, high, out);
}

// [HARD-4] Build a Height-Balanced BST from a Sorted Array in O(N) time:
// Picking the midpoint `mid` as root guarantees |height(L) - height(R)| <= 1
// at every node, giving optimal O(log N) search height.
BstNode* buildBalancedHelper(const std::vector<int>& sorted, int lo, int hi) {
    if (lo > hi) return nullptr;
    const int mid = lo + (hi - lo) / 2;
    BstNode* node = new BstNode(sorted[static_cast<size_t>(mid)]);
    node->left = buildBalancedHelper(sorted, lo, mid - 1);
    node->right = buildBalancedHelper(sorted, mid + 1, hi);
    return node;
}

BstNode* buildBalancedBstFromSorted(const std::vector<int>& sorted) {
    if (sorted.empty()) return nullptr;
    return buildBalancedHelper(sorted, 0, static_cast<int>(sorted.size()) - 1);
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced K-th Smallest ===\n";
    // Insert {50, 30, 70, 20, 40, 60, 80}:
    //   Inorder sequence: 20, 30, 40, 50, 60, 70, 80
    //   kthSmallest(k=3):
    //     visits 20 (k: 3->2)
    //     visits 30 (k: 2->1)
    //     visits 40 (k: 1->0 -> found! ans = 40)
    BstNode* root = nullptr;
    for (int x : {50, 30, 70, 20, 40, 60, 80}) {
        root = insertBst(root, x);
    }
    auto k3 = kthSmallest(root, 3);
    std::cout << "  3rd smallest = " << k3.second << "\n";

    std::cout << "\n=== Phase 6B: Traced 2-Child Delete (delete 50) ===\n";
    // Deleting root 50 (has left=30, right=70):
    //   1. Find minNode(root->right) -> 60 (inorder successor).
    //   2. Copy 60 into root->key -> root becomes 60.
    //   3. Delete 60 from root->right (leaf case -> 70->left becomes nullptr).
    //   New inorder: 20, 30, 40, 60, 70, 80 (still strictly sorted!).
    root = deleteBst(root, 50);
    std::vector<int> afterDel;
    inorderCollect(root, afterDel);
    std::cout << "  Inorder after deleting 50: ";
    for (int x : afterDel) std::cout << x << " ";
    std::cout << "\n";
    freeBst(root);
}

void runSelfTests() {
    // Phase 1 & 2 tests
    BstNode* root = nullptr;
    for (int x : {50, 30, 70, 20, 40, 60, 80}) {
        root = insertBst(root, x);
    }
    assert(searchBst(root, 40) && !searchBst(root, 99));
    assert(minNode(root)->key == 20 && maxNode(root)->key == 80);
    assert((kthSmallest(root, 3) == std::pair<bool, int>{true, 40}));
    assert((kthLargest(root, 2) == std::pair<bool, int>{true, 70}));
    assert(!kthSmallest(root, 10).first);

    // Phase 3 tests: Delete leaf, 1-child, 2-child
    root = deleteBst(root, 20); // Leaf
    assert(!searchBst(root, 20));
    root = deleteBst(root, 30); // 1 child (40)
    assert(!searchBst(root, 30) && searchBst(root, 40));
    root = deleteBst(root, 50); // 2 children (successor 60)
    assert(!searchBst(root, 50) && root->key == 60 && isValidBst(root));

    // Phase 4 tests: Invalid BST trap, Floor, Ceil, Inorder Successor
    BstNode* sneaky = new BstNode(50);
    sneaky->right = new BstNode(70);
    sneaky->right->left = new BstNode(40); // Locally < 70, but violates 50!
    assert(!isValidBst(sneaky));
    freeBst(sneaky);

    assert((floorKey(root, 65) == std::pair<bool, int>{true, 60}));
    assert((ceilKey(root, 65) == std::pair<bool, int>{true, 70}));
    assert(!floorKey(root, 10).first);
    assert(inorderSuccessor(root, 40)->key == 60);
    assert(inorderSuccessor(root, 80) == nullptr);

    // Phase 5 tests: LCA, Range Query, Balanced Build
    assert(lowestCommonAncestorBst(root, 40, 80)->key == 60);
    assert(lowestCommonAncestorBst(root, 70, 80)->key == 70);

    std::vector<int> ranged;
    rangeQueryBst(root, 40, 75, ranged);
    assert((ranged == std::vector<int>{40, 60, 70}));
    freeBst(root);

    BstNode* bal = buildBalancedBstFromSorted({10, 20, 30, 40, 50, 60, 70});
    assert(bal->key == 40 && isValidBst(bal));
    std::vector<int> balInorder;
    inorderCollect(bal, balInorder);
    assert((balInorder == std::vector<int>{10, 20, 30, 40, 50, 60, 70}));
    freeBst(bal);

    std::cout << "\n[PASS] All A08 BST assertions passed!\n";
}

int main() {
    std::cout << "=== A08: BST Insert, Delete, Validate & LCA (2 Levels) ===\n";
    runTracedExamples();
    runSelfTests();
    return 0;
}
