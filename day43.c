/*Problem Statement:
Construct a Binary Tree from the given level-order traversal.

Input Format:
- First line contains integer N
- Second line contains N space-separated integers (-1 represents NULL)

Output Format:
- Print inorder traversal of the constructed tree

Example:
Input:
7
1 2 3 4 5 -1 6

Output:
4 2 5 1 3 6*/
#include <stdio.h>
#include <stdlib.h>

// Binary Tree Node
struct Node {
    int data;
    struct Node *left, *right;
};

// Queue Node for level-order construction
struct QNode {
    struct Node* treeNode;
    struct QNode* next;
};

struct Queue {
    struct QNode *front, *rear;
};

// Helper: Create a new Tree Node
struct Node* newTreeNode(int data) {
    if (data == -1) return NULL;
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

// Queue functions for construction
void enqueue(struct Queue* q, struct Node* treeNode) {
    if (!treeNode) return;
    struct QNode* temp = (struct QNode*)malloc(sizeof(struct QNode));
    temp->treeNode = treeNode;
    temp->next = NULL;
    if (q->rear == NULL) {
        q->front = q->rear = temp;
        return;
    }
    q->rear->next = temp;
    q->rear = temp;
}

struct Node* dequeue(struct Queue* q) {
    if (q->front == NULL) return NULL;
    struct QNode* temp = q->front;
    struct Node* treeNode = temp->treeNode;
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    free(temp);
    return treeNode;
}

// Inorder Traversal (Left, Root, Right)
void inorder(struct Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

int main() {
    int n;
    if (scanf("%d", &n) != 1 || n <= 0) return 0;

    int arr[n];
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    // Build Tree using a Queue
    struct Node* root = newTreeNode(arr[0]);
    struct Queue* q = (struct Queue*)malloc(sizeof(struct Queue));
    q->front = q->rear = NULL;
    
    if (root) enqueue(q, root);

    int i = 1;
    while (i < n) {
        struct Node* parent = dequeue(q);

        // Left Child
        if (i < n) {
            parent->left = newTreeNode(arr[i++]);
            if (parent->left) enqueue(q, parent->left);
        }

        // Right Child
        if (i < n) {
            parent->right = newTreeNode(arr[i++]);
            if (parent->right) enqueue(q, parent->right);
        }
    }

    inorder(root);
    printf("\n");

    return 0;
}
