/*Problem Statement:
Print the nodes visible when the binary tree is viewed from the right side.

Input Format:
- First line contains integer N
- Second line contains level-order traversal (-1 indicates NULL)

Output Format:
- Print right view nodes

Example:
Input:
7
1 2 3 4 5 -1 6

Output:
1 3 6

Explanation:
At each level, the rightmost node is visible from the right view.*/
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

// Standard function to create a new node
struct Node* newNode(int data) {
    if (data == -1) return NULL;
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

// Function to build tree from level-order input
struct Node* buildTree(int arr[], int n) {
    if (n == 0 || arr[0] == -1) return NULL;
    struct Node* root = newNode(arr[0]);
    struct Node* queue[n];
    int front = 0, rear = 0;
    queue[rear++] = root;

    int i = 1;
    while (front < rear && i < n) {
        struct Node* current = queue[front++];
        
        // Add left child
        if (i < n) {
            current->left = newNode(arr[i++]);
            if (current->left) queue[rear++] = current->left;
        }
        // Add right child
        if (i < n) {
            current->right = newNode(arr[i++]);
            if (current->right) queue[rear++] = current->right;
        }
    }
    return root;
}

// Function to print the right view nodes
void printRightView(struct Node* root) {
    if (!root) return;

    struct Node* queue[1000]; // Assuming max 1000 nodes
    int front = 0, rear = 0;
    queue[rear++] = root;

    while (front < rear) {
        int levelSize = rear - front; // Number of nodes at current level

        for (int i = 0; i < levelSize; i++) {
            struct Node* current = queue[front++];

            // If it's the last node of the current level, print it
            if (i == levelSize - 1) {
                printf("%d ", current->data);
            }

            if (current->left) queue[rear++] = current->left;
            if (current->right) queue[rear++] = current->right;
        }
    }
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int arr[n];
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    struct Node* root = buildTree(arr, n);
    printRightView(root);

    return 0;
}
