// I08. Binary Search Tree (BST) - Ordered Motor Score Index
// CerebraCare Context: Index patient motor-assessment scores in a BST for
//   ordered clinical reporting (inorder), min/max score lookup, and node deletion.
// Concepts: BST insertion, inorder traversal, search, min/max, 3-case delete
// Target Complexity: O(H) insert/search/delete (O(log N) balanced, O(N) skewed)

#include <iostream>

struct BstNode {
    int motorScore;
    BstNode* left = nullptr;
    BstNode* right = nullptr;
    explicit BstNode(int score) : motorScore(score) {}
};

class MotorScoreBST {
private:
    BstNode* root = nullptr;

    BstNode* insertNode(BstNode* node, int score) {
        if (!node) return new BstNode(score);
        if (score < node->motorScore) node->left = insertNode(node->left, score);
        else if (score > node->motorScore) node->right = insertNode(node->right, score);
        return node;
    }

    bool searchNode(const BstNode* node, int score) const {
        if (!node) return false;
        if (score == node->motorScore) return true;
        return (score < node->motorScore)
                   ? searchNode(node->left, score)
                   : searchNode(node->right, score);
    }

    BstNode* findMinNode(BstNode* node) const {
        while (node && node->left) node = node->left;
        return node;
    }

    BstNode* removeNode(BstNode* node, int score) {
        if (!node) return nullptr;
        if (score < node->motorScore) {
            node->left = removeNode(node->left, score);
        } else if (score > node->motorScore) {
            node->right = removeNode(node->right, score);
        } else {
            if (!node->left) {
                BstNode* r = node->right;
                delete node;
                return r;
            }
            if (!node->right) {
                BstNode* l = node->left;
                delete node;
                return l;
            }
            BstNode* succ = findMinNode(node->right);
            node->motorScore = succ->motorScore;
            node->right = removeNode(node->right, succ->motorScore);
        }
        return node;
    }

    void inorder(const BstNode* node) const {
        if (!node) return;
        inorder(node->left);
        std::cout << node->motorScore << " ";
        inorder(node->right);
    }

    void destroy(BstNode* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    ~MotorScoreBST() { destroy(root); }

    void insert(int score) { root = insertNode(root, score); }
    bool contains(int score) const { return searchNode(root, score); }
    void remove(int score) { root = removeNode(root, score); }

    void printSorted() const {
        std::cout << "Sorted Motor Scores: ";
        inorder(root);
        std::cout << "\n";
    }
};

int main() {
    MotorScoreBST bst;
    for (int s : {78, 65, 90, 72, 84, 95}) bst.insert(s);
    bst.printSorted();

    std::cout << "Contains 72? " << (bst.contains(72) ? "Yes" : "No") << "\n";
    bst.remove(78);
    std::cout << "After removing 78:\n";
    bst.printSorted();
    return 0;
}
