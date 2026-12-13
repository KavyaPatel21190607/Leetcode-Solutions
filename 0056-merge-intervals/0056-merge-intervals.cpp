class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& v) {
        sort(v.begin(), v.end());
        vector<vector<int>> res;
        for (auto& x : v) {
            if (res.empty() || res.back()[1] < x[0]) res.push_back(x);
            else res.back()[1] = max(res.back()[1], x[1]);
        }
        return res;
    }
};