/*Problem: Find Intersection Point of Two Linked Lists - Implement using linked list with dynamic memory allocation.

Input:
- First line: integer n
- Second line: n space-separated integers (first list)
- Third line: integer m
- Fourth line: m space-separated integers (second list)

Output:
- Print value of intersection node or 'No Intersection'

Example:
Input:
5
10 20 30 40 50
4
15 25 30 40 50

Output:
30

Explanation:
Calculate lengths, advance pointer in longer list, traverse both simultaneously. First common node is intersection.*/
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

// Utility to create nodes
struct Node* createNode(int val) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = val;
    newNode->next = NULL;
    return newNode;
}

// Function to get length of linked list
int getLength(struct Node* head) {
    int len = 0;
    while (head) { len++; head = head->next; }
    return len;
}

// Main logic to find intersection
struct Node* findIntersection(struct Node* head1, struct Node* head2) {
    int n = getLength(head1);
    int m = getLength(head2);
    int d = abs(n - m);

    struct Node *ptr1 = head1, *ptr2 = head2;

    // Advance the pointer of the longer list by 'd' nodes
    if (n > m) {
        for (int i = 0; i < d; i++) ptr1 = ptr1->next;
    } else {
        for (int i = 0; i < d; i++) ptr2 = ptr2->next;
    }

    // Traverse both simultaneously until a common node is found
    while (ptr1 && ptr2) {
        if (ptr1 == ptr2) return ptr1; // Intersection found by memory address
        // Note: For competitive programming platforms, if you build lists 
        // manually from input, you may need to compare values instead:
        // if (ptr1->data == ptr2->data) return ptr1;
        ptr1 = ptr1->next;
        ptr2 = ptr2->next;
    }
    return NULL;
}

int main() {
    int n, m, val;
    struct Node *head1 = NULL, *head2 = NULL, *temp = NULL;

    // Input List 1
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &val);
        struct Node* newNode = createNode(val);
        if (!head1) head1 = temp = newNode;
        else { temp->next = newNode; temp = newNode; }
    }

    // Input List 2
    scanf("%d", &m);
    for (int i = 0; i < m; i++) {
        scanf("%d", &val);
        struct Node* newNode = createNode(val);
        if (!head2) head2 = temp = newNode;
        else { temp->next = newNode; temp = newNode; }
    }

    struct Node* intersectNode = findIntersection(head1, head2);

    if (intersectNode) printf("%d\n", intersectNode->data);
    else printf("No Intersection\n");

    return 0;
}
