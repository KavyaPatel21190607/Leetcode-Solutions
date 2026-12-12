class Solution {
public:
    int maxProfit(const vector<int>& prices) {
        const int n = static_cast<int>(prices.size());
        if (n <= 1) {
            return 0;
        }

        long long t1Cost = prices[0];
        long long t1Profit = 0;
        long long t2Cost = prices[0];
        long long t2Profit = 0;

        for (int i = 1; i < n; ++i) {
            const long long p = prices[i];

            t1Cost = min(t1Cost, p);
            t1Profit = max(t1Profit, p - t1Cost);
            t2Cost = min(t2Cost, p - t1Profit);
            t2Profit = max(t2Profit, p - t2Cost);
        }

        return static_cast<int>(t2Profit);
    }
};