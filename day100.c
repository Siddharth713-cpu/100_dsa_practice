//Problem: Find if a specific target key exists inside a Binary Search Tree.
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node* insert(struct Node* node, int data) {
    if (node == NULL) {
        struct Node* temp = (struct Node*)malloc(sizeof(struct Node));
        temp->data = data;
        temp->left = temp->right = NULL;
        return temp;
    }
    if (data < node->data) node->left = insert(node->left, data);
    else node->right = insert(node->right, data);
    return node;
}

bool search(struct Node* root, int key) {
    if (root == NULL) return false;
    if (root->data == key) return true;
    if (root->data < key) return search(root->right, key);
    return search(root->left, key);
}

int main() {
    struct Node* root = NULL;
    root = insert(root, 50);
    insert(root, 30);
    insert(root, 70);
    
    printf("Search 30: %s\n", search(root, 30) ? "Found" : "Not Found");
    printf("Search 60: %s\n", search(root, 60) ? "Found" : "Not Found");
    return 0;
}