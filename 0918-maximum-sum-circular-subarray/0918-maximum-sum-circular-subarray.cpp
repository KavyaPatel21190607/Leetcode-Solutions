class Solution {
public:
    int maxSubarraySumCircular(vector<int>& a) {
        int total = 0, curMax = 0, curMin = 0, mx = a[0], mn = a[0];
        for (int x : a) {
            total += x;
            curMax = max(curMax + x, x); mx = max(mx, curMax);
            curMin = min(curMin + x, x); mn = min(mn, curMin);
        }
        return mx > 0 ? max(mx, total - mn) : mx;
    }
};