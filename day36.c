/*Problem: Circular Queue Using Array - Implement using linked list with dynamic memory allocation.

Input:
- First line: integer n (number of elements to enqueue)
- Second line: n space-separated integers
- Third line: integer m (number of dequeue operations)

Output:
- Print queue elements from front to rear after operations, space-separated

Example:
Input:
5
10 20 30 40 50
2

Output:
30 40 50 10 20

Explanation:
Use array and front/rear pointers. Rear wraps around to start after reaching array end. Dequeue removes elements from front. Display remaining elements in correct order.*/
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node *front = NULL, *rear = NULL;

// Insert at the end and link back to front
void enqueue(int x) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = x;
    if (front == NULL) {
        front = newNode;
    } else {
        rear->next = newNode;
    }
    rear = newNode;
    rear->next = front; // Make it circular
}

// Remove from front and update circular link
void dequeue() {
    if (front == NULL) return;
    
    if (front == rear) { // Only one node left
        free(front);
        front = rear = NULL;
    } else {
        struct Node* temp = front;
        front = front->next;
        rear->next = front; // Maintain circularity
        free(temp);
    }
}

void display() {
    if (front == NULL) return;
    struct Node* temp = front;
    do {
        printf("%d ", temp->data);
        temp = temp->next;
    } while (temp != front);
    printf("\n");
}

int main() {
    int n, m, value;

    // Input n elements
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++) {
        scanf("%d", &value);
        enqueue(value);
    }

    // Perform m dequeues
    if (scanf("%d", &m) != 1) m = 0;
    for (int i = 0; i < m; i++) {
        dequeue();
    }

    display();
    return 0;
}
