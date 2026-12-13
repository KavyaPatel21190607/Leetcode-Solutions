class Solution {
public:
    int minimumTotal(vector<vector<int>>& t) {
        vector<int> dp(t.back());
        for (int i = (int)t.size() - 2; i >= 0; i--)
            for (int j = 0; j <= i; j++)
                dp[j] = t[i][j] + min(dp[j], dp[j + 1]);
        return dp[0];
    }
};