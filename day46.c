/*Problem: Level Order Traversal

Implement the solution for this problem.

Input:
- Input specifications

Output:
- Output specifications*/
#include <stdio.h>
#include <stdlib.h>

// Binary Tree Node
struct Node {
    int data;
    struct Node *left, *right;
};

// Queue Node for Traversal
struct QNode {
    struct Node* tNode;
    struct QNode* next;
};

struct Queue {
    struct QNode *front, *rear;
};

// Helper: Create Tree Node
struct Node* newNode(int data) {
    if (data == -1) return NULL;
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

// Queue Operations
void enqueue(struct Queue* q, struct Node* tNode) {
    if (!tNode) return;
    struct QNode* temp = (struct QNode*)malloc(sizeof(struct QNode));
    temp->tNode = tNode;
    temp->next = NULL;
    if (q->rear == NULL) { q->front = q->rear = temp; return; }
    q->rear->next = temp;
    q->rear = temp;
}

struct Node* dequeue(struct Queue* q) {
    if (q->front == NULL) return NULL;
    struct QNode* temp = q->front;
    struct Node* res = temp->tNode;
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    free(temp);
    return res;
}

// Level Order Traversal (BFS)
void printLevelOrder(struct Node* root) {
    if (!root) return;

    struct Queue* q = (struct Queue*)malloc(sizeof(struct Queue));
    q->front = q->rear = NULL;

    enqueue(q, root);

    while (q->front != NULL) {
        struct Node* curr = dequeue(q);
        printf("%d ", curr->data);

        if (curr->left) enqueue(q, curr->left);
        if (curr->right) enqueue(q, curr->right);
    }
    printf("\n");
}

int main() {
    int n, val;
    if (scanf("%d", &n) != 1 || n <= 0) return 0;

    // Building the tree from level-order input
    int* arr = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    struct Node* root = newNode(arr[0]);
    struct Queue* buildQ = (struct Queue*)malloc(sizeof(struct Queue));
    buildQ->front = buildQ->rear = NULL;
    if (root) enqueue(buildQ, root);

    int i = 1;
    while (i < n && buildQ->front != NULL) {
        struct Node* curr = dequeue(buildQ);
        
        // Left Child
        if (i < n) {
            curr->left = newNode(arr[i++]);
            if (curr->left) enqueue(buildQ, curr->left);
        }
        // Right Child
        if (i < n) {
            curr->right = newNode(arr[i++]);
            if (curr->right) enqueue(buildQ, curr->right);
        }
    }

    printLevelOrder(root);

    return 0;
}
