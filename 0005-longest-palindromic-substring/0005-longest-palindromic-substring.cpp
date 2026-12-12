class Solution {
public:
    string longestPalindrome(string s) {
        if (s.empty()) return "";

        int bestStart = 0;
        int bestLen = 1;
        int n = static_cast<int>(s.size());

        auto expand = [&](int left, int right) {
            while (left >= 0 && right < n && s[left] == s[right]) {
                int currLen = right - left + 1;
                if (currLen > bestLen) {
                    bestStart = left;
                    bestLen = currLen;
                }
                left--;
                right++;
            }
        };

        for (int i = 0; i < n; i++) {
            expand(i, i);     // Odd-length palindromes (single center)
            expand(i, i + 1); // Even-length palindromes (center between i and i + 1)
        }

        return s.substr(bestStart, bestLen);
    }
};