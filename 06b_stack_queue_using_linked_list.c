/* Program 6b: Stack and queue using singly linked list */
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

struct Node *insertFront(struct Node *head, int data)
{
    struct Node *n = newNode(data);
    n->next = head;
    return n;
}

struct Node *removeFront(struct Node *head, const char *emptyMsg)
{
    if (head == NULL) {
        printf("%s\n", emptyMsg);
        return NULL;
    }
    struct Node *t = head;
    head = head->next;
    printf("%d removed\n", t->data);
    free(t);
    return head;
}

int main(void)
{
    struct Node *stack = NULL, *queue = NULL;
    while (1) {
        int ch = readInt("\n1.Push 2.Pop 3.Display stack\n4.Enqueue 5.Dequeue 6.Display queue 7.Exit\nChoice: ");
        switch (ch) {
        case 1: stack = insertFront(stack, readInt("Data: ")); break;   /* LIFO */
        case 2: stack = removeFront(stack, "Stack Underflow"); break;
        case 3: display(stack); break;
        case 4: queue = insertEnd(queue, readInt("Data: ")); break;     /* FIFO */
        case 5: queue = removeFront(queue, "Queue Empty"); break;
        case 6: display(queue); break;
        case 7: return 0;
        default: printf("Invalid choice\n");
        }
    }
}
