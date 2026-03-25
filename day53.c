/*Problem Statement:
Given a binary tree, print its vertical order traversal. Nodes that lie on the same vertical line should be printed together from top to bottom and from left to right.

Input Format:
- First line contains integer N (number of nodes)
- Second line contains N space-separated integers representing level-order traversal (-1 indicates NULL)

Output Format:
- Print nodes column by column from leftmost to rightmost vertical line

Example:
Input:
7
1 2 3 4 5 6 7

Output:
4
2
1 5 6
3
7

Explanation:
Vertical lines are formed based on horizontal distance from root. Nodes sharing the same distance are printed together*/
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node* newNode(int data) {
    if (data == -1) return NULL;
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

// Function to find min and max horizontal distances
void findMinMax(struct Node* node, int* min, int* max, int hd) {
    if (node == NULL) return;
    if (hd < *min) *min = hd;
    else if (hd > *max) *max = hd;
    findMinMax(node->left, min, max, hd - 1);
    findMinMax(node->right, min, max, hd + 1);
}

// Custom structure for Queue to store node and its horizontal distance
typedef struct {
    struct Node* node;
    int hd;
} QueueItem;

// Prints nodes at a specific horizontal distance in level order
void printVerticalLine(struct Node* root, int line_no) {
    if (root == NULL) return;
    QueueItem q[1000];
    int front = 0, rear = 0;
    q[rear++] = (QueueItem){root, 0};

    while (front < rear) {
        QueueItem curr = q[front++];
        if (curr.hd == line_no) printf("%d ", curr.node->data);
        if (curr.node->left) q[rear++] = (QueueItem){curr.node->left, curr.hd - 1};
        if (curr.node->right) q[rear++] = (QueueItem){curr.node->right, curr.hd + 1};
    }
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int arr[n];
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    if (n == 0 || arr[0] == -1) return 0;

    // Building the tree from level-order input
    struct Node* root = newNode(arr[0]);
    struct Node* q[n];
    int front = 0, rear = 0;
    q[rear++] = root;
    int i = 1;
    while (i < n) {
        struct Node* curr = q[front++];
        if (i < n) {
            curr->left = newNode(arr[i++]);
            if (curr->left) q[rear++] = curr->left;
        }
        if (i < n) {
            curr->right = newNode(arr[i++]);
            if (curr->right) q[rear++] = curr->right;
        }
    }

    int min = 0, max = 0;
    findMinMax(root, &min, &max, 0);

    for (int line = min; line <= max; line++) {
        printVerticalLine(root, line);
    }

    return 0;
}
