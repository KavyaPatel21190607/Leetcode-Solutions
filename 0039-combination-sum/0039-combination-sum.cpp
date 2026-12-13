class Solution {
    vector<vector<int>> res;
    vector<int> cur;
    void go(vector<int>& c, int start, int rem) {
        if (rem == 0) { res.push_back(cur); return; }
        for (int i = start; i < (int)c.size() && c[i] <= rem; i++) {
            cur.push_back(c[i]);
            go(c, i, rem - c[i]);
            cur.pop_back();
        }
    }
public:
    vector<vector<int>> combinationSum(vector<int>& c, int target) {
        sort(c.begin(), c.end());
        go(c, 0, target);
        return res;
    }
};