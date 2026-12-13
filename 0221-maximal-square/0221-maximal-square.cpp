class Solution {
public:
    int maximalSquare(vector<vector<char>>& m) {
        int R = m.size(), C = m[0].size(), best = 0;
        vector<vector<int>> dp(R + 1, vector<int>(C + 1, 0));
        for (int i = 1; i <= R; i++)
            for (int j = 1; j <= C; j++)
                if (m[i - 1][j - 1] == '1') {
                    dp[i][j] = 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
                    best = max(best, dp[i][j]);
                }
        return best * best;
    }
};