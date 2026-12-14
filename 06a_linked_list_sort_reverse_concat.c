/* Program 6a: Sort, reverse and concatenate linked lists */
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

/* Sorts in ascending order by swapping data */
void sortList(struct Node *head)
{
    for (struct Node *i = head; i != NULL; i = i->next)
        for (struct Node *j = i->next; j != NULL; j = j->next)
            if (i->data > j->data) {
                int temp = i->data;
                i->data = j->data;
                j->data = temp;
            }
}

struct Node *reverseList(struct Node *head)
{
    struct Node *prev = NULL, *cur = head;
    while (cur != NULL) {
        struct Node *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}

/* Joins list b to the end of list a */
struct Node *concatenate(struct Node *a, struct Node *b)
{
    if (a == NULL) return b;
    struct Node *t = a;
    while (t->next != NULL) t = t->next;
    t->next = b;
    return a;
}

int main(void)
{
    struct Node *first = NULL, *second = NULL;
    while (1) {
        int ch = readInt("\n1.Create list 1 2.Create list 2 3.Sort list 1 4.Reverse list 1\n5.Concatenate 6.Display 7.Exit\nChoice: ");
        switch (ch) {
        case 1: first = createList(first); break;
        case 2: second = createList(second); break;
        case 3: sortList(first); display(first); break;
        case 4: first = reverseList(first); display(first); break;
        case 5:
            first = concatenate(first, second);
            second = NULL;          /* its nodes now belong to list 1 */
            display(first);
            break;
        case 6:
            printf("List 1: "); display(first);
            printf("List 2: "); display(second);
            break;
        case 7: return 0;
        default: printf("Invalid choice\n");
        }
    }
}
