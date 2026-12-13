class Solution {
    unordered_map<Node*, Node*> m;
public:
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;
        if (m.count(node)) return m[node];
        Node* c = new Node(node->val);
        m[node] = c;
        for (Node* nb : node->neighbors) c->neighbors.push_back(cloneGraph(nb));
        return c;
    }
};