class Trie {
    struct Node { Node* ch[26] = {}; bool end = false; };
    Node* root;
    Node* find(const string& s) {
        Node* n = root;
        for (char c : s) {
            if (!n->ch[c - 'a']) return nullptr;
            n = n->ch[c - 'a'];
        }
        return n;
    }
public:
    Trie() { root = new Node(); }
    void insert(string w) {
        Node* n = root;
        for (char c : w) {
            if (!n->ch[c - 'a']) n->ch[c - 'a'] = new Node();
            n = n->ch[c - 'a'];
        }
        n->end = true;
    }
    bool search(string w) { Node* n = find(w); return n && n->end; }
    bool startsWith(string p) { return find(p) != nullptr; }
};