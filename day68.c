/*Problem: Implement topological sorting using in-degree array and queue (Kahnâ€™s Algorithm).*/
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int vertex;
    struct Node* next;
};

void kahnTopologicalSort(int n, struct Node** adj, int in_degree[]) {
    int* queue = (int*)malloc(n * sizeof(int));
    int front = 0, rear = -1;
    int* result = (int*)malloc(n * sizeof(int));
    int count = 0;

    // 1. Add all vertices with in-degree 0 to queue
    for (int i = 0; i < n; i++) {
        if (in_degree[i] == 0) {
            queue[++rear] = i;
        }
    }

    // 2. Process the queue
    while (front <= rear) {
        int u = queue[front++];
        result[count++] = u;

        // 3. For every neighbor, reduce its in-degree
        struct Node* temp = adj[u];
        while (temp) {
            int v = temp->vertex;
            in_degree[v]--;

            // 4. If in-degree becomes 0, add to queue
            if (in_degree[v] == 0) {
                queue[++rear] = v;
            }
            temp = temp->next;
        }
    }

    // 5. Check for cycles (if result size < n)
    if (count != n) {
        printf("Graph contains a cycle! No topological ordering possible.\n");
    } else {
        for (int i = 0; i < n; i++) {
            printf("%d ", result[i]);
        }
        printf("\n");
    }

    free(queue);
    free(result);
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    struct Node** adj = calloc(n, sizeof(struct Node*));
    int* in_degree = calloc(n, sizeof(int));

    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        
        struct Node* newNode = malloc(sizeof(struct Node));
        newNode->vertex = v;
        newNode->next = adj[u];
        adj[u] = newNode;

        // Increment in-degree of the destination node
        in_degree[v]++;
    }

    kahnTopologicalSort(n, adj, in_degree);

    return 0;
}
