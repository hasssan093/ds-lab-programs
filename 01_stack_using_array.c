/* Program 1: Stack using array (Push, Pop, Display) */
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

int stack[MAX];
int top = -1;

void push(int item)
{
    if (top == MAX - 1) {
        printf("Stack Overflow! Cannot push %d\n", item);
        return;
    }
    stack[++top] = item;
    printf("%d pushed\n", item);
}

void pop(void)
{
    if (top == -1) {
        printf("Stack Underflow! Stack is empty\n");
        return;
    }
    printf("%d popped\n", stack[top--]);
}

void display(void)
{
    if (top == -1) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack (top to bottom):\n");
    for (int i = top; i >= 0; i--)
        printf("%d\n", stack[i]);
}

int main(void)
{
    while (1) {
        int ch = readInt("\n1.Push 2.Pop 3.Display 4.Exit\nChoice: ");
        switch (ch) {
        case 1: push(readInt("Element: ")); break;
        case 2: pop(); break;
        case 3: display(); break;
        case 4: return 0;
        default: printf("Invalid choice\n");
        }
    }
}
