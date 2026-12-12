class Solution {
public:
    bool isMatch(string s, string p) {
        int m = static_cast<int>(s.size());
        int n = static_cast<int>(p.size());

        // dp[i][j] = whether s[0..i-1] matches p[0..j-1]
        vector<vector<uint8_t>> dp(m + 1, vector<uint8_t>(n + 1, 0));
        dp[0][0] = 1;

        // Empty string s ("") can match patterns like "a*", ".*", "a*b*c*"
        for (int j = 2; j <= n; j += 2) {
            if (p[j - 1] == '*' && dp[0][j - 2]) {
                dp[0][j] = 1;
            }
        }

        for (int i = 1; i <= m; ++i) {
            char sc = s[i - 1];
            for (int j = 1; j <= n; ++j) {
                char pc = p[j - 1];

                if (pc == '*') {
                    // 0 occurrences of p[j - 2]p[j - 1]
                    if (dp[i][j - 2]) {
                        dp[i][j] = 1;
                    }
                    // 1 or more occurrences if s[i - 1] matches p[j - 2]
                    char prev = p[j - 2];
                    if (prev == '.' || prev == sc) {
                        if (dp[i - 1][j]) {
                            dp[i][j] = 1;
                        }
                    }
                } else if (pc == '.' || pc == sc) {
                    dp[i][j] = dp[i - 1][j - 1];
                }
            }
        }

        return dp[m][n] != 0;
    }
};