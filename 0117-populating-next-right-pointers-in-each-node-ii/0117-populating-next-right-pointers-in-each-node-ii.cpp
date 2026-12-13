class Solution {
public:
    Node* connect(Node* root) {
        Node* head = root;
        while (head) {
            Node dummy(0);
            Node* tail = &dummy;
            for (Node* cur = head; cur; cur = cur->next) {
                if (cur->left) { tail->next = cur->left; tail = tail->next; }
                if (cur->right) { tail->next = cur->right; tail = tail->next; }
            }
            head = dummy.next;
        }
        return root;
    }
};