class WordDictionary {
    struct Node { Node* ch[26] = {}; bool end = false; };
    Node* root;
    bool dfs(const string& w, int i, Node* n) {
        if (!n) return false;
        if (i == (int)w.size()) return n->end;
        if (w[i] == '.') {
            for (Node* c : n->ch) if (c && dfs(w, i + 1, c)) return true;
            return false;
        }
        return dfs(w, i + 1, n->ch[w[i] - 'a']);
    }
public:
    WordDictionary() { root = new Node(); }
    void addWord(string w) {
        Node* n = root;
        for (char c : w) {
            if (!n->ch[c - 'a']) n->ch[c - 'a'] = new Node();
            n = n->ch[c - 'a'];
        }
        n->end = true;
    }
    bool search(string w) { return dfs(w, 0, root); }
};