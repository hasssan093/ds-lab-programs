/* Program 8: Binary search tree - construct, traverse, display */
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
    struct Node *left, *right;
};

struct Node *insert(struct Node *root, int data)
{
    if (root == NULL) {
        struct Node *n = malloc(sizeof(struct Node));
        if (n == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        n->data = data;
        n->left = n->right = NULL;
        return n;
    }
    if (data < root->data)
        root->left = insert(root->left, data);
    else if (data > root->data)
        root->right = insert(root->right, data);
    else
        printf("Duplicate %d ignored\n", data);
    return root;
}

void inorder(struct Node *r)
{
    if (r == NULL) return;
    inorder(r->left);
    printf("%d ", r->data);
    inorder(r->right);
}

void preorder(struct Node *r)
{
    if (r == NULL) return;
    printf("%d ", r->data);
    preorder(r->left);
    preorder(r->right);
}

void postorder(struct Node *r)
{
    if (r == NULL) return;
    postorder(r->left);
    postorder(r->right);
    printf("%d ", r->data);
}

/* Shows the tree sideways: root on the left, right subtree on top */
void showTree(struct Node *r, int level)
{
    if (r == NULL) return;
    showTree(r->right, level + 1);
    printf("%*s%d\n", level * 5, "", r->data);
    showTree(r->left, level + 1);
}

int main(void)
{
    struct Node *root = NULL;
    while (1) {
        int ch = readInt("\n1.Construct BST 2.Traversals 3.Display tree 4.Exit\nChoice: ");
        int n;
        switch (ch) {
        case 1:
            n = readInt("How many elements? ");
            for (int i = 0; i < n; i++)
                root = insert(root, readInt("Element: "));
            break;
        case 2:
            if (root == NULL) { printf("Tree is empty\n"); break; }
            printf("In-order  : "); inorder(root);
            printf("\nPre-order : "); preorder(root);
            printf("\nPost-order: "); postorder(root);
            printf("\n");
            break;
        case 3:
            if (root == NULL) printf("Tree is empty\n");
            else showTree(root, 0);
            break;
        case 4: return 0;
        default: printf("Invalid choice\n");
        }
    }
}
