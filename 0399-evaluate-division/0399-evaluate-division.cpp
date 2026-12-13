class Solution {
    unordered_map<string, vector<pair<string, double>>> g;
    bool dfs(const string& a, const string& b, double val, unordered_set<string>& vis, double& res) {
        if (a == b) { res = val; return true; }
        vis.insert(a);
        for (auto& e : g[a]) {
            if (vis.count(e.first)) continue;
            if (dfs(e.first, b, val * e.second, vis, res)) return true;
        }
        return false;
    }
public:
    vector<double> calcEquation(vector<vector<string>>& eq, vector<double>& vals, vector<vector<string>>& qs) {
        for (int i = 0; i < (int)eq.size(); i++) {
            g[eq[i][0]].push_back({eq[i][1], vals[i]});
            g[eq[i][1]].push_back({eq[i][0], 1.0 / vals[i]});
        }
        vector<double> ans;
        for (auto& q : qs) {
            if (!g.count(q[0]) || !g.count(q[1])) { ans.push_back(-1.0); continue; }
            unordered_set<string> vis;
            double res = -1.0;
            ans.push_back(dfs(q[0], q[1], 1.0, vis, res) ? res : -1.0);
        }
        return ans;
    }
};