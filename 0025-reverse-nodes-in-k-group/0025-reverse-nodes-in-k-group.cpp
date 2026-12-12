class Solution {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        if (head == nullptr || k <= 1) {
            return head;
        }

        ListNode dummy(0, head);
        ListNode* groupPrev = &dummy;

        while (true) {
            // Check if at least k nodes remain in the current group
            ListNode* kth = groupPrev;
            for (int i = 0; i < k && kth != nullptr; ++i) {
                kth = kth->next;
            }
            if (kth == nullptr) {
                break;
            }

            ListNode* groupNext = kth->next;
            ListNode* prev = groupNext;
            ListNode* curr = groupPrev->next;

            // Reverse the k nodes in place so the new tail points to groupNext
            while (curr != groupNext) {
                ListNode* temp = curr->next;
                curr->next = prev;
                prev = curr;
                curr = temp;
            }

            // Connect previous group's tail to new group head, then advance groupPrev
            ListNode* newGroupTail = groupPrev->next;
            groupPrev->next = kth;
            groupPrev = newGroupTail;
        }

        return dummy.next;
    }
};