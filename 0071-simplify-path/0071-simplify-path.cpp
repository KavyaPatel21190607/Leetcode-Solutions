class Solution {
public:
    string simplifyPath(string path) {
        vector<string> st;
        stringstream ss(path);
        string tok;
        while (getline(ss, tok, '/')) {
            if (tok == "" || tok == ".") continue;
            if (tok == "..") { if (!st.empty()) st.pop_back(); }
            else st.push_back(tok);
        }
        string res;
        for (auto& s : st) res += "/" + s;
        return res.empty() ? "/" : res;
    }
};