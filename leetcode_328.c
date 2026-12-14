/* LeetCode 328: Odd Even Linked List
   Idea: build two chains (odd positions and even positions), then join them.
   Time O(n), Space O(1) */
#include <stdio.h>

struct ListNode {                   /* LeetCode already defines this */
    int val;
    struct ListNode *next;
};

/* ===== COPY FROM HERE INTO LEETCODE ===== */
struct ListNode* oddEvenList(struct ListNode* head) {
    if (head == NULL) return NULL;

    struct ListNode *odd = head;
    struct ListNode *even = head->next;
    struct ListNode *evenHead = even;

    while (even != NULL && even->next != NULL) {
        odd->next = even->next;
        odd = odd->next;
        even->next = odd->next;
        even = even->next;
    }
    odd->next = evenHead;           /* even chain goes after odd chain */
    return head;
}
/* ===== COPY TILL HERE ===== */

int main(void)
{
    struct ListNode node[5];
    for (int i = 0; i < 5; i++) {
        node[i].val = i + 1;
        node[i].next = (i < 4) ? &node[i + 1] : NULL;
    }
    for (struct ListNode *t = oddEvenList(node); t != NULL; t = t->next)
        printf("%d ", t->val);
    printf("\n");
    return 0;
}
