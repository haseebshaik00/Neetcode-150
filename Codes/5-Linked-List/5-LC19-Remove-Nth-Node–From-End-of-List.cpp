class Solution {
public:
    // Time: O(N) | Space: O(1)
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode dummy(-1, head);
        ListNode *slow = &dummy, *fast = &dummy;

        while (n--) fast = fast->next;

        while (fast->next) {
            slow = slow->next;
            fast = fast->next;
        }

        ListNode* toDel = slow->next;
        slow->next = toDel->next;
        delete toDel;

        return dummy.next;
    }
};