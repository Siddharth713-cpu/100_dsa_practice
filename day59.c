/*Problem Statement:
Construct a binary tree from given inorder and postorder traversal arrays.

Input Format:
- First line contains integer N
- Second line contains inorder traversal
- Third line contains postorder traversal

Output Format:
- Print preorder traversal of constructed tree

Example:
Input:
5
4 2 5 1 3
4 5 2 3 1

Output:
1 2 4 5 3

Explanation:
Postorder gives root at end, inorder divides left and right subtrees.*/
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node* newNode(int data) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

// Function to find the index of a value in the inorder array
int findIndex(int arr[], int start, int end, int value) {
    for (int i = start; i <= end; i++) {
        if (arr[i] == value) return i;
    }
    return -1;
}

// Construction logic
struct Node* buildTree(int inorder[], int postorder[], int inStart, int inEnd, int* postIdx) {
    if (inStart > inEnd) return NULL;

    // Pick current node from postorder traversal using postIdx
    int curr = postorder[*postIdx];
    struct Node* node = newNode(curr);
    (*postIdx)--;

    // If this node has no children, return
    if (inStart == inEnd) return node;

    // Find the index of this node in Inorder traversal
    int inIdx = findIndex(inorder, inStart, inEnd, curr);

    // Build right subtree before left because we are moving backward in postorder
    node->right = buildTree(inorder, postorder, inIdx + 1, inEnd, postIdx);
    node->left = buildTree(inorder, postorder, inStart, inIdx - 1, postIdx);

    return node;
}

void printPreorder(struct Node* node) {
    if (node == NULL) return;
    printf("%d ", node->data);
    printPreorder(node->left);
    printPreorder(node->right);
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int* inorder = (int*)malloc(n * sizeof(int));
    int* postorder = (int*)malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) scanf("%d", &inorder[i]);
    for (int i = 0; i < n; i++) scanf("%d", &postorder[i]);

    int postIdx = n - 1;
    struct Node* root = buildTree(inorder, postorder, 0, n - 1, &postIdx);

    printPreorder(root);
    printf("\n");

    return 0;
}
