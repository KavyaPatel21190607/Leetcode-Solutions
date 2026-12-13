class Solution {
public:
    int findMinArrowShots(vector<vector<int>>& p) {
        sort(p.begin(), p.end(), [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
        int cnt = 1;
        long long end = p[0][1];
        for (auto& x : p)
            if (x[0] > end) { cnt++; end = x[1]; }
        return cnt;
    }
};