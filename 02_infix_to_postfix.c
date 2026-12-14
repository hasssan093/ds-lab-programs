/* Program 2: Parenthesized infix to postfix (operators + - * /) */
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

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

#define MAX 100

char stack[MAX];
int top = -1;

void push(char c) { stack[++top] = c; }
char pop(void)    { return stack[top--]; }

int precedence(char op)
{
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;                       /* for '(' */
}

/* Returns 1 on success, 0 if the expression is invalid */
int convert(const char infix[], char postfix[])
{
    int j = 0;
    int needOperand = 1;            /* 1 when an operand or '(' must come next */

    for (int i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];

        if (isalnum((unsigned char)c)) {
            if (!needOperand) return 0;
            postfix[j++] = c;
            needOperand = 0;
        } else if (c == '(') {
            if (!needOperand) return 0;
            push(c);
        } else if (c == ')') {
            if (needOperand) return 0;
            while (top != -1 && stack[top] != '(')
                postfix[j++] = pop();
            if (top == -1) return 0;
            pop();                  /* remove '(' */
        } else if (precedence(c) > 0) {
            if (needOperand) return 0;
            while (top != -1 && precedence(stack[top]) >= precedence(c))
                postfix[j++] = pop();
            push(c);
            needOperand = 1;
        } else {
            return 0;               /* unknown character */
        }
    }
    if (needOperand) return 0;
    while (top != -1) {
        if (stack[top] == '(') return 0;
        postfix[j++] = pop();
    }
    postfix[j] = '\0';
    return 1;
}

int main(void)
{
    char infix[MAX], postfix[MAX];

    printf("Enter infix expression without spaces: ");
    if (scanf("%99s", infix) != 1) return 0;

    if (convert(infix, postfix))
        printf("Postfix expression: %s\n", postfix);
    else
        printf("Invalid expression\n");
    return 0;
}
