/*Problem: Print topological ordering of a Directed Acyclic Graph (DAG) using DFS.*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct Node {
    int vertex;
    struct Node* next;
};

// Stack structure to store topological order
int stack[1000];
int top = -1;

void push(int v) {
    stack[++top] = v;
}

// Recursive DFS for Topological Sort
void topologicalSortUtil(int v, bool visited[], struct Node** adj) {
    visited[v] = true;

    struct Node* temp = adj[v];
    while (temp) {
        int neighbor = temp->vertex;
        if (!visited[neighbor]) {
            topologicalSortUtil(neighbor, visited, adj);
        }
        temp = temp->next;
    }

    // Push current vertex to stack after all its neighbors are visited
    push(v);
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    struct Node** adj = calloc(n, sizeof(struct Node*));
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        struct Node* newNode = malloc(sizeof(struct Node));
        newNode->vertex = v;
        newNode->next = adj[u];
        adj[u] = newNode;
    }

    bool* visited = calloc(n, sizeof(bool));

    // Call recursive helper for all vertices
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            topologicalSortUtil(i, visited, adj);
        }
    }

    // Print contents of stack (in reverse order of finishing)
    while (top != -1) {
        printf("%d ", stack[top--]);
    }
    printf("\n");

    return 0;
}

