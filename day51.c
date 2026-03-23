/*Problem Statement:
Find the Lowest Common Ancestor (LCA) of two nodes in a Binary Search Tree.

Input Format:
- First line contains integer N
- Second line contains N space-separated integers
- Third line contains two node values

Output Format:
- Print the LCA value

Example:
Input:
7
6 2 8 0 4 7 9
2 8

Output:
6*/
#include <stdio.h>
#include <stdlib.h>

// BST Node Structure
struct Node {
    int data;
    struct Node *left, *right;
};

// Function to create a new node
struct Node* newNode(int data) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

// Function to insert a node into the BST
struct Node* insert(struct Node* root, int data) {
    if (root == NULL) return newNode(data);
    if (data < root->data)
        root->left = insert(root->left, data);
    else
        root->right = insert(root->right, data);
    return root;
}

// Function to find the LCA in a BST
int findLCA(struct Node* root, int n1, int n2) {
    while (root != NULL) {
        // If both values are smaller, move left
        if (root->data > n1 && root->data > n2)
            root = root->left;
        // If both values are larger, move right
        else if (root->data < n1 && root->data < n2)
            root = root->right;
        // Otherwise, this is the split point (LCA)
        else
            return root->data;
    }
    return -1; // Should not reach here based on problem constraints
}

int main() {
    int n, val, v1, v2;
    struct Node* root = NULL;

    // Input Handling
    if (scanf("%d", &n) != 1) return 0;

    for (int i = 0; i < n; i++) {
        scanf("%d", &val);
        root = insert(root, val);
    }

    scanf("%d %d", &v1, &v2);

    // Output Result
    printf("%d\n", findLCA(root, v1, v2));

    return 0;
}
