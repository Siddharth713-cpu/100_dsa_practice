/*Problem Statement:
Given a queue of integers, reverse the queue using a stack.

Input Format:
- First line contains integer N
- Second line contains N space-separated integers

Output Format:
- Print the reversed queue

Example:
Input:
5
10 20 30 40 50

Output:
50 40 30 20 10*/
#include <stdio.h>
#include <stdlib.h>

// Queue and Stack Node structure
struct Node {
    int data;
    struct Node* next;
};

// Queue structure
struct Queue {
    struct Node *front, *rear;
};

// Helper: Create a new node
struct Node* newNode(int k) {
    struct Node* temp = (struct Node*)malloc(sizeof(struct Node));
    temp->data = k;
    temp->next = NULL;
    return temp;
}

// Queue Operations
void enqueue(struct Queue* q, int k) {
    struct Node* temp = newNode(k);
    if (q->rear == NULL) {
        q->front = q->rear = temp;
        return;
    }
    q->rear->next = temp;
    q->rear = temp;
}

int dequeue(struct Queue* q) {
    if (q->front == NULL) return -1;
    struct Node* temp = q->front;
    int data = temp->data;
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    free(temp);
    return data;
}

// Stack Operations (Linked List implementation)
void push(struct Node** top, int k) {
    struct Node* temp = newNode(k);
    temp->next = *top;
    *top = temp;
}

int pop(struct Node** top) {
    if (*top == NULL) return -1;
    struct Node* temp = *top;
    int data = temp->data;
    *top = (*top)->next;
    free(temp);
    return data;
}

int main() {
    int n, val;
    struct Queue* q = (struct Queue*)malloc(sizeof(struct Queue));
    q->front = q->rear = NULL;
    struct Node* stack = NULL;

    if (scanf("%d", &n) != 1) return 0;

    // 1. Enqueue elements into the queue
    for (int i = 0; i < n; i++) {
        scanf("%d", &val);
        enqueue(q, val);
    }

    // 2. Dequeue all and push to stack (reverses order)
    while (q->front != NULL) {
        push(&stack, dequeue(q));
    }

    // 3. Pop from stack and enqueue back to queue
    while (stack != NULL) {
        enqueue(q, pop(&stack));
    }

    // 4. Print the reversed queue
    while (q->front != NULL) {
        printf("%d ", dequeue(q));
    }
    printf("\n");

    return 0;
}
