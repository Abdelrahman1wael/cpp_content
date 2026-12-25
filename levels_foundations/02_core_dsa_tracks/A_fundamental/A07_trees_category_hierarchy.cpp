// ============================================================================
// A07. General Trees — N-ary Hierarchy, DFS, BFS, Subtree DP & Serialization
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> A Fundamental
// Standard: C++17 (<algorithm>, <cassert>, <cstddef>, <iostream>, <memory>, <queue>, <sstream>, <stack>, <string>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — N-ary Ownership, Recursive DFS & Iterative Stack DFS
//     Phase 1: RAII Tree Ownership (`std::unique_ptr`) & Non-Owning Observers
//     Phase 2: Preorder DFS, Postorder DFS & Iterative Preorder (`std::stack`)
//
//   LEVEL 2 — BFS, Subtree Aggregation, LCA & Serialization
//     Phase 3: BFS Level-Order, Zigzag Level-Order & Tree Width
//     Phase 4: Structural Metrics (Height, Leaves, Subtree Weight Sum)
//     Phase 5: Path-to-Node Backtracking, Lowest Common Ancestor & Serialize
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - DFS / BFS / height / leaves / serialize : O(N) time, O(H) or O(W) space
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <queue>
#include <sstream>
#include <stack>
#include <string>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: RAII TREE OWNERSHIP & NON-OWNING OBSERVERS
// ============================================================================
// Each parent node OWNS its children via `std::vector<std::unique_ptr<NaryNode>>`.
// Benefits:
//   1. Deleting `root` automatically destroys every descendant in postorder
//      with ZERO manual `delete` calls and ZERO memory leaks.
//   2. Traversal/query functions take `const NaryNode*` (non-owning raw pointer),
//      which expresses "borrow for reading only, do not transfer ownership".

struct NaryNode {
    std::string label;
    int weight;
    std::vector<std::unique_ptr<NaryNode>> children;

    explicit NaryNode(std::string lbl, int w = 1)
        : label(std::move(lbl)), weight(w) {}

    NaryNode* addChild(std::string lbl, int w = 1) {
        children.push_back(std::make_unique<NaryNode>(std::move(lbl), w));
        return children.back().get();
    }

    bool isLeaf() const { return children.empty(); }
};

// ============================================================================
// LEVEL 1 — PHASE 2: PREORDER, POSTORDER & ITERATIVE DFS
// ============================================================================
// - PREORDER  (Parent -> Children): top-down tasks (printing hierarchy,
//   cloning, serializing, passing accumulated depth/path down).
// - POSTORDER (Children -> Parent): bottom-up tasks (computing subtree sizes,
//   aggregating weights/costs, freeing memory).

// [SIMPLE-1] Recursive Preorder DFS: visit node, then each child left-to-right.
void preorderDfs(const NaryNode* node, std::vector<std::string>& out) {
    if (!node) return;
    out.push_back(node->label);
    for (const auto& ch : node->children) {
        preorderDfs(ch.get(), out);
    }
}

// [SIMPLE-2] Recursive Postorder DFS: visit all children first, then node.
void postorderDfs(const NaryNode* node, std::vector<std::string>& out) {
    if (!node) return;
    for (const auto& ch : node->children) {
        postorderDfs(ch.get(), out);
    }
    out.push_back(node->label);
}

// [MEDIUM-1] Iterative Preorder DFS using an explicit `std::stack`:
// Crucial trick: push children onto the stack in REVERSE order (right-to-left)
// so that the leftmost child sits on top of the stack and is popped FIRST!
// Avoids call-stack overflow on very deep trees (depth > 10^5).
std::vector<std::string> preorderIterative(const NaryNode* root) {
    std::vector<std::string> out;
    if (!root) return out;

    std::stack<const NaryNode*> st;
    st.push(root);
    while (!st.empty()) {
        const NaryNode* cur = st.top();
        st.pop();
        out.push_back(cur->label);

        for (auto it = cur->children.rbegin(); it != cur->children.rend(); ++it) {
            st.push(it->get());
        }
    }
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 3: BFS LEVEL-ORDER, ZIGZAG & MAXIMUM WIDTH
// ============================================================================

// [MEDIUM-2] BFS Level-Order Traversal:
// Captures `sz = q.size()` at the start of each level so all nodes at depth `d`
// are grouped into `levels[d]`.
// Complexity: O(N) time, O(W) space (W = max level width).
std::vector<std::vector<std::string>> levelOrderBfs(const NaryNode* root) {
    std::vector<std::vector<std::string>> levels;
    if (!root) return levels;

    std::queue<const NaryNode*> q;
    q.push(root);
    while (!q.empty()) {
        const size_t sz = q.size();
        levels.emplace_back();
        levels.back().reserve(sz);
        for (size_t i = 0; i < sz; ++i) {
            const NaryNode* cur = q.front();
            q.pop();
            levels.back().push_back(cur->label);
            for (const auto& ch : cur->children) {
                q.push(ch.get());
            }
        }
    }
    return levels;
}

// [MEDIUM-3] Zigzag Level-Order: even depths left-to-right, odd depths reversed.
std::vector<std::vector<std::string>> zigzagLevelOrder(const NaryNode* root) {
    auto levels = levelOrderBfs(root);
    for (size_t d = 1; d < levels.size(); d += 2) {
        std::reverse(levels[d].begin(), levels[d].end());
    }
    return levels;
}

// [MEDIUM-4] Maximum Tree Width (largest number of nodes at any single depth).
size_t maxTreeWidth(const NaryNode* root) {
    size_t best = 0;
    for (const auto& lvl : levelOrderBfs(root)) {
        best = std::max(best, lvl.size());
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 4: STRUCTURAL METRICS & SUBTREE DP
// ============================================================================

// [SIMPLE-3] Height in nodes (empty = 0, single root = 1).
int treeHeight(const NaryNode* node) {
    if (!node) return 0;
    int maxCh = 0;
    for (const auto& ch : node->children) {
        maxCh = std::max(maxCh, treeHeight(ch.get()));
    }
    return 1 + maxCh;
}

// [SIMPLE-4] Total node count.
size_t countNodes(const NaryNode* node) {
    if (!node) return 0;
    size_t total = 1;
    for (const auto& ch : node->children) {
        total += countNodes(ch.get());
    }
    return total;
}

// [SIMPLE-5] Total leaf count (nodes with 0 children).
size_t countLeaves(const NaryNode* node) {
    if (!node) return 0;
    if (node->isLeaf()) return 1;
    size_t leaves = 0;
    for (const auto& ch : node->children) {
        leaves += countLeaves(ch.get());
    }
    return leaves;
}

// [MEDIUM-5] Bottom-up Postorder Subtree Aggregation:
// Computes the sum of `weight` in the subtree rooted at `targetLabel`
// (returns -1 if `targetLabel` is not found).
int computeSubtreeWeight(const NaryNode* node, const std::string& targetLabel,
                         bool& found, int& targetSum) {
    if (!node) return 0;
    int sum = node->weight;
    for (const auto& ch : node->children) {
        sum += computeSubtreeWeight(ch.get(), targetLabel, found, targetSum);
    }
    if (!found && node->label == targetLabel) {
        found = true;
        targetSum = sum;
    }
    return sum;
}

int subtreeWeightOf(const NaryNode* root, const std::string& targetLabel) {
    bool found = false;
    int targetSum = -1;
    computeSubtreeWeight(root, targetLabel, found, targetSum);
    return targetSum;
}

// ============================================================================
// LEVEL 2 — PHASE 5: PATH BACKTRACKING, LCA & SERIALIZATION (HARD)
// ============================================================================

// [HARD-1] Find root-to-target path using DFS backtracking.
// Pushes `node` on entry; if neither `node` nor any child reaches `target`,
// pops `node` on exit ("backtracks") and returns false.
bool findPathToLabel(const NaryNode* node, const std::string& target,
                     std::vector<const NaryNode*>& path) {
    if (!node) return false;
    path.push_back(node);
    if (node->label == target) return true;

    for (const auto& ch : node->children) {
        if (findPathToLabel(ch.get(), target, path)) {
            return true;
        }
    }
    path.pop_back(); // Backtrack
    return false;
}

// [HARD-2] Lowest Common Ancestor (LCA) of two labels in an N-ary tree:
// Strategy:
//   1. Find root->A path and root->B path.
//   2. Walk both paths simultaneously from index 0 while `pathA[i] == pathB[i]`.
//   3. The last matching node is the LCA!
// Complexity: O(N) time, O(H) space.
const NaryNode* findLCA(const NaryNode* root, const std::string& a,
                        const std::string& b) {
    std::vector<const NaryNode*> pathA;
    std::vector<const NaryNode*> pathB;
    if (!findPathToLabel(root, a, pathA) || !findPathToLabel(root, b, pathB)) {
        return nullptr;
    }
    const NaryNode* lca = nullptr;
    const size_t limit = std::min(pathA.size(), pathB.size());
    for (size_t i = 0; i < limit; ++i) {
        if (pathA[i] == pathB[i]) {
            lca = pathA[i];
        } else {
            break;
        }
    }
    return lca;
}

// [HARD-3] Preorder + Child-Count Serialization & Deserialization:
// Format per node: `<label> <weight> <numChildren>` followed by its children.
// Storing `<numChildren>` makes an N-ary tree uniquely reconstructible without
// sentinel markers! (Assumes labels contain no whitespace.)
void serializeHelper(const NaryNode* node, std::ostringstream& oss) {
    if (!node) return;
    oss << node->label << ' ' << node->weight << ' '
        << node->children.size() << ' ';
    for (const auto& ch : node->children) {
        serializeHelper(ch.get(), oss);
    }
}

std::string serializeTree(const NaryNode* root) {
    if (!root) return "";
    std::ostringstream oss;
    serializeHelper(root, oss);
    return oss.str();
}

std::unique_ptr<NaryNode> deserializeHelper(std::istringstream& iss) {
    std::string label;
    int weight = 0;
    size_t childCount = 0;
    if (!(iss >> label >> weight >> childCount)) {
        return nullptr;
    }
    auto node = std::make_unique<NaryNode>(label, weight);
    node->children.reserve(childCount);
    for (size_t i = 0; i < childCount; ++i) {
        if (auto child = deserializeHelper(iss)) {
            node->children.push_back(std::move(child));
        }
    }
    return node;
}

std::unique_ptr<NaryNode> deserializeTree(const std::string& data) {
    if (data.empty()) return nullptr;
    std::istringstream iss(data);
    return deserializeHelper(iss);
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================
// Sample Tree:
//          Catalog (w=1)
//         /       \ .
//    Books (w=2)  Tech (w=3)
//                  /    \ .
//             C++ (w=5)  Systems (w=4)

std::unique_ptr<NaryNode> buildSampleTree() {
    auto root = std::make_unique<NaryNode>("Catalog", 1);
    root->addChild("Books", 2);
    auto* tech = root->addChild("Tech", 3);
    tech->addChild("C++", 5);
    tech->addChild("Systems", 4);
    return root;
}

void runTracedExamples() {
    auto root = buildSampleTree();

    std::cout << "=== Phase 6A: Traced Preorder vs Postorder ===\n";
    // Preorder:  Catalog -> Books -> Tech -> C++ -> Systems
    // Postorder: Books -> C++ -> Systems -> Tech -> Catalog
    std::vector<std::string> pre;
    std::vector<std::string> post;
    preorderDfs(root.get(), pre);
    postorderDfs(root.get(), post);
    std::cout << "  Preorder : ";
    for (const auto& s : pre) std::cout << s << " ";
    std::cout << "\n  Postorder: ";
    for (const auto& s : post) std::cout << s << " ";
    std::cout << "\n";

    std::cout << "\n=== Phase 6B: Traced BFS Level-Order ===\n";
    // Level 0: ["Catalog"]        (q.size() == 1)
    // Level 1: ["Books", "Tech"]  (q.size() == 2)
    // Level 2: ["C++", "Systems"] (q.size() == 2)
    auto levels = levelOrderBfs(root.get());
    for (size_t d = 0; d < levels.size(); ++d) {
        std::cout << "  Depth " << d << ": ";
        for (const auto& lbl : levels[d]) std::cout << lbl << " ";
        std::cout << "\n";
    }

    std::cout << "\n=== Phase 6C: Traced Serialization ===\n";
    // Token stream: "Catalog 1 2 Books 2 0 Tech 3 2 C++ 5 0 Systems 4 0 "
    std::string encoded = serializeTree(root.get());
    std::cout << "  Encoded: " << encoded << "\n";
}

void runSelfTests() {
    auto root = buildSampleTree();

    // Phase 2 tests: Preorder, Postorder, Iterative Preorder
    std::vector<std::string> pre;
    preorderDfs(root.get(), pre);
    assert((pre == std::vector<std::string>{"Catalog", "Books", "Tech", "C++", "Systems"}));
    assert(preorderIterative(root.get()) == pre);

    std::vector<std::string> post;
    postorderDfs(root.get(), post);
    assert((post == std::vector<std::string>{"Books", "C++", "Systems", "Tech", "Catalog"}));

    // Phase 3 tests: BFS, Zigzag, Max Width
    auto levels = levelOrderBfs(root.get());
    assert(levels.size() == 3);
    assert((levels[1] == std::vector<std::string>{"Books", "Tech"}));
    assert((levels[2] == std::vector<std::string>{"C++", "Systems"}));

    auto zig = zigzagLevelOrder(root.get());
    assert((zig[1] == std::vector<std::string>{"Tech", "Books"}));
    assert((zig[2] == std::vector<std::string>{"C++", "Systems"}));
    assert(maxTreeWidth(root.get()) == 2);

    // Phase 4 tests: Height, Node/Leaf Counts, Subtree Weight
    assert(treeHeight(root.get()) == 3);
    assert(countNodes(root.get()) == 5);
    assert(countLeaves(root.get()) == 3); // Books, C++, Systems
    assert(subtreeWeightOf(root.get(), "Tech") == 12);    // 3 + 5 + 4
    assert(subtreeWeightOf(root.get(), "Catalog") == 15); // 1 + 2 + 12
    assert(subtreeWeightOf(root.get(), "Missing") == -1);

    // Phase 5 tests: Path, LCA, Serialize/Deserialize round-trip
    std::vector<const NaryNode*> path;
    assert(findPathToLabel(root.get(), "Systems", path));
    assert(path.size() == 3 && path[0]->label == "Catalog" &&
           path[1]->label == "Tech" && path[2]->label == "Systems");

    const NaryNode* lca1 = findLCA(root.get(), "C++", "Systems");
    assert(lca1 != nullptr && lca1->label == "Tech");
    const NaryNode* lca2 = findLCA(root.get(), "Books", "Systems");
    assert(lca2 != nullptr && lca2->label == "Catalog");
    assert(findLCA(root.get(), "Books", "Missing") == nullptr);

    std::string encoded = serializeTree(root.get());
    auto rebuilt = deserializeTree(encoded);
    assert(rebuilt != nullptr);
    assert(serializeTree(rebuilt.get()) == encoded);

    std::cout << "\n[PASS] All A07 N-ary tree assertions passed!\n";
}

int main() {
    std::cout << "=== A07: N-ary Trees, DFS, BFS & Serialization (2 Levels) ===\n";
    runTracedExamples();
    runSelfTests();
    return 0;
}
