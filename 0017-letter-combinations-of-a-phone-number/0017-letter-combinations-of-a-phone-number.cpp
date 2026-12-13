class Solution {
    vector<string> res;
    string cur;
    const vector<string> mp = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
    void go(const string& d, int i) {
        if (i == (int)d.size()) { res.push_back(cur); return; }
        for (char c : mp[d[i] - '0']) {
            cur.push_back(c);
            go(d, i + 1);
            cur.pop_back();
        }
    }
public:
    vector<string> letterCombinations(string d) {
        if (d.empty()) return {};
        go(d, 0);
        return res;
    }
};