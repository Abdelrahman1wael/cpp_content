// A7. Trees - Activity Category Hierarchy
// CerebraCare Context: Represent rehab categories as a general tree and traverse with DFS and BFS.
// Concepts: N-ary tree, DFS recursion, BFS queue
// Target Complexity: O(V) time, O(V) space

#include <iostream>
#include <vector>
#include <queue>
#include <string>

struct CategoryNode {
    std::string name;
    std::vector<CategoryNode*> children;
};

void dfs(const CategoryNode* node, int depth = 0) {
    if (!node) return;
    std::cout << std::string(depth * 2, ' ') << node->name << "\n";
    for (const auto* child : node->children) dfs(child, depth + 1);
}

void bfs(const CategoryNode* root) {
    if (!root) return;
    std::queue<const CategoryNode*> q;
    q.push(root);
    std::cout << "BFS: ";
    while (!q.empty()) {
        const auto* cur = q.front();
        q.pop();
        std::cout << cur->name << " | ";
        for (const auto* c : cur->children) q.push(c);
    }
    std::cout << "\n";
}

int main() {
    CategoryNode mem{"Memory", {}}, maze{"Maze", {}};
    CategoryNode cog{"Cognitive", {&mem, &maze}};
    CategoryNode root{"CerebraCare", {&cog}};
    dfs(&root);
    bfs(&root);
    return 0;
}
