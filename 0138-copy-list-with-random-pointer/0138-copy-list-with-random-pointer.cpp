class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (!head) return nullptr;
        for (Node* c = head; c; c = c->next->next) {
            Node* n = new Node(c->val);
            n->next = c->next;
            c->next = n;
        }
        for (Node* c = head; c; c = c->next->next)
            if (c->random) c->next->random = c->random->next;
        Node* nh = head->next;
        for (Node* c = head; c; c = c->next) {
            Node* cp = c->next;
            c->next = cp->next;
            if (cp->next) cp->next = cp->next->next;
        }
        return nh;
    }
};