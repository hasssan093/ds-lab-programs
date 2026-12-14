/* LeetCode 707: Design Linked List
   Idea: singly linked list with a dummy head node and a stored size.
   get / addAtIndex / deleteAtIndex are O(n), addAtHead is O(1) */
#include <stdio.h>
#include <stdlib.h>

/* ===== COPY FROM HERE INTO LEETCODE ===== */
typedef struct Node {
    int val;
    struct Node *next;
} Node;

typedef struct {
    Node dummy;                     /* dummy.next is the real head */
    int size;
} MyLinkedList;

MyLinkedList* myLinkedListCreate() {
    return calloc(1, sizeof(MyLinkedList));
}

int myLinkedListGet(MyLinkedList* obj, int index) {
    if (index < 0 || index >= obj->size) return -1;
    Node *t = obj->dummy.next;
    while (index--) t = t->next;
    return t->val;
}

void myLinkedListAddAtIndex(MyLinkedList* obj, int index, int val) {
    if (index < 0 || index > obj->size) return;
    Node *prev = &obj->dummy;
    while (index--) prev = prev->next;

    Node *n = malloc(sizeof(Node));
    n->val = val;
    n->next = prev->next;
    prev->next = n;
    obj->size++;
}

void myLinkedListAddAtHead(MyLinkedList* obj, int val) {
    myLinkedListAddAtIndex(obj, 0, val);
}

void myLinkedListAddAtTail(MyLinkedList* obj, int val) {
    myLinkedListAddAtIndex(obj, obj->size, val);
}

void myLinkedListDeleteAtIndex(MyLinkedList* obj, int index) {
    if (index < 0 || index >= obj->size) return;
    Node *prev = &obj->dummy;
    while (index--) prev = prev->next;

    Node *del = prev->next;
    prev->next = del->next;
    free(del);
    obj->size--;
}

void myLinkedListFree(MyLinkedList* obj) {
    while (obj->size > 0)
        myLinkedListDeleteAtIndex(obj, 0);
    free(obj);
}
/* ===== COPY TILL HERE ===== */

int main(void)
{
    MyLinkedList *list = myLinkedListCreate();
    myLinkedListAddAtHead(list, 1);
    myLinkedListAddAtTail(list, 3);
    myLinkedListAddAtIndex(list, 1, 2);                 /* 1 2 3 */
    printf("get(1) = %d\n", myLinkedListGet(list, 1));
    myLinkedListDeleteAtIndex(list, 1);                 /* 1 3 */
    printf("get(1) = %d\n", myLinkedListGet(list, 1));
    myLinkedListFree(list);
    return 0;
}
