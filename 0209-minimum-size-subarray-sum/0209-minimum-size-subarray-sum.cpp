class Solution {
public:
    int minSubArrayLen(int target, vector<int>& a) {
        int l = 0, sum = 0, best = INT_MAX;
        for (int r = 0; r < (int)a.size(); r++) {
            sum += a[r];
            while (sum >= target) { best = min(best, r - l + 1); sum -= a[l++]; }
        }
        return best == INT_MAX ? 0 : best;
    }
};