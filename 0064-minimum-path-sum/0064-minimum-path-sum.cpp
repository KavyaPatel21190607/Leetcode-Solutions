class Solution {
public:
    int minPathSum(vector<vector<int>>& g) {
        int m = g.size(), n = g[0].size();
        vector<int> dp(n, INT_MAX);
        dp[0] = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                if (j > 0) dp[j] = min(dp[j], dp[j - 1]);
                dp[j] += g[i][j];
            }
        return dp[n - 1];
    }
};