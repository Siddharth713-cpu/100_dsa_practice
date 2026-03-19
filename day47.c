/*Problem: Height of Binary Tree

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

// Queue Node for tree construction
struct QNode {
    struct Node* tNode;
    struct QNode* next;
};

struct Queue {
    struct QNode *front, *rear;
};

// Helper: Create a new Tree Node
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
    struct Node* res = temp->tNode;
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    free(temp);
    return res;
}

// Recursive function to calculate height
int findHeight(struct Node* root) {
    if (root == NULL) return 0;
    
    int leftHeight = findHeight(root->left);
    int rightHeight = findHeight(root->right);
    
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1 || n <= 0) {
        if (n == 0) printf("0\n");
        return 0;
    }

    int* arr = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Build the tree using Level Order logic
    struct Queue* q = (struct Queue*)malloc(sizeof(struct Queue));
    q->front = q->rear = NULL;

    struct Node* root = newNode(arr[0]);
    if (root) enqueue(q, root);

    int i = 1;
    while (i < n && q->front != NULL) {
        struct Node* curr = dequeue(q);

        // Process Left Child
        if (i < n) {
            curr->left = newNode(arr[i++]);
            if (curr->left) enqueue(q, curr->left);
        }

        // Process Right Child
        if (i < n) {
            curr->right = newNode(arr[i++]);
            if (curr->right) enqueue(q, curr->right);
        }
    }

    printf("%d\n", findHeight(root));

    free(arr);
    return 0;
}
