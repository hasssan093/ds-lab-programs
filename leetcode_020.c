/* LeetCode 20: Valid Parentheses
   Idea: push opening brackets on a stack; each closing bracket must match the top.
   Time O(n), Space O(n) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/* ===== COPY FROM HERE INTO LEETCODE ===== */
bool isValid(char* s) {
    int n = strlen(s), top = 0;
    char *stack = malloc(n + 1);

    for (int i = 0; i < n; i++) {
        char c = s[i];
        if (c == '(' || c == '[' || c == '{') {
            stack[top++] = c;
        } else {
            char open = (c == ')') ? '(' : (c == ']') ? '[' : '{';
            if (top == 0 || stack[--top] != open) {
                free(stack);
                return false;
            }
        }
    }
    free(stack);
    return top == 0;
}
/* ===== COPY TILL HERE ===== */

int main(void)
{
    char *tests[] = {"()", "()[]{}", "(]", "([])", "([)]"};
    for (int i = 0; i < 5; i++)
        printf("%s -> %s\n", tests[i], isValid(tests[i]) ? "true" : "false");
    return 0;
}
