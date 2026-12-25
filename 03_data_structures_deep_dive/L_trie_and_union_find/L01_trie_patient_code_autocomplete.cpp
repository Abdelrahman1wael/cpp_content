// L01. Trie (Prefix Tree) - Therapy Exercise & Protocol Autocomplete
// CerebraCare Context: Provide instant prefix-based autocomplete for Cerebral Palsy
//   therapy protocol codes (e.g., "GAIT-WALK", "GAIT-STAIRS", "GRIP-OT").
// Concepts: TrieNode with fixed/map children, insert, startsWith, DFS collect
// Target Complexity: O(L) insert/search where L = word length

#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>

struct TrieNode {
    std::map<char, std::unique_ptr<TrieNode>> children;
    bool isEnd = false;
};

class ProtocolTrie {
private:
    std::unique_ptr<TrieNode> root = std::make_unique<TrieNode>();

    void collect(const TrieNode* node, std::string& prefix,
                 std::vector<std::string>& out) const {
        if (node->isEnd) out.push_back(prefix);
        for (const auto& [ch, child] : node->children) {
            prefix.push_back(ch);
            collect(child.get(), prefix, out);
            prefix.pop_back();
        }
    }

public:
    void insert(const std::string& word) {
        TrieNode* cur = root.get();
        for (char c : word) {
            if (!cur->children[c]) cur->children[c] = std::make_unique<TrieNode>();
            cur = cur->children[c].get();
        }
        cur->isEnd = true;
    }

    std::vector<std::string> autocomplete(const std::string& prefix) const {
        const TrieNode* cur = root.get();
        for (char c : prefix) {
            auto it = cur->children.find(c);
            if (it == cur->children.end()) return {};
            cur = it->second.get();
        }
        std::vector<std::string> results;
        std::string buf = prefix;
        collect(cur, buf, results);
        return results;
    }
};

int main() {
    ProtocolTrie trie;
    for (const auto& p : {"GAIT-WALK", "GAIT-STAIRS", "GAIT-BALANCE", "GRIP-OT"}) {
        trie.insert(p);
    }
    std::cout << "Autocomplete 'GAIT-':\n";
    for (const auto& match : trie.autocomplete("GAIT-")) {
        std::cout << "  - " << match << "\n";
    }
    return 0;
}
