// C2. Stack - Balanced Action/Modal Validator
// CerebraCare Context: Validate nested UI/game state tokens ()[]{} using std::stack<char>.
// Concepts: Bracket matching with std::stack
// Target Complexity: O(N) time, O(N) space

#include <iostream>
#include <stack>
#include <string>

bool isBalanced(const std::string& s) {
    std::stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') st.push(c);
        else {
            if (st.empty()) return false;
            char t = st.top();
            if ((c == ')' && t != '(') || (c == ']' && t != '[') || (c == '}' && t != '{'))
                return false;
            st.pop();
        }
    }
    return st.empty();
}

int main() {
    std::cout << "{[()]} -> " << isBalanced("{[()]}") << "\n";
    std::cout << "{[(])} -> " << isBalanced("{[(])}") << "\n";
    return 0;
}
