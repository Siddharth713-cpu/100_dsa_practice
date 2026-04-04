/*Problem: Perform DFS starting from a given source vertex using recursion.

Input:
- n
- adjacency list
- starting vertex s

Output:
- DFS traversal order*/
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int vertex;
    struct Node* next;
};

// Standard DFS function
void DFS(int v, struct Node** adjLists, int* visited) {
    // 1. Mark current node as visited
    visited[v] = 1;
    printf("%d ", v);

    // 2. Recurse for all adjacent vertices
    struct Node* temp = adjLists[v];
    while (temp != NULL) {
        int adjVertex = temp->vertex;
        if (!visited[adjVertex]) {
            DFS(adjVertex, adjLists, visited);
        }
        temp = temp->next;
    }
}

int main() {
    int n, m, s;
    scanf("%d %d", &n, &m);

    // Initialize Adjacency List
    struct Node** adjLists = malloc(n * sizeof(struct Node*));
    for (int i = 0; i < n; i++) adjLists[i] = NULL;

    // Read edges
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        // Adding edge u -> v
        struct Node* newNode = malloc(sizeof(struct Node));
        newNode->vertex = v;
        newNode->next = adjLists[u];
        adjLists[u] = newNode;
        
        // Uncomment for undirected:
        /*
        newNode = malloc(sizeof(struct Node));
        newNode->vertex = u;
        newNode->next = adjLists[v];
        adjLists[v] = newNode;
        */
    }

    // Read starting vertex
    scanf("%d", &s);

    // Initialize visited array
    int* visited = calloc(n, sizeof(int));

    // Perform DFS
    DFS(s, adjLists, visited);
    printf("\n");

    return 0;
}
