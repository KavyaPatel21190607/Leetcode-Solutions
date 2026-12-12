class Solution {
public:
    string minWindow(const string& s, const string& t) {
        const int m = static_cast<int>(s.size());
        const int n = static_cast<int>(t.size());
        if (m < n || n == 0) {
            return "";
        }

        int need[128]{};
        for (unsigned char c : t) {
            ++need[c];
        }

        int missing = n;   // Total remaining characters needed from t (including duplicates)
        int left = 0;
        int bestLen = INT_MAX;
        int bestStart = 0;

        for (int right = 0; right < m; ++right) {
            unsigned char rc = static_cast<unsigned char>(s[right]);
            if (need[rc] > 0) {
                --missing;
            }
            --need[rc];

            while (missing == 0) {
                int curLen = right - left + 1;
                if (curLen < bestLen) {
                    bestLen = curLen;
                    bestStart = left;
                }

                unsigned char lc = static_cast<unsigned char>(s[left]);
                ++need[lc];
                // If need[lc] becomes > 0, window no longer covers all copies of lc
                if (need[lc] > 0) {
                    ++missing;
                }
                ++left;
            }
        }

        return (bestLen == INT_MAX) ? "" : s.substr(bestStart, bestLen);
    }
};