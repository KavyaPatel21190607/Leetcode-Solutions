class Solution {
    struct Node { Node* ch[26] = {}; string word; };
    vector<string> res;
    void dfs(vector<vector<char>>& b, int i, int j, Node* n) {
        char c = b[i][j];
        if (c == '#' || !n->ch[c - 'a']) return;
        n = n->ch[c - 'a'];
        if (!n->word.empty()) { res.push_back(n->word); n->word.clear(); }
        b[i][j] = '#';
        if (i > 0) dfs(b, i - 1, j, n);
        if (i + 1 < (int)b.size()) dfs(b, i + 1, j, n);
        if (j > 0) dfs(b, i, j - 1, n);
        if (j + 1 < (int)b[0].size()) dfs(b, i, j + 1, n);
        b[i][j] = c;
    }
public:
    vector<string> findWords(vector<vector<char>>& b, vector<string>& words) {
        Node* root = new Node();
        for (auto& w : words) {
            Node* n = root;
            for (char c : w) {
                if (!n->ch[c - 'a']) n->ch[c - 'a'] = new Node();
                n = n->ch[c - 'a'];
            }
            n->word = w;
        }
        for (int i = 0; i < (int)b.size(); i++)
            for (int j = 0; j < (int)b[0].size(); j++)
                dfs(b, i, j, root);
        return res;
    }
};