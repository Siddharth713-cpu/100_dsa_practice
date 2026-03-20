/*Problem: Count Leaf Nodes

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

// Queue structures for building the tree
struct QNode {
    struct Node* tNode;
    struct QNode* next;
};

struct Queue {
    struct QNode *front, *rear;
};

struct Node* newNode(int data) {
    if (data == -1) return NULL;
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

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

// Function to count leaf nodes
int countLeafNodes(struct Node* node) {
    if (node == NULL) return 0;
    
    // If it's a leaf node
    if (node->left == NULL && node->right == NULL) {
        return 1;
    }
    
    // Sum of leaf nodes in left and right subtrees
    return countLeafNodes(node->left) + countLeafNodes(node->right);
}

int main() {
    int n;
    if (scanf("%d", &n) != 1 || n <= 0) return 0;

    int* arr = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    struct Queue* q = (struct Queue*)malloc(sizeof(struct Queue));
    q->front = q->rear = NULL;

    struct Node* root = newNode(arr[0]);
    if (root) enqueue(q, root);

    int i = 1;
    while (i < n && q->front != NULL) {
        struct Node* curr = dequeue(q);
        if (i < n) {
            curr->left = newNode(arr[i++]);
            if (curr->left) enqueue(q, curr->left);
        }
        if (i < n) {
            curr->right = newNode(arr[i++]);
            if (curr->right) enqueue(q, curr->right);
        }
    }

    printf("%d\n", countLeafNodes(root));

    free(arr);
    return 0;
}
