// C3. Stack - Module Back Navigation
// CerebraCare Context: Simulate navigating CerebraCare screens with visit() and goBack().
// Concepts: Navigation stack, root guard
// Target Complexity: O(1) per navigation

#include <iostream>
#include <stack>
#include <string>

int main() {
    std::stack<std::string> nav;
    nav.push("Dashboard");
    nav.push("PatientProfile");
    nav.push("MazeGame");
    std::cout << "Current: " << nav.top() << "\n";
    if (nav.size() > 1) nav.pop();
    std::cout << "After Back: " << nav.top() << "\n";
    return 0;
}
