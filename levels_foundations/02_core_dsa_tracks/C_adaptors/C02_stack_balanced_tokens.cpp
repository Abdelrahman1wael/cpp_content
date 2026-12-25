// ============================================================================
// C02. std::stack — Token Validation, Parsing, Decoding & Shunting-Yard
// ============================================================================
// Track: Level 1 Foundations -> 02 Core DSA Tracks -> C Adaptors
// Standard: C++17 (<algorithm>, <cassert>, <cctype>, <cstddef>, <iostream>, <stack>, <string>, <utility>, <vector>)
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | GENERIC C++17 LEARNING GUIDE
//
//   LEVEL 1 — Bracket Validation, Expected-Closer Trick & Minimum Repairs
//     Phase 1: Classic Validator, Expected-Closer Push & Error Diagnostics
//     Phase 2: Minimum Insertions & Minimum Removals to Make Valid (O(N))
//
//   LEVEL 2 — Longest Valid Run, Nested Decoding & Expression Parsing
//     Phase 3: Longest Valid Parentheses (Sentinel-Seeded Index Stack, O(N))
//     Phase 4: Nested Repeat Decoder (`3[a2[c]]` -> `"accaccacc"`)
//     Phase 5: Shunting-Yard Infix-to-Postfix & Infix Evaluator
//     Phase 6: Step-by-Step Comment Traces & <cassert> Self-Test Suite
//
// TARGET COMPLEXITY:
//   - All validators, repairs, decoders & Shunting-Yard : O(N) time, O(N) space
// ============================================================================

#include <algorithm>
#include <cassert>
#include <cctype>
#include <cstddef>
#include <iostream>
#include <stack>
#include <string>
#include <utility>
#include <vector>

// ============================================================================
// LEVEL 1 — PHASE 1: VALIDATION, EXPECTED-CLOSER TRICK & DIAGNOSTICS
// ============================================================================

// [SIMPLE-1] Classic balanced bracket validator using "push expected closer":
// When seeing `(`, `[`, or `{`, push the matching `)`, `]`, or `}` onto `st`.
// Then any closing bracket only needs `st.top() == ch`! Non-bracket chars
// inside expressions (like `"(a + b)"`) are safely skipped.
bool isBalanced(const std::string& s) {
    std::stack<char> expected;
    for (char ch : s) {
        if (ch == '(') expected.push(')');
        else if (ch == '[') expected.push(']');
        else if (ch == '{') expected.push('}');
        else if (ch == ')' || ch == ']' || ch == '}') {
            if (expected.empty() || expected.top() != ch) return false;
            expected.pop();
        }
    }
    return expected.empty();
}

// [SIMPLE-2] Diagnostic validator returning `{true, -1}` if valid, or
// `{false, errorIndex}` pointing to the first mismatched closer or the
// earliest unclosed opener!
std::pair<bool, int> validateWithErrorIndex(const std::string& s) {
    std::stack<std::pair<char, int>> st; // (expected closer, opener index)
    for (size_t i = 0; i < s.size(); ++i) {
        char ch = s[i];
        if (ch == '(') st.emplace(')', static_cast<int>(i));
        else if (ch == '[') st.emplace(']', static_cast<int>(i));
        else if (ch == '{') st.emplace('}', static_cast<int>(i));
        else if (ch == ')' || ch == ']' || ch == '}') {
            if (st.empty() || st.top().first != ch) {
                return {false, static_cast<int>(i)};
            }
            st.pop();
        }
    }
    if (!st.empty()) {
        // Walk to bottom of stack to report the earliest unclosed opener
        int earliest = st.top().second;
        while (!st.empty()) {
            earliest = st.top().second;
            st.pop();
        }
        return {false, earliest};
    }
    return {true, -1};
}

// ============================================================================
// LEVEL 1 — PHASE 2: MINIMUM INSERTIONS & MINIMUM REMOVALS (MEDIUM)
// ============================================================================

// [MEDIUM-1] Minimum parentheses to add to make `s` valid (O(N) time, O(1) space):
//   - `open` tracks unmatched `'('` count.
//   - Each `')'` either cancels one `'('` (`--open`) or needs an inserted `'('` (`++adds`).
//   - At the end, every remaining unmatched `'('` needs a `')'` (`adds + open`).
int minAddToMakeValid(const std::string& s) {
    int open = 0;
    int adds = 0;
    for (char ch : s) {
        if (ch == '(') {
            ++open;
        } else if (ch == ')') {
            if (open > 0) --open;
            else ++adds;
        }
    }
    return adds + open;
}

// [MEDIUM-2] Minimum Remove to Make Valid Parentheses (LeetCode 1249):
// Uses `std::stack<size_t>` storing indices of unmatched `'('`.
// Any unmatched `')'` is marked in `drop[i] = true` immediately; after the scan,
// any remaining indices in `openIdx` are also marked `drop[idx] = true`.
std::string minRemoveToMakeValid(const std::string& s) {
    std::vector<bool> drop(s.size(), false);
    std::stack<size_t> openIdx;

    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '(') {
            openIdx.push(i);
        } else if (s[i] == ')') {
            if (!openIdx.empty()) openIdx.pop();
            else drop[i] = true;
        }
    }
    while (!openIdx.empty()) {
        drop[openIdx.top()] = true;
        openIdx.pop();
    }

    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (!drop[i]) out.push_back(s[i]);
    }
    return out;
}

// ============================================================================
// LEVEL 2 — PHASE 3: LONGEST VALID PARENTHESES SUBSTRING (HARD)
// ============================================================================
// Classic Index-Stack Technique (LeetCode 32) in O(N) time, O(N) space:
// Seed the stack with `-1` as the "last unmatched boundary" index!
//   - On `'('`: push `i`.
//   - On `')'`: `pop()` the matching `'('` (or previous boundary).
//       * If stack becomes EMPTY, this `')'` had no opener — push `i` as the
//         new unmatched boundary!
//       * Otherwise, `i - st.top()` is the exact length of the valid substring
//         ending at `i`!

int longestValidParentheses(const std::string& s) {
    std::stack<int> st;
    st.push(-1);
    int best = 0;

    for (int i = 0; i < static_cast<int>(s.size()); ++i) {
        if (s[i] == '(') {
            st.push(i);
        } else {
            st.pop();
            if (st.empty()) {
                st.push(i); // New boundary after unmatched ')'
            } else {
                best = std::max(best, i - st.top());
            }
        }
    }
    return best;
}

// ============================================================================
// LEVEL 2 — PHASE 4: NESTED REPEAT DECODER (DUAL STACK)
// ============================================================================
// Decodes expressions like `"3[a2[c]]"` -> `"accaccacc"`:
//   - Digit: accumulate multi-digit repeat count `k`.
//   - `'['`: push `k` onto `counts` and current `curr` string onto `strs`; reset both.
//   - `']'`: pop `repeat = counts.top()` and `prefix = strs.top()`; set
//            `curr = prefix + repeat_times(curr, repeat)`.
//   - Letter: append to `curr`.

std::string decodeNestedString(const std::string& s) {
    std::stack<int> counts;
    std::stack<std::string> strs;
    std::string curr;
    int k = 0;

    for (char ch : s) {
        if (std::isdigit(static_cast<unsigned char>(ch))) {
            k = k * 10 + (ch - '0');
        } else if (ch == '[') {
            counts.push(k);
            strs.push(std::move(curr));
            k = 0;
            curr.clear();
        } else if (ch == ']') {
            int rep = counts.top();
            counts.pop();
            std::string expanded = std::move(strs.top());
            strs.pop();
            expanded.reserve(expanded.size() + curr.size() * static_cast<size_t>(rep));
            for (int r = 0; r < rep; ++r) {
                expanded += curr;
            }
            curr = std::move(expanded);
        } else {
            curr.push_back(ch);
        }
    }
    return curr;
}

// ============================================================================
// LEVEL 2 — PHASE 5: SHUNTING-YARD INFIX-TO-POSTFIX & EVALUATOR (HARD)
// ============================================================================
// Dijkstra's Shunting-Yard Algorithm converts infix like `"(2 + 3) * 4"` into
// postfix tokens `["2", "3", "+", "4", "*"]` in O(N) time:
//   - Number -> emit directly to output.
//   - `'('`  -> push onto operator stack.
//   - `')'`  -> pop operators to output until `'('` is reached (and discard `'('`).
//   - Operator `op` -> while `ops.top()` has `>= precedence(op)`, pop to output;
//                      then push `op`.

int opPrecedence(char op) {
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

std::vector<std::string> infixToPostfix(const std::string& expr) {
    std::vector<std::string> out;
    std::stack<char> ops;

    for (size_t i = 0; i < expr.size();) {
        char ch = expr[i];
        if (std::isspace(static_cast<unsigned char>(ch))) {
            ++i;
            continue;
        }
        if (std::isdigit(static_cast<unsigned char>(ch))) {
            std::string num;
            while (i < expr.size() && std::isdigit(static_cast<unsigned char>(expr[i]))) {
                num.push_back(expr[i++]);
            }
            out.push_back(std::move(num));
            continue;
        }
        if (ch == '(') {
            ops.push(ch);
        } else if (ch == ')') {
            while (!ops.empty() && ops.top() != '(') {
                out.emplace_back(1, ops.top());
                ops.pop();
            }
            assert(!ops.empty() && ops.top() == '(');
            ops.pop();
        } else if (opPrecedence(ch) > 0) {
            while (!ops.empty() && ops.top() != '(' &&
                   opPrecedence(ops.top()) >= opPrecedence(ch)) {
                out.emplace_back(1, ops.top());
                ops.pop();
            }
            ops.push(ch);
        }
        ++i;
    }

    while (!ops.empty()) {
        assert(ops.top() != '(');
        out.emplace_back(1, ops.top());
        ops.pop();
    }
    return out;
}

int evaluateInfix(const std::string& expr) {
    auto rpn = infixToPostfix(expr);
    std::stack<int> vals;
    for (const auto& tok : rpn) {
        if (tok.size() == 1 && opPrecedence(tok[0]) > 0) {
            int rhs = vals.top(); vals.pop();
            int lhs = vals.top(); vals.pop();
            if (tok[0] == '+') vals.push(lhs + rhs);
            else if (tok[0] == '-') vals.push(lhs - rhs);
            else if (tok[0] == '*') vals.push(lhs * rhs);
            else {
                assert(rhs != 0);
                vals.push(lhs / rhs);
            }
        } else {
            vals.push(std::stoi(tok));
        }
    }
    assert(vals.size() == 1);
    return vals.top();
}

// ============================================================================
// LEVEL 2 — PHASE 6: STEP-BY-STEP TRACED WALKTHROUGHS & SELF-TESTS
// ============================================================================

void runTracedExamples() {
    std::cout << "\n=== Phase 6A: Traced `longestValidParentheses` ===\n";
    // Input: ")()())"
    //   Init: st = [-1]
    //   i=0 ')': pop -1 -> empty! push 0 -> st=[0]
    //   i=1 '(': push 1 -> st=[0, 1]
    //   i=2 ')': pop 1  -> st=[0], len = 2 - 0 = 2 (best=2)
    //   i=3 '(': push 3 -> st=[0, 3]
    //   i=4 ')': pop 3  -> st=[0], len = 4 - 0 = 4 (best=4)
    //   i=5 ')': pop 0  -> empty! push 5 -> st=[5]
    // Result: 4!
    std::cout << "  longestValidParentheses(\")()())\") = "
              << longestValidParentheses(")()())") << "\n";

    std::cout << "\n=== Phase 6B: Traced `decodeNestedString` ===\n";
    // Input: "3[a2[c]]"
    //   '3','[' -> counts=[3], strs=[""], curr=""
    //   'a'     -> curr="a"
    //   '2','[' -> counts=[3, 2], strs=["", "a"], curr=""
    //   'c'     -> curr="c"
    //   ']'     -> pop 2 & "a" -> curr = "a" + "cc" = "acc"
    //   ']'     -> pop 3 & ""  -> curr = "" + "accaccacc" = "accaccacc"
    std::cout << "  decodeNestedString(\"3[a2[c]]\") = "
              << decodeNestedString("3[a2[c]]") << "\n";

    std::cout << "\n=== Phase 6C: Traced Shunting-Yard ===\n";
    // "(2 + 3) * 4 - 5" -> postfix: 2 3 + 4 * 5 - -> 15
    auto rpn = infixToPostfix("(2 + 3) * 4 - 5");
    std::cout << "  Postfix: ";
    for (const auto& t : rpn) std::cout << t << " ";
    std::cout << "=> " << evaluateInfix("(2 + 3) * 4 - 5") << "\n";
}

void runSelfTests() {
    // Phase 1 tests
    assert(isBalanced("{[()]}"));
    assert(isBalanced("if (a[0] == '{') { ok(); }"));
    assert(!isBalanced("{[(])}"));
    assert(!isBalanced("((("));
    assert((validateWithErrorIndex("([)]") == std::pair<bool, int>{false, 2}));
    assert((validateWithErrorIndex("a(b") == std::pair<bool, int>{false, 1}));

    // Phase 2 tests
    assert(minAddToMakeValid("())") == 1);
    assert(minAddToMakeValid("(((") == 3);
    assert(minRemoveToMakeValid("a)b(c)d") == "ab(c)d");
    assert(minRemoveToMakeValid("))((") == "");

    // Phase 3 tests
    assert(longestValidParentheses(")()())") == 4);
    assert(longestValidParentheses("(()") == 2);
    assert(longestValidParentheses("") == 0);

    // Phase 4 tests
    assert(decodeNestedString("3[a2[c]]") == "accaccacc");
    assert(decodeNestedString("2[abc]3[cd]ef") == "abcabccdcdcdef");

    // Phase 5 tests
    assert(evaluateInfix("(2 + 3) * 4 - 5") == 15);
    assert(evaluateInfix("10 + 2 * 6") == 22);
    assert(evaluateInfix("100 * ( 2 + 12 ) / 14") == 100);

    std::cout << "\n[PASS] All C02 token & parsing assertions passed!\n";
}

int main() {
    runTracedExamples();
    runSelfTests();
    return 0;
}
