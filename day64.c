/*Problem: Perform BFS from a given source using queue.

Input:
- n
- adjacency list
- source s

Output:
- BFS traversal order*/
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int vertex;
    struct Node* next;
};

// Queue for BFS
struct Queue {
    int items[1000];
    int front, rear;
};

void enqueue(struct Queue* q, int value) {
    q->items[++q->rear] = value;
}

int dequeue(struct Queue* q) {
    return q->items[q->front++];
}

void BFS(int n, struct Node** adjLists, int s) {
    int* visited = (int*)calloc(n, sizeof(int));
    struct Queue q = {.front = 0, .rear = -1};

    // Start with the source
    visited[s] = 1;
    enqueue(&q, s);

    while (q.front <= q.rear) {
        int curr = dequeue(&q);
        printf("%d ", curr);

        struct Node* temp = adjLists[curr];
        while (temp) {
            int neighbor = temp->vertex;
            if (!visited[neighbor]) {
                visited[neighbor] = 1;
                enqueue(&q, neighbor);
            }
            temp = temp->next;
        }
    }
    free(visited);
}

int main() {
    int n, m, s, u, v;
    scanf("%d %d", &n, &m);

    struct Node** adjLists = calloc(n, sizeof(struct Node*));
    for (int i = 0; i < m; i++) {
        scanf("%d %d", &u, &v);
        struct Node* newNode = malloc(sizeof(struct Node));
        newNode->vertex = v;
        newNode->next = adjLists[u];
        adjLists[u] = newNode;
        // For undirected, add v -> u here
    }
    scanf("%d", &s);

    BFS(n, adjLists, s);
    return 0;
}
