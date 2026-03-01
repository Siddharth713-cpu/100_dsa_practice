/*Problem: Rotate Linked List Right by k Places - Implement using linked list with dynamic memory allocation.

Input:
- First line: integer n
- Second line: n space-separated integers
- Third line: integer k

Output:
- Print the linked list elements after rotation, space-separated

Example:
Input:
5
10 20 30 40 50
2

Output:
40 50 10 20 30

Explanation:
Connect last node to head forming circular list. Traverse to (n-k)th node, set next to NULL, update head to (n-k+1)th node.*/
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

// Function to create and rotate the list
int main() {
    int n, val, k;
    struct Node *head = NULL, *tail = NULL;

    // Input: n
    if (scanf("%d", &n) != 1 || n <= 0) return 0;

    // Input: n elements
    for (int i = 0; i < n; i++) {
        scanf("%d", &val);
        struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
        newNode->data = val;
        newNode->next = NULL;
        if (head == NULL) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    // Input: k
    scanf("%d", &k);
    k = k % n; // Handle cases where k >= n

    if (k != 0) {
        // Step 1: Connect tail to head to make it circular
        tail->next = head;

        // Step 2: Find the new tail (n - k)th node
        int stepsToNewTail = n - k;
        struct Node* newTail = head;
        for (int i = 1; i < stepsToNewTail; i++) {
            newTail = newTail->next;
        }

        // Step 3: Set new head and break the circle
        head = newTail->next;
        newTail->next = NULL;
    }

    // Output: Print rotated list
    struct Node* temp = head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }

    return 0;
}
