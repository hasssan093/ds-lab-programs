/* Program 3b: Circular queue of integers using array */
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
int front = 0, rear = -1, count = 0;

void insert(int item)
{
    if (count == MAX) {
        printf("Queue Overflow!\n");
        return;
    }
    rear = (rear + 1) % MAX;
    q[rear] = item;
    count++;
    printf("%d inserted\n", item);
}

void deleteItem(void)
{
    if (count == 0) {
        printf("Queue Empty!\n");
        return;
    }
    printf("%d deleted\n", q[front]);
    front = (front + 1) % MAX;
    count--;
}

void display(void)
{
    if (count == 0) {
        printf("Queue Empty!\n");
        return;
    }
    printf("Queue: ");
    for (int i = 0; i < count; i++)
        printf("%d ", q[(front + i) % MAX]);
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
