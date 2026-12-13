class Solution {
public:
    bool wordPattern(string p, string s) {
        istringstream ss(s);
        string w;
        unordered_map<char, string> m1;
        unordered_map<string, char> m2;
        int i = 0;
        while (ss >> w) {
            if (i >= (int)p.size()) return false;
            char c = p[i];
            if (m1.count(c) && m1[c] != w) return false;
            if (m2.count(w) && m2[w] != c) return false;
            m1[c] = w; m2[w] = c;
            i++;
        }
        return i == (int)p.size();
    }
};