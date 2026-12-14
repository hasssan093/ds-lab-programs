/* Program 9a: Graph traversal using BFS */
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

void bfs(int start)
{
    int queue[MAX], front = 0, rear = 0;

    queue[rear++] = start;
    visited[start] = 1;

    while (front < rear) {
        int v = queue[front++];
        printf("%d ", v + 1);
        for (int i = 0; i < n; i++)
            if (adj[v][i] && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
    }
}

int main(void)
{
    readGraph();
    int s = readInt("Starting vertex (1 to n): ");
    if (s < 1 || s > n) {
        printf("Invalid vertex\n");
        return 0;
    }
    printf("BFS traversal: ");
    bfs(s - 1);
    printf("\n");

    for (int i = 0; i < n; i++)
        if (!visited[i])
            printf("Vertex %d is not reachable\n", i + 1);
    return 0;
}
