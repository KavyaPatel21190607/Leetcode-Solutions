class Solution {
public:
    int maxProfit(int k, vector<int>& p) {
        int n = p.size();
        if (n < 2 || k == 0) return 0;
        if (k >= n / 2) {
            int r = 0;
            for (int i = 1; i < n; i++) r += max(0, p[i] - p[i - 1]);
            return r;
        }
        vector<int> b(k + 1, INT_MIN), s(k + 1, 0);
        for (int x : p)
            for (int j = 1; j <= k; j++) {
                b[j] = max(b[j], s[j - 1] - x);
                s[j] = max(s[j], b[j] + x);
            }
        return s[k];
    }
};