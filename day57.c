/*Problem Statement:
Convert a binary tree into its mirror image by swapping left and right children at every node.

Input Format:
- First line contains integer N
- Second line contains level-order traversal (-1 indicates NULL)

Output Format:
- Print inorder traversal of mirrored tree

Example:
Input:
7
1 2 3 4 5 6 7

Output:
7 3 6 1 5 2 4

Explanation:
Each node’s left and right children are swapped recursively.*/

#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

// Create a new node
struct Node* newNode(int data) {
    if (data == -1) return NULL;
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

// Convert tree to mirror image
void mirror(struct Node* root) {
    if (root == NULL) return;
    
    // Recursively mirror subtrees
    mirror(root->left);
    mirror(root->right);
    
    // Swap left and right children
    struct Node* temp = root->left;
    root->left = root->right;
    root->right = temp;
}

// Print Inorder Traversal
void printInorder(struct Node* root) {
    if (root == NULL) return;
    printInorder(root->left);
    printf("%d ", root->data);
    printInorder(root->right);
}

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    
    if (N == 0) return 0;

    // Use a queue to build the tree from level-order input
    int val;
    scanf("%d", &val);
    struct Node* root = newNode(val);
    
    struct Node** queue = (struct Node**)malloc(N * sizeof(struct Node*));
    int head = 0, tail = 0;
    queue[tail++] = root;
    
    for (int i = 1; i < N && head < tail; ) {
        struct Node* current = queue[head++];
        if (current == NULL) continue;
        
        // Process left child
        if (scanf("%d", &val) == 1) {
            current->left = newNode(val);
            if (current->left) queue[tail++] = current->left;
            i++;
        }
        
        // Process right child
        if (i < N && scanf("%d", &val) == 1) {
            current->right = newNode(val);
            if (current->right) queue[tail++] = current->right;
            i++;
        }
    }
    
    mirror(root);
    printInorder(root);
    
    free(queue);
    return 0;
}
