//Problem: Calculate the maximum depth/height of a given binary tree.
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

struct Node* newNode(int data) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

int maxDepth(struct Node* node) {
    if (node == NULL) return 0;
    int lDepth = maxDepth(node->left);
    int rDepth = maxDepth(node->right);
    return (lDepth > rDepth ? lDepth : rDepth) + 1;
}

int main() {
    struct Node* root = newNode(1);
    root->left = newNode(2);
    root->right = newNode(3);
    root->left->left = newNode(4);
    printf("Height of tree: %d\n", maxDepth(root));
    return 0;
}