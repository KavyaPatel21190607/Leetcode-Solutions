class Solution {
public:
    bool searchMatrix(vector<vector<int>>& m, int t) {
        int R = m.size(), C = m[0].size(), l = 0, r = R * C - 1;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            int v = m[mid / C][mid % C];
            if (v == t) return true;
            if (v < t) l = mid + 1; else r = mid - 1;
        }
        return false;
    }
};