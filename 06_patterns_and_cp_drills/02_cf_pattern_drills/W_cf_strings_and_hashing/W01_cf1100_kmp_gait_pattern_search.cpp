// W01. [CF ~1100] KMP Pattern Search - Abnormal Gait-Phase Motif Detection
// CerebraCare Problem: Given a long recorded gait-phase string (e.g., "HFMTFMT...")
//   and a target abnormal motif (e.g., "FMT" equinus pattern), find all start indices.
// Approach: Knuth-Morris-Pratt (LPS prefix-function) in linear time.
// Complexity: O(N + M) time, O(M) space.

#include <iostream>
#include <string>
#include <vector>

std::vector<int> kmpSearch(const std::string& text, const std::string& pat) {
    std::vector<int> lps(pat.size(), 0);
    for (size_t i = 1, len = 0; i < pat.size();) {
        if (pat[i] == pat[len]) {
            lps[i++] = static_cast<int>(++len);
        } else if (len > 0) {
            len = lps[len - 1];
        } else {
            lps[i++] = 0;
        }
    }

    std::vector<int> matches;
    for (size_t i = 0, j = 0; i < text.size();) {
        if (text[i] == pat[j]) {
            ++i;
            ++j;
        }
        if (j == pat.size()) {
            matches.push_back(static_cast<int>(i - j));
            j = lps[j - 1];
        } else if (i < text.size() && text[i] != pat[j]) {
            if (j > 0) j = lps[j - 1];
            else ++i;
        }
    }
    return matches;
}

int main() {
    std::string gaitStream = "HFMTHFMTFMT";
    auto hits = kmpSearch(gaitStream, "FMT");
    std::cout << "Equinus motif 'FMT' at indices: ";
    for (int idx : hits) std::cout << idx << " ";
    std::cout << "\n";
    return 0;
}
