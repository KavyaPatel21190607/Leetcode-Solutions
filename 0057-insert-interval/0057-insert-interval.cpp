class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& v, vector<int>& nw) {
        vector<vector<int>> res;
        int i = 0, n = v.size();
        while (i < n && v[i][1] < nw[0]) res.push_back(v[i++]);
        while (i < n && v[i][0] <= nw[1]) {
            nw[0] = min(nw[0], v[i][0]);
            nw[1] = max(nw[1], v[i][1]);
            i++;
        }
        res.push_back(nw);
        while (i < n) res.push_back(v[i++]);
        return res;
    }
};