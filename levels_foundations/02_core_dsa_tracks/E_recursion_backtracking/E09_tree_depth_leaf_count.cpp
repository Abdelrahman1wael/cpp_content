// ============================================================================
// E09. Binary Tree Recursion — Depth, Balance, Diameter, Path Sum & LCA
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> E Recursion & Backtracking
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <limits>, <memory>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Depth, Leaves & O(N) Height-Balance Check
//     Phase 1: maxDepth, minDepth (One-Child Pitfall!), countNodes & Leaves
//     Phase 2: O(N) Bottom-Up Balanced Check (Sentinel -1 vs O(N^2) Naive)
//
//   LEVEL 2 — Diameter, Symmetry, Root-to-Leaf Paths, Max Path Sum & LCA
//     Phase 3: Diameter of Binary Tree (O(N)) & Mirror Symmetry Check
//     Phase 4: Root-to-Leaf Target Path Sum & Backtracking Path Collector
//     Phase 5: Any-to-Any Max Path Sum (LeetCode 124) & General Tree LCA
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - All traversals, diameter, balance, LCA, maxPathSum : O(N) time, O(H) stack
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <limits>
#include <memory>
#include <vector>

struct TreeNode {
    int val;
    std::unique_ptr<TreeNode> left;
    std::unique_ptr<TreeNode> right;

    explicit TreeNode(int v, std::unique_ptr<TreeNode> l = nullptr,
                      std::unique_ptr<TreeNode> r = nullptr)
        : val(v), left(std::move(l)), right(std::move(r)) {}
};

std::unique_ptr<TreeNode> makeNode(int v,
                                   std::unique_ptr<TreeNode> l = nullptr,
                                   std::unique_ptr<TreeNode> r = nullptr) {
    return std::make_unique<TreeNode>(v, std::move(l), std::move(r));
}

// ============================================================================
// LEVEL 1 — PHASE 1: MAX/MIN DEPTH, NODES & LEAVES (SIMPLE -> MEDIUM)
// ============================================================================

// [SIMPLE-1] Maximum depth (height in nodes; empty = 0, single node = 1).
int maxDepth(const TreeNode* r) {
    if (!r) return 0;
    return 1 + std::max(maxDepth(r->left.get()), maxDepth(r->right.get()));
}

// [MEDIUM-1] Minimum depth to a REAL leaf (a node with BOTH children null):
// CLASSIC PITFALL:
//   Writing `1 + std::min(minDepth(left), minDepth(right))` FAILS on a skewed
//   node `1 -> right=2`! Because `left == nullptr` returns 0, `min(0, 1) + 1`
//   falsely claims depth 1 even though node `1` is NOT a leaf!
// Fix: If one child is null, MUST take the non-null child's depth.
int minDepth(const TreeNode* r) {
    if (!r) return 0;
    if (!r->left) return 1 + minDepth(r->right.get());
    if (!r->right) return 1 + minDepth(r->left.get());
    return 1 + std::min(minDepth(r->left.get()), minDepth(r->right.get()));
}

int countNodes(const TreeNode* r) {
    if (!r) return 0;
    return 1 + countNodes(r->left.get()) + countNodes(r->right.get());
}

int countLeaves(const TreeNode* r) {
    if (!r) return 0;
    if (!r->left && !r->right) return 1;
    return countLeaves(r->left.get()) + countLeaves(r->right.get());
}

// ============================================================================
// LEVEL 1 — PHASE 2: O(N) BOTTOM-UP BALANCED CHECK
// ============================================================================
// A binary tree is height-balanced iff for EVERY node, `|h(L) - h(R)| <= 1`.
// Computing `height()` top-down at each node costs O(N^2) on a skewed tree.
// Bottom-up post-order computes height AND checks balance in ONE O(N) pass by
// returning `-1` as soon as any subtree is unbalanced!

int checkBalanceHeight(const TreeNode* r) {
    if (!r) return 0;
    int lh = checkBalanceHeight(r->left.get());
    if (lh == -1) return -1;
    int rh = checkBalanceHeight(r->right.get());
    if (rh == -1) return -1;
    if (std::abs(lh - rh) > 1) return -1;
    return 1 + std::max(lh, rh);
}

bool isHeightBalanced(const TreeNode* root) {
    return checkBalanceHeight(root) != -1;
}

// ============================================================================
// LEVEL 2 — PHASE 3: DIAMETER (O(N)) & MIRROR SYMMETRY
// ============================================================================

// [MEDIUM-2] Diameter in EDGES (longest path between any two nodes):
// At each node `r`, the longest path passing THROUGH `r` has `lh + rh` edges.
int diameterHelper(const TreeNode* r, int& bestEdges) {
    if (!r) return 0;
    int lh = diameterHelper(r->left.get(), bestEdges);
    int rh = diameterHelper(r->right.get(), bestEdges);
    bestEdges = std::max(bestEdges, lh + rh);
    return 1 + std::max(lh, rh);
}

int treeDiameterEdges(const TreeNode* root) {
    int best = 0;
    diameterHelper(root, best);
    return best;
}

// [SIMPLE-2] Check if two subtrees are mirror images of each other.
bool isMirrorPair(const TreeNode* a, const TreeNode* b) {
    if (!a && !b) return true;
    if (!a || !b) return false;
    return a->val == b->val &&
           isMirrorPair(a->left.get(), b->right.get()) &&
           isMirrorPair(a->right.get(), b->left.get());
}

bool isSymmetricTree(const TreeNode* root) {
    if (!root) return true;
    return isMirrorPair(root->left.get(), root->right.get());
}

// ============================================================================
// LEVEL 2 — PHASE 4: ROOT-TO-LEAF PATH SUM & ALL PATHS BACKTRACKING
// ============================================================================

bool hasRootToLeafSum(const TreeNode* r, int targetSum) {
    if (!r) return false;
    if (!r->left && !r->right) return r->val == targetSum;
    int rem = targetSum - r->val;
    return hasRootToLeafSum(r->left.get(), rem) ||
           hasRootToLeafSum(r->right.get(), rem);
}

void collectPathsHelper(const TreeNode* r, int rem, std::vector<int>& cur,
                        std::vector<std::vector<int>>& out) {
    if (!r) return;
    cur.push_back(r->val);
    if (!r->left && !r->right && rem == r->val) {
        out.push_back(cur);
    } else {
        collectPathsHelper(r->left.get(), rem - r->val, cur, out);
        collectPathsHelper(r->right.get(), rem - r->val, cur, out);
    }
    cur.pop_back(); // Backtrack!
}

std::vector<std::vector<int>> rootToLeafPathsWithSum(const TreeNode* root,
                                                     int targetSum) {
    std::vector<std::vector<int>> out;
    std::vector<int> cur;
    collectPathsHelper(root, targetSum, cur, out);
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 5: MAX PATH SUM (ANY-TO-ANY) & GENERAL TREE LCA
// ============================================================================

// [HARD-1] Binary Tree Maximum Path Sum (LeetCode 124):
// A path can start and end at ANY nodes (even a single negative node if all
// values are negative!).
//   - Downward gain from child: `std::max(0, dfs(child))` (clamp negative
//     branches to 0 because we can choose NOT to extend into them!).
//   - Arch through `r`: `r->val + leftGain + rightGain` updates `bestSum`.
//   - Return to parent: `r->val + std::max(leftGain, rightGain)` (can only pick
//     ONE branch when continuing upward!).
int maxPathSumHelper(const TreeNode* r, int& bestSum) {
    if (!r) return 0;
    int leftGain = std::max(0, maxPathSumHelper(r->left.get(), bestSum));
    int rightGain = std::max(0, maxPathSumHelper(r->right.get(), bestSum));
    bestSum = std::max(bestSum, r->val + leftGain + rightGain);
    return r->val + std::max(leftGain, rightGain);
}

int maxAnyPathSum(const TreeNode* root) {
    assert(root != nullptr);
    int bestSum = std::numeric_limits<int>::min();
    maxPathSumHelper(root, bestSum);
    return bestSum;
}

// [HARD-2] Lowest Common Ancestor in a General Binary Tree (O(N) time):
// Returns `r` if `r` equals `p` or `q`, OR if `p` and `q` live in opposite
// subtrees (`left != nullptr && right != nullptr`).
const TreeNode* lowestCommonAncestor(const TreeNode* r, int p, int q) {
    if (!r || r->val == p || r->val == q) return r;
    const TreeNode* left = lowestCommonAncestor(r->left.get(), p, q);
    const TreeNode* right = lowestCommonAncestor(r->right.get(), p, q);
    if (left && right) return r;
    return left ? left : right;
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "=== Phase 6A: Traced `minDepth` One-Child Skewed Case ===\n";
    // Tree: 1 -> right=2 -> right=3 (only leaf is 3 at depth 3!)
    auto skewed = makeNode(1, nullptr, makeNode(2, nullptr, makeNode(3)));
    std::cout << "  minDepth(skewed 1->2->3) = " << minDepth(skewed.get())
              << ", isHeightBalanced = "
              << (isHeightBalanced(skewed.get()) ? "true" : "false") << "\n";

    std::cout << "\n=== Phase 6B: Traced `maxAnyPathSum` ===\n";
    // Tree:      -10
    //           /    \ .
    //          9     20
    //               /  \ .
    //              15   7
    //   At 20: leftGain=15, rightGain=7 -> arch = 20 + 15 + 7 = 42 (BEST!)
    //   Return to -10: 20 + max(15, 7) = 35; arch at -10 = -10 + 9 + 35 = 34 < 42.
    auto t = makeNode(-10, makeNode(9),
                      makeNode(20, makeNode(15), makeNode(7)));
    std::cout << "  maxAnyPathSum = " << maxAnyPathSum(t.get()) << "\n";
}

void runSelfTests() {
    // Phase 1 & 2 tests
    auto t = makeNode(1, makeNode(2, makeNode(4), makeNode(5)), makeNode(3));
    assert(maxDepth(t.get()) == 3);
    assert(minDepth(t.get()) == 2); // Leaf 3 is at depth 2
    assert(countNodes(t.get()) == 5 && countLeaves(t.get()) == 3);
    assert(isHeightBalanced(t.get()));

    auto skewed = makeNode(1, nullptr, makeNode(2, nullptr, makeNode(3)));
    assert(minDepth(skewed.get()) == 3 && !isHeightBalanced(skewed.get()));

    // Phase 3 tests: Diameter & Symmetry
    assert(treeDiameterEdges(t.get()) == 3); // 4 -> 2 -> 1 -> 3 (or 5 -> 2 -> 1 -> 3)
    auto sym = makeNode(1, makeNode(2, makeNode(3), makeNode(4)),
                           makeNode(2, makeNode(4), makeNode(3)));
    assert(isSymmetricTree(sym.get()) && !isSymmetricTree(t.get()));

    // Phase 4 tests: Root-to-leaf path sum
    assert(hasRootToLeafSum(t.get(), 8));  // 1 + 2 + 5 = 8
    assert(!hasRootToLeafSum(t.get(), 99));
    auto paths = rootToLeafPathsWithSum(t.get(), 7); // 1 + 2 + 4 = 7
    assert(paths.size() == 1 && (paths[0] == std::vector<int>{1, 2, 4}));

    // Phase 5 tests: Max Path Sum & LCA
    auto negRoot = makeNode(-10, makeNode(9),
                            makeNode(20, makeNode(15), makeNode(7)));
    assert(maxAnyPathSum(negRoot.get()) == 42);
    assert(lowestCommonAncestor(t.get(), 4, 5)->val == 2);
    assert(lowestCommonAncestor(t.get(), 4, 3)->val == 1);

    std::cout << "\n[PASS] All E09 binary-tree recursion assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
