/* Program 3a: Linear queue of integers using array */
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

#define MAX 5

int q[MAX];
int front = 0, rear = -1;

void insert(int item)
{
    if (rear == MAX - 1) {
        printf("Queue Overflow!\n");
        return;
    }
    q[++rear] = item;
    printf("%d inserted\n", item);
}

void deleteItem(void)
{
    if (front > rear) {
        printf("Queue Empty!\n");
        return;
    }
    printf("%d deleted\n", q[front++]);
    if (front > rear) {             /* reset when queue becomes empty */
        front = 0;
        rear = -1;
    }
}

void display(void)
{
    if (front > rear) {
        printf("Queue Empty!\n");
        return;
    }
    printf("Queue: ");
    for (int i = front; i <= rear; i++)
        printf("%d ", q[i]);
    printf("\n");
}

int main(void)
{
    while (1) {
        int ch = readInt("\n1.Insert 2.Delete 3.Display 4.Exit\nChoice: ");
        switch (ch) {
        case 1: insert(readInt("Element: ")); break;
        case 2: deleteItem(); break;
        case 3: display(); break;
        case 4: return 0;
        default: printf("Invalid choice\n");
        }
    }
}
