class Solution {
    vector<vector<int>> res;
    vector<int> cur;
    vector<bool> used;
    void go(vector<int>& a) {
        if (cur.size() == a.size()) { res.push_back(cur); return; }
        for (int i = 0; i < (int)a.size(); i++) {
            if (used[i]) continue;
            used[i] = true; cur.push_back(a[i]);
            go(a);
            cur.pop_back(); used[i] = false;
        }
    }
public:
    vector<vector<int>> permute(vector<int>& a) {
        used.assign(a.size(), false);
        go(a);
        return res;
    }
};