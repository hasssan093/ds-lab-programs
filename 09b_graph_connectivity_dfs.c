/* Program 9b: Check graph connectivity using DFS */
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

#define MAX 20

int adj[MAX][MAX], visited[MAX], n;

void readGraph(void)
{
    n = readInt("Number of vertices (1-20): ");
    if (n < 1 || n > MAX) {
        printf("Invalid number of vertices\n");
        exit(1);
    }
    printf("Enter the adjacency matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            adj[i][j] = readInt("");
}

void dfs(int v)
{
    visited[v] = 1;
    printf("%d ", v + 1);
    for (int i = 0; i < n; i++)
        if (adj[v][i] && !visited[i])
            dfs(i);
}

int main(void)
{
    /* Use an undirected graph: the matrix should be symmetric */
    readGraph();
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (adj[i][j]) adj[j][i] = 1;

    printf("DFS traversal: ");
    dfs(0);
    printf("\n");

    for (int i = 0; i < n; i++)
        if (!visited[i]) {
            printf("Graph is NOT connected\n");
            return 0;
        }
    printf("Graph is connected\n");
    return 0;
}
