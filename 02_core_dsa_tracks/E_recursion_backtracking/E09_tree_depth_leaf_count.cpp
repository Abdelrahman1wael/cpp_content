// E9. Recursion - Tree Depth and Leaf Count
// CerebraCare Context: Compute height and number of leaf exercises in a binary activity tree.
// Concepts: Post-order tree recursion
// Target Complexity: O(V) time

#include <iostream>
#include <algorithm>

struct Node {
    int val;
    Node* left = nullptr;
    Node* right = nullptr;
};

int height(const Node* r) {
    if (!r) return 0;
    return 1 + std::max(height(r->left), height(r->right));
}

int countLeaves(const Node* r) {
    if (!r) return 0;
    if (!r->left && !r->right) return 1;
    return countLeaves(r->left) + countLeaves(r->right);
}

int main() {
    Node l1{2}, l2{3}, root{1, &l1, &l2};
    std::cout << "Height: " << height(&root) << ", Leaves: " << countLeaves(&root) << "\n";
    return 0;
}
