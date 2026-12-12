class Solution {
private:
    void expandAroundCenter(const string& s, int left, int right, vector<int>& cuts) const {
        const int n = static_cast<int>(s.size());
        while (left >= 0 && right < n && s[left] == s[right]) {
            if (left == 0) {
                cuts[right] = 0;
            } else {
                cuts[right] = min(cuts[right], cuts[left - 1] + 1);
            }
            --left;
            ++right;
        }
    }

public:
    int minCut(string s) {
        const int n = static_cast<int>(s.size());
        if (n <= 1) {
            return 0;
        }

        // cuts[i] = minimum cuts needed to palindrome-partition prefix s[0 .. i]
        // Worst case: cut after every character -> at most i cuts for prefix of length i + 1
        vector<int> cuts(n);
        for (int i = 0; i < n; ++i) {
            cuts[i] = i;
        }

        for (int i = 0; i < n; ++i) {
            // Odd-length palindromes centered at i
            expandAroundCenter(s, i, i, cuts);
            // Even-length palindromes centered between i and i + 1
            expandAroundCenter(s, i, i + 1, cuts);
        }

        return cuts[n - 1];
    }
};