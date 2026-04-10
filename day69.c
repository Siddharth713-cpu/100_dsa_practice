/*Problem: Given weighted graph with non-negative edges, compute shortest path from source using priority queue.*/
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INF INT_MAX

typedef struct {
    int v, weight;
} Node;

// Min-Heap element
typedef struct {
    int dist, u;
} HeapNode;

// Function to maintain Min-Heap property
void minHeapify(HeapNode heap[], int size, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (left < size && heap[left].dist < heap[smallest].dist) smallest = left;
    if (right < size && heap[right].dist < heap[smallest].dist) smallest = right;
    if (smallest != i) {
        HeapNode temp = heap[i];
        heap[i] = heap[smallest];
        heap[smallest] = temp;
        minHeapify(heap, size, smallest);
    }
}

// Extract minimum element from heap
HeapNode extractMin(HeapNode heap[], int *size) {
    HeapNode root = heap[0];
    heap[0] = heap[--(*size)];
    minHeapify(heap, *size, 0);
    return root;
}

// Push element into heap
void push(HeapNode heap[], int *size, int dist, int u) {
    int i = (*size)++;
    heap[i].dist = dist;
    heap[i].u = u;
    while (i != 0 && heap[(i - 1) / 2].dist > heap[i].dist) {
        HeapNode temp = heap[i];
        heap[i] = heap[(i - 1) / 2];
        heap[(i - 1) / 2] = temp;
        i = (i - 1) / 2;
    }
}
