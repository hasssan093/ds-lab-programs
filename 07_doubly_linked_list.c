/* Program 7: Doubly linked list - create, insert left, delete, display */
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
    struct Node *prev, *next;
};

struct Node *head = NULL;

struct Node *newNode(int data)
{
    struct Node *n = malloc(sizeof(struct Node));
    if (n == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    n->data = data;
    n->prev = n->next = NULL;
    return n;
}

struct Node *search(int key)
{
    struct Node *t = head;
    while (t != NULL && t->data != key) t = t->next;
    return t;
}

void insertEnd(int data)
{
    struct Node *n = newNode(data);
    if (head == NULL) {
        head = n;
        return;
    }
    struct Node *t = head;
    while (t->next != NULL) t = t->next;
    t->next = n;
    n->prev = t;
}

void insertLeft(int key, int data)
{
    struct Node *t = search(key);
    if (t == NULL) {
        printf("Node %d not found\n", key);
        return;
    }
    struct Node *n = newNode(data);
    n->next = t;
    n->prev = t->prev;
    if (t->prev != NULL) t->prev->next = n;
    else head = n;
    t->prev = n;
}

void deleteValue(int key)
{
    struct Node *t = search(key);
    if (t == NULL) {
        printf("Value not found\n");
        return;
    }
    if (t->prev != NULL) t->prev->next = t->next;
    else head = t->next;
    if (t->next != NULL) t->next->prev = t->prev;
    free(t);
    printf("%d deleted\n", key);
}

void display(void)
{
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    printf("NULL <-> ");
    for (struct Node *t = head; t != NULL; t = t->next)
        printf("%d <-> ", t->data);
    printf("NULL\n");
}

int main(void)
{
    while (1) {
        int ch = readInt("\n1.Create 2.Insert left of node 3.Delete value 4.Display 5.Exit\nChoice: ");
        int n, key;
        switch (ch) {
        case 1:
            n = readInt("How many nodes? ");
            for (int i = 0; i < n; i++) insertEnd(readInt("Data: "));
            break;
        case 2:
            key = readInt("Insert to the left of which value? ");
            insertLeft(key, readInt("New data: "));
            break;
        case 3: deleteValue(readInt("Value to delete: ")); break;
        case 4: display(); break;
        case 5: return 0;
        default: printf("Invalid choice\n");
        }
    }
}
