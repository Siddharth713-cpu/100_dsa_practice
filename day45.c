/*Problem Statement:
Find the height (maximum depth) of a given binary tree.

Input Format:
- First line contains integer N
- Second line contains level-order traversal (-1 represents NULL)

Output Format:
- Print the height of the tree

Example:
Input:
7
1 2 3 4 5 -1 -1

Output:
3*/
#include <stdio.h>
#include <stdlib.h>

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

// Function to find height
int getHeight(struct Node* node) {
    if (node == NULL) return 0;
    
    int lHeight = getHeight(node->left);
    int rHeight = getHeight(node->right);
    
    return (lHeight > rHeight ? lHeight : rHeight) + 1;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1 || n <= 0) return 0;
    
    int val;
    scanf("%d", &val);
    struct Node* root = newNode(val);
    
    struct Queue* q = (struct Queue*)malloc(sizeof(struct Queue));
    q->front = q->rear = NULL;
    if (root) enqueue(q, root);

    for (int i = 1; i < n; ) {
        struct Node* curr = dequeue(q);
        if (curr) {
            // Left child
            if (i < n) {
                scanf("%d", &val);
                curr->left = newNode(val);
                if (curr->left) enqueue(q, curr->left);
                i++;
            }
            // Right child
            if (i < n) {
                scanf("%d", &val);
                curr->right = newNode(val);
                if (curr->right) enqueue(q, curr->right);
                i++;
            }
        }
    }

    printf("%d\n", getHeight(root));

    return 0;
}
