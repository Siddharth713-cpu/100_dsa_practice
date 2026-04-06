/*Problem: Using DFS and parent tracking, detect if undirected graph has a cycle.

Output:
- YES or NO*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct Node {
    int vertex;
    struct Node* next;
};

// Helper function to add edges (undirected)
void addEdge(struct Node** adj, int u, int v) {
    struct Node* newNode = malloc(sizeof(struct Node));
    newNode->vertex = v;
    newNode->next = adj[u];
    adj[u] = newNode;

    newNode = malloc(sizeof(struct Node));
    newNode->vertex = u;
    newNode->next = adj[v];
    adj[v] = newNode;
}

// Recursive DFS to detect cycle
bool isCyclicDFS(int v, int parent, bool visited[], struct Node** adj) {
    visited[v] = true;

    struct Node* temp = adj[v];
    while (temp) {
        int neighbor = temp->vertex;

        if (!visited[neighbor]) {
            if (isCyclicDFS(neighbor, v, visited, adj))
                return true;
        }
        // If neighbor is visited and not the parent, cycle found
        else if (neighbor != parent) {
            return true;
        }
        temp = temp->next;
    }
    return false;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    struct Node** adj = calloc(n, sizeof(struct Node*));
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        addEdge(adj, u, v);
    }

    bool* visited = calloc(n, sizeof(bool));
    bool cycleFound = false;

    // Loop through all vertices to handle disconnected components
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            if (isCyclicDFS(i, -1, visited, adj)) {
                cycleFound = true;
                break;
            }
        }
    }

    if (cycleFound) printf("YES\n");
    else printf("NO\n");

    return 0;
}
