class Solution {
public:
    bool isMatch(const string& s, const string& p) {
        const int m = static_cast<int>(s.size());
        const int n = static_cast<int>(p.size());

        vector<uint8_t> dp(n + 1, 0);
        dp[0] = 1;

        for (int j = 2; j <= n; j += 2) {
            if (p[j - 1] == '*' && dp[j - 2]) {
                dp[j] = 1;
            }
        }

        for (int i = 1; i <= m; ++i) {
            const char sc = s[i - 1];
            uint8_t diag = dp[0]; // Holds dp[i - 1][j - 1]
            dp[0] = 0;           // Non-empty s[0..i-1] cannot match empty pattern ""

            for (int j = 1; j <= n; ++j) {
                const uint8_t above = dp[j]; // Holds dp[i - 1][j]
                const char pc = p[j - 1];
                uint8_t cur = 0;

                if (pc == '*') {
                    const char prev = p[j - 2];
                    cur = dp[j - 2] || ((prev == '.' || prev == sc) && above);
                } else if (pc == '.' || pc == sc) {
                    cur = diag;
                }

                dp[j] = cur;
                diag = above;
            }
        }

        return dp[n] != 0;
    }
};