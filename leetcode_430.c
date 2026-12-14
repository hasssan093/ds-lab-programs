/* LeetCode 430: Flatten a Multilevel Doubly Linked List
   Idea: when a node has a child, splice the child list between the node and its next.
   The outer loop then walks into it, so deeper levels get handled too.
   Time O(n), Space O(1) */
#include <stdio.h>

struct Node {                       /* LeetCode already defines this */
    int val;
    struct Node *prev;
    struct Node *next;
    struct Node *child;
};

/* ===== COPY FROM HERE INTO LEETCODE ===== */
struct Node* flatten(struct Node* head) {
    for (struct Node *cur = head; cur != NULL; cur = cur->next) {
        if (cur->child == NULL) continue;

        struct Node *tail = cur->child;
        while (tail->next != NULL) tail = tail->next;

        tail->next = cur->next;
        if (cur->next != NULL) cur->next->prev = tail;

        cur->next = cur->child;
        cur->child->prev = cur;
        cur->child = NULL;
    }
    return head;
}
/* ===== COPY TILL HERE ===== */

int main(void)
{
    /* 1 - 2 - 3, where 2 has child 4 - 5, and 4 has child 6 */
    struct Node n[6] = {{0}};
    for (int i = 0; i < 6; i++) n[i].val = i + 1;
    n[0].next = &n[1]; n[1].prev = &n[0];
    n[1].next = &n[2]; n[2].prev = &n[1];
    n[3].next = &n[4]; n[4].prev = &n[3];
    n[1].child = &n[3];
    n[3].child = &n[5];

    for (struct Node *t = flatten(&n[0]); t != NULL; t = t->next)
        printf("%d ", t->val);
    printf("\n");
    return 0;
}
