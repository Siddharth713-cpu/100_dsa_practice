/*Problem: Circular Linked List Creation and Traversal - Implement using linked list with dynamic memory allocation.

Input:
- First line: integer n
- Second line: n space-separated integers

Output:
- Print the circular linked list elements starting from head, space-separated

Example:
Input:
5
10 20 30 40 50

Output:
10 20 30 40 50

Explanation:
Last node's next points to head. Traverse from head until returning to head to avoid infinite loop.*/
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

// Function to create and traverse a circular linked list
int main() {
    int n, val;
    struct Node *head = NULL, *temp = NULL;

    if (scanf("%d", &n) != 1 || n <= 0) return 0;

    // Create the list
    for (int i = 0; i < n; i++) {
        scanf("%d", &val);
        struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
        newNode->data = val;
        
        if (head == NULL) {
            head = newNode;
            newNode->next = head; // Point to itself
            temp = head;
        } else {
            temp->next = newNode;
            newNode->next = head; // Close the circle
            temp = newNode;
        }
    }

    // Traverse the list
    struct Node* current = head;
    if (head != NULL) {
        do {
            printf("%d ", current->data);
            current = current->next;
        } while (current != head); // Stop when we wrap back to head
    }

    return 0;
}
