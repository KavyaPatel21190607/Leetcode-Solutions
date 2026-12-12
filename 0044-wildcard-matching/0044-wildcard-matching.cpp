class Solution {
public:
    bool isMatch(const string& s, const string& p) {
        const int m = static_cast<int>(s.size());
        const int n = static_cast<int>(p.size());

        int i = 0;        // Index in s
        int j = 0;        // Index in p
        int starIdx = -1; // Index of most recent '*' in p
        int matchIdx = 0; // Index in s that '*' has matched up to

        while (i < m) {
            if (j < n && (p[j] == '?' || p[j] == s[i])) {
                ++i;
                ++j;
            } else if (j < n && p[j] == '*') {
                starIdx = j;
                matchIdx = i;
                ++j; // First try matching empty sequence ("") with '*'
            } else if (starIdx != -1) {
                // Mismatch after seeing '*': expand '*' by one more char from s
                j = starIdx + 1;
                ++matchIdx;
                i = matchIdx;
            } else {
                return false;
            }
        }

        // Any remaining characters in p must be '*' to match empty suffix of s
        while (j < n && p[j] == '*') {
            ++j;
        }

        return j == n;
    }
};