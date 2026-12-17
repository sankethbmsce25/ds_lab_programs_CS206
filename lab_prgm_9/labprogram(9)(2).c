#include <stdio.h>

#define MAX 20

int adj[MAX][MAX];
int visited[MAX];

void dfs(int v, int n) {
    visited[v] = 1;
    printf("%d ", v);
    for (int i = 0; i < n; i++) {
        if (adj[v][i] == 1 && !visited[i]) {
            dfs(i, n);
        }
    }
}

int main(void) {
    int n;

    printf(" Graph Connectivity Check Using Depth-First Search (DFS) :\n");
    printf("Enter number of vertices (1 to %d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    printf("Enter the %d x %d adjacency matrix:\n", n, n);
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
        for (int j = 0; j < n; j++) {
            if (scanf("%d", &adj[i][j]) != 1) {
                return 1;
            }
        }
    }

    printf("DFS Traversal from vertex 0: ");
    dfs(0, n);
    printf("\n");

    int connected = 1;
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            connected = 0;
            break;
        }
    }

    if (connected) {
        printf("Result: The given graph is CONNECTED.\n");
    } else {
        printf("Result: The given graph is NOT CONNECTED.\n");
        printf("Unreachable vertices from vertex 0: ");
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                printf("%d ", i);
            }
        }
        printf("\n");
    }

    return 0;
}
