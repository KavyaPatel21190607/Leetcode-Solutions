class Solution {
public:
    string reverseWords(string s) {
        istringstream ss(s);
        string w, res;
        vector<string> words;
        while (ss >> w) words.push_back(w);
        for (int i = (int)words.size() - 1; i >= 0; i--) {
            res += words[i];
            if (i) res += " ";
        }
        return res;
    }
};