class Solution {
public:
    int coinChange(vector<int>& c, int amt) {
        vector<int> dp(amt + 1, amt + 1);
        dp[0] = 0;
        for (int a = 1; a <= amt; a++)
            for (int x : c)
                if (x <= a) dp[a] = min(dp[a], dp[a - x] + 1);
        return dp[amt] > amt ? -1 : dp[amt];
    }
};