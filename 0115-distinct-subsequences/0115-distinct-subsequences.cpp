class Solution {
public:
    int numDistinct(const string& s, const string& t) {
        const int m = static_cast<int>(s.size());
        const int n = static_cast<int>(t.size());
        if (m < n) {
            return 0;
        }

        // dp[j] = number of distinct subsequences of s[0..i-1] matching t[0..j-1]
        // Use unsigned long long internally so intermediate counts cannot overflow 32-bit int
        vector<unsigned long long> dp(n + 1, 0ULL);
        dp[0] = 1ULL;

        for (int i = 1; i <= m; ++i) {
            const char sc = s[i - 1];
            const int upperJ = min(n, i);

            for (int j = upperJ; j >= 1; --j) {
                if (sc == t[j - 1]) {
                    dp[j] += dp[j - 1];
                }
            }
        }

        return static_cast<int>(dp[n]);
    }
};