class Solution {
public:
    bool isInterleave(string a, string b, string c) {
        int m = a.size(), n = b.size();
        if (m + n != (int)c.size()) return false;
        vector<bool> dp(n + 1, false);
        dp[0] = true;
        for (int i = 0; i <= m; i++)
            for (int j = 0; j <= n; j++) {
                if (i == 0 && j == 0) continue;
                bool ok = false;
                if (i > 0 && a[i - 1] == c[i + j - 1] && dp[j]) ok = true;
                if (j > 0 && b[j - 1] == c[i + j - 1] && dp[j - 1]) ok = true;
                dp[j] = ok;
            }
        return dp[n];
    }
};