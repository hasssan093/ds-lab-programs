/* Program 4: Singly linked list - create, insert, display */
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

struct Node *insertFirst(struct Node *head, int data)
{
    struct Node *n = newNode(data);
    n->next = head;
    return n;
}

struct Node *insertAt(struct Node *head, int data, int pos)
{
    if (pos == 1) return insertFirst(head, data);
    struct Node *t = head;
    for (int i = 1; i < pos - 1 && t != NULL; i++)
        t = t->next;
    if (pos < 1 || t == NULL) {
        printf("Invalid position\n");
        return head;
    }
    struct Node *n = newNode(data);
    n->next = t->next;
    t->next = n;
    return head;
}

int main(void)
{
    struct Node *head = NULL;
    while (1) {
        int ch = readInt("\n1.Create 2.Insert first 3.Insert at position 4.Insert end 5.Display 6.Exit\nChoice: ");
        int x;
        switch (ch) {
        case 1: head = createList(head); break;
        case 2: head = insertFirst(head, readInt("Data: ")); break;
        case 3:
            x = readInt("Data: ");
            head = insertAt(head, x, readInt("Position (starting from 1): "));
            break;
        case 4: head = insertEnd(head, readInt("Data: ")); break;
        case 5: display(head); break;
        case 6: return 0;
        default: printf("Invalid choice\n");
        }
    }
}
