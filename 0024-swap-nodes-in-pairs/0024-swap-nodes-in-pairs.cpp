class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        ListNode dummy(0, head);
        ListNode* prev = &dummy;

        while (prev->next != nullptr && prev->next->next != nullptr) {
            ListNode* first = prev->next;
            ListNode* second = first->next;

            // Rewire pointers to swap first and second
            first->next = second->next;
            second->next = first;
            prev->next = second;

            // Advance prev to the end of the swapped pair
            prev = first;
        }

        return dummy.next;
    }
};