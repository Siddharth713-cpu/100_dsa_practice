/*Problem: Count Occurrences of an Element in Linked List - Implement using linked list with dynamic memory allocation.

Input:
- First line: integer n (number of nodes)
- Second line: n space-separated integers (linked list elements)
- Third line: integer key (element to be counted)

Output:
- Print the number of times the key appears in the linked list

Example:
Input:
6
10 20 30 20 40 20
20

Output:
3

Explanation:
Traverse the linked list from head to end. Each time a node's data matches the given key, increment a counter. After traversal, print the final count.*/
#include <stdio.h>
#include <stdlib.h>

// 1. Define the Node structure
struct Node {
    int data;
    struct Node* next;
};

// 2. Function to count occurrences of a key
int countOccurrences(struct Node* head, int key) {
    int count = 0;
    struct Node* current = head;
    while (current != NULL) {
        if (current->data == key) {
            count++;
        }
        current = current->next;
    }
    return count;
}

// 3. Helper function to create a new node dynamically
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) return NULL; // Check for memory allocation failure
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

int main() {
    int n, value, key;
    struct Node *head = NULL, *temp = NULL;

    // Read number of nodes
    if (scanf("%d", &n) != 1) return 0;

    // Build the linked list dynamically
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &value) != 1) break;
        struct Node* newNode = createNode(value);
        if (head == NULL) {
            head = newNode;
            temp = head;
        } else {
            temp->next = newNode;
            temp = temp->next;
        }
    }

    // Read the key to be counted
    if (scanf("%d", &key) != 1) return 0;

    // Count and print result
    printf("%d\n", countOccurrences(head, key));

    // Optional: Free allocated memory to prevent leaks
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}
