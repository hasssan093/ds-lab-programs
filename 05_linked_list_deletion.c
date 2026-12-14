/* Program 5: Singly linked list - create, delete, display */
#include <stdio.h>
#include <stdlib.h>

/* Reads one integer; asks again if the input is not a number */
int readInt(const char *msg)
{
    int x, r;
    printf("%s", msg);
    while ((r = scanf("%d", &x)) != 1) {
        if (r == EOF) exit(0);
        scanf("%*[^\n]");
        printf("Please enter a number: ");
    }
    return x;
}

struct Node {
    int data;
    struct Node *next;
};

struct Node *newNode(int data)
{
    struct Node *n = malloc(sizeof(struct Node));
    if (n == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    n->data = data;
    n->next = NULL;
    return n;
}

struct Node *insertEnd(struct Node *head, int data)
{
    struct Node *n = newNode(data);
    if (head == NULL) return n;
    struct Node *t = head;
    while (t->next != NULL) t = t->next;
    t->next = n;
    return head;
}

struct Node *createList(struct Node *head)
{
    int n = readInt("How many nodes? ");
    for (int i = 0; i < n; i++)
        head = insertEnd(head, readInt("Data: "));
    return head;
}

void display(struct Node *head)
{
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    for (struct Node *t = head; t != NULL; t = t->next)
        printf("%d -> ", t->data);
    printf("NULL\n");
}

struct Node *deleteFirst(struct Node *head)
{
    if (head == NULL) {
        printf("List is empty\n");
        return NULL;
    }
    struct Node *t = head;
    head = head->next;
    printf("%d deleted\n", t->data);
    free(t);
    return head;
}

struct Node *deleteElement(struct Node *head, int key)
{
    struct Node *t = head, *prev = NULL;
    while (t != NULL && t->data != key) {
        prev = t;
        t = t->next;
    }
    if (t == NULL) {
        printf("Element not found\n");
        return head;
    }
    if (prev == NULL) head = t->next;
    else prev->next = t->next;
    printf("%d deleted\n", key);
    free(t);
    return head;
}

struct Node *deleteLast(struct Node *head)
{
    if (head == NULL || head->next == NULL)
        return deleteFirst(head);
    struct Node *t = head;
    while (t->next->next != NULL) t = t->next;
    printf("%d deleted\n", t->next->data);
    free(t->next);
    t->next = NULL;
    return head;
}

int main(void)
{
    struct Node *head = NULL;
    while (1) {
        int ch = readInt("\n1.Create 2.Delete first 3.Delete element 4.Delete last 5.Display 6.Exit\nChoice: ");
        switch (ch) {
        case 1: head = createList(head); break;
        case 2: head = deleteFirst(head); break;
        case 3: head = deleteElement(head, readInt("Element to delete: ")); break;
        case 4: head = deleteLast(head); break;
        case 5: display(head); break;
        case 6: return 0;
        default: printf("Invalid choice\n");
        }
    }
}
