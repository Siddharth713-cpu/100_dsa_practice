/*Problem: Build a graph with n vertices and m edges using adjacency matrix representation.
The graph may be directed or undirected.

Input:
- n (vertices)
- m (edges)
- m pairs (u, v)

Output:
- n x n adjacency matrix*/
#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, m;
    
    // 1. Read number of vertices and edges
    if (scanf("%d %d", &n, &m) != 2) return 0;

    // 2. Dynamically allocate n x n matrix and initialize to 0
    int **adj = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        adj[i] = (int *)calloc(n, sizeof(int));
    }

    // 3. Read edges and populate the matrix
    int u, v;
    for (int i = 0; i < m; i++) {
        scanf("%d %d", &u, &v);
        adj[u][v] = 1;
        // adj[v][u] = 1; // Uncomment this line if the graph is UNDIRECTED
    }

    // 4. Print the adjacency matrix
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", adj[i][j]);
        }
        printf("\n");
    }

    // Free memory
    for (int i = 0; i < n; i++) free(adj[i]);
    free(adj);

    return 0;
}
