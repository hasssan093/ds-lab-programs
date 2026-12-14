/* LeetCode 100: Same Tree
   Idea: compare the roots, then the left subtrees and right subtrees recursively.
   Time O(n), Space O(h) where h is the tree height */
#include <stdio.h>
#include <stdbool.h>

struct TreeNode {                   /* LeetCode already defines this */
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/* ===== COPY FROM HERE INTO LEETCODE ===== */
bool isSameTree(struct TreeNode* p, struct TreeNode* q) {
    if (p == NULL || q == NULL)
        return p == q;              /* true only if both are NULL */
    return p->val == q->val
        && isSameTree(p->left, q->left)
        && isSameTree(p->right, q->right);
}
/* ===== COPY TILL HERE ===== */

int main(void)
{
    struct TreeNode a2 = {2, NULL, NULL}, a3 = {3, NULL, NULL}, a1 = {1, &a2, &a3};
    struct TreeNode b2 = {2, NULL, NULL}, b3 = {3, NULL, NULL}, b1 = {1, &b2, &b3};
    printf("[1,2,3] vs [1,2,3] -> %s\n", isSameTree(&a1, &b1) ? "true" : "false");

    b1.left = &b3;
    b1.right = &b2;
    printf("[1,2,3] vs [1,3,2] -> %s\n", isSameTree(&a1, &b1) ? "true" : "false");
    return 0;
}
