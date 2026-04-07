/*Problem: Detect cycle in directed graph using DFS and recursion stack.

Output:
- YES if cycle exists*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct Node {
    int vertex;
    struct Node* next;
};

// Function to detect cycle using recursion stack
bool isCyclicUtil(int v, bool visited[], bool recStack[], struct Node** adj) {
    if (!visited[v]) {
        // Mark current node as visited and add to recursion stack
        visited[v] = true;
        recStack[v] = true;

        struct Node* temp = adj[v];
        while (temp) {
            int neighbor = temp->vertex;
            
            // If neighbor not visited, recurse
            if (!visited[neighbor] && isCyclicUtil(neighbor, visited, recStack, adj))
                return true;
            // If neighbor is already in the recursion stack, cycle found
            else if (recStack[neighbor])
                return true;
            
            temp = temp->next;
        }
    }
    // Remove node from recursion stack before returning
    recStack[v] = false;
    return false;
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
    bool* recStack = calloc(n, sizeof(bool));
    bool cycleFound = false;

    for (int i = 0; i < n; i++) {
        if (isCyclicUtil(i, visited, recStack, adj)) {
            cycleFound = true;
            break;
        }
    }

    if (cycleFound) printf("YES\n");
    else printf("NO\n");

    return 0;
}
