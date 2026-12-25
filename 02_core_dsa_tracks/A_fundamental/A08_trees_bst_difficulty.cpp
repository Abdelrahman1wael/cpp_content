// A8. Trees - BST Search by Difficulty
// CerebraCare Context: Insert exercises into a Binary Search Tree keyed by difficulty and search for a level.
// Concepts: BST invariant, recursive insert/search
// Target Complexity: O(H) time

#include <iostream>
#include <string>

struct BSTNode {
    int difficulty;
    std::string title;
    BSTNode* left = nullptr;
    BSTNode* right = nullptr;
};

BSTNode* insert(BSTNode* root, int diff, const std::string& title) {
    if (!root) return new BSTNode{diff, title};
    if (diff < root->difficulty) root->left = insert(root->left, diff, title);
    else if (diff > root->difficulty) root->right = insert(root->right, diff, title);
    return root;
}

const BSTNode* search(const BSTNode* root, int diff) {
    if (!root || root->difficulty == diff) return root;
    return diff < root->difficulty ? search(root->left, diff) : search(root->right, diff);
}

void freeTree(BSTNode* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    BSTNode* root = nullptr;
    root = insert(root, 5, "Connect4");
    root = insert(root, 2, "ColorMatch");
    root = insert(root, 8, "MazeHard");
    const BSTNode* found = search(root, 2);
    std::cout << "Found level 2: " << (found ? found->title : "None") << "\n";
    freeTree(root);
    return 0;
}
