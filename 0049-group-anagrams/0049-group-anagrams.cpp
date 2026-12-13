class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& v) {
        unordered_map<string, vector<string>> m;
        for (auto& s : v) {
            string k = s;
            sort(k.begin(), k.end());
            m[k].push_back(s);
        }
        vector<vector<string>> res;
        for (auto& p : m) res.push_back(p.second);
        return res;
    }
};