/*Problem Statement
Find shortest distances from source vertex in a weighted graph with non-negative weights.

Input Format
n m
u v w
source

Output Format
Distances to all vertices.

Sample Input
5 6
1 2 2
1 3 4
2 3 1
2 4 7
3 5 3
4 5 1
1

Sample Output
0 2 3 9 6

Explanation
Shortest distances computed via priority queue.*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define INF INT_MAX

// Structure to represent an edge in the adjacency list
typedef struct Node {
    int vertex;
    int weight;
    struct Node* next;
} Node;

// Structure to represent a Min-Heap node
typedef struct HeapNode {
    int v;
    int dist;
} HeapNode;

// Structure to represent a Min-Heap
typedef struct MinHeap {
    int size;
    int capacity;
    int* pos; // Maps vertex number to heap position
    HeapNode** array;
} MinHeap;

// Function to create a new adjacency list node
Node* createNode(int v, int weight) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = v;
    newNode->weight = weight;
    newNode->next = NULL;
    return newNode;
}

// Function to create a new min-heap node
HeapNode* createHeapNode(int v, int dist) {
    HeapNode* node = (HeapNode*)malloc(sizeof(HeapNode));
    node->v = v;
    node->dist = dist;
    return node;
}

// Function to create a Min-Heap
MinHeap* createMinHeap(int capacity) {
    MinHeap* minHeap = (MinHeap*)malloc(sizeof(MinHeap));
    minHeap->pos = (int*)malloc((capacity + 1) * sizeof(int));
    minHeap->size = 0;
    minHeap->capacity = capacity;
    minHeap->array = (HeapNode**)malloc((capacity + 1) * sizeof(HeapNode*));
    return minHeap;
}

// Function to swap two heap nodes
void swapHeapNode(HeapNode** a, HeapNode** b) {
    HeapNode* t = *a;
    *a = *b;
    *b = t;
}

// Standard heapify function
void minHeapify(MinHeap* minHeap, int idx) {
    int smallest, left, right;
    smallest = idx;
    left = 2 * idx + 1;
    right = 2 * idx + 2;

    if (left < minHeap->size && minHeap->array[left]->dist < minHeap->array[smallest]->dist)
        smallest = left;

    if (right < minHeap->size && minHeap->array[right]->dist < minHeap->array[smallest]->dist)
        smallest = right;

    if (smallest != idx) {
        // Update positions
        minHeap->pos[minHeap->array[smallest]->v] = idx;
        minHeap->pos[minHeap->array[idx]->v] = smallest;

        // Swap nodes
        swapHeapNode(&minHeap->array[smallest], &minHeap->array[idx]);

        minHeapify(minHeap, smallest);
    }
}

// Check if heap is empty
bool isEmpty(MinHeap* minHeap) {
    return minHeap->size == 0;
}

// Function to extract the minimum node from heap
HeapNode* extractMin(MinHeap* minHeap) {
    if (isEmpty(minHeap)) return NULL;

    HeapNode* root = minHeap->array[0];
    HeapNode* lastNode = minHeap->array[minHeap->size - 1];

    minHeap->array[0] = lastNode;

    // Update positions
    minHeap->pos[root->v] = minHeap->size - 1;
    minHeap->pos[lastNode->v] = 0;

    --minHeap->size;
    minHeapify(minHeap, 0);

    return root;
}

// Function to decrease distance value of a given vertex
void decreaseKey(MinHeap* minHeap, int v, int dist) {
    int i = minHeap->pos[v];
    minHeap->array[i]->dist = dist;

    while (i && minHeap->array[i]->dist < minHeap->array[(i - 1) / 2]->dist) {
        minHeap->pos[minHeap->array[i]->v] = (i - 1) / 2;
        minHeap->pos[minHeap->array[(i - 1) / 2]->v] = i;
        swapHeapNode(&minHeap->array[i], &minHeap->array[(i - 1) / 2]);

        i = (i - 1) / 2;
    }
}

// Check if a vertex is in the min-heap
bool isInMinHeap(MinHeap* minHeap, int v) {
    if (minHeap->pos[v] < minHeap->size) return true;
    return false;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    // Initialize adjacency list
    Node** adj = (Node**)calloc((n + 1), sizeof(Node*));

    for (int i = 0; i < m; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        
        // Undirected graph: add edge u -> v
        Node* node1 = createNode(v, w);
        node1->next = adj[u];
        adj[u] = node1;

        // Undirected graph: add edge v -> u
        Node* node2 = createNode(u, w);
        node2->next = adj[v];
        adj[v] = node2;
    }

    int source;
    scanf("%d", &source);

    MinHeap* minHeap = createMinHeap(n);
    int* dist = (int*)malloc((n + 1) * sizeof(int));

    // Initialize heap with all vertices. Set source distance to 0, others to INF.
    for (int v = 1; v <= n; v++) {
        dist[v] = (v == source) ? 0 : INF;
        minHeap->array[v - 1] = createHeapNode(v, dist[v]);
        minHeap->pos[v] = v - 1;
    }

    minHeap->size = n;

    while (!isEmpty(minHeap)) {
        HeapNode* heapNode = extractMin(minHeap);
        int u = heapNode->v;
        free(heapNode);

        // If the extracted vertex distance is INF, remaining vertices are unreachable
        if (dist[u] == INF) continue;

        // Traverse all adjacent vertices of u
        Node* crawl = adj[u];
        while (crawl != NULL) {
            int v = crawl->vertex;

            // Relaxation step
            if (isInMinHeap(minHeap, v) && dist[u] != INF && dist[u] + crawl->weight < dist[v]) {
                dist[v] = dist[u] + crawl->weight;
                decreaseKey(minHeap, v, dist[v]);
            }
            crawl = crawl->next;
        }
    }

    // Output final shortest distances from source
    for (int i = 1; i <= n; i++) {
        if (dist[i] == INF) {
            printf("-1 "); // Use -1 or INF representation based on requirements if unreachable
        } else {
            printf("%d ", dist[i]);
        }
    }
    printf("\n");

    // Free memory
    for (int i = 1; i <= n; i++) {
        Node* tmp = adj[i];
        while (tmp) {
            Node* next = tmp->next;
            free(tmp);
            tmp = next;
        }
    }
    free(adj);
    free(dist);
    free(minHeap->pos);
    free(minHeap->array);
    free(minHeap);

    return 0;
}
