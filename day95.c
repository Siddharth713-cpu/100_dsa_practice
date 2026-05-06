//Problem: Implement Push, Pop, and Peek functions for a fixed-size stack using an array.
#include <stdio.h>
#include <stdbool.h>

#define MAX 100

struct Stack {
    int arr[MAX];
    int top;
};

void initStack(struct Stack* s) { s->top = -1; }
bool isFull(struct Stack* s) { return s->top == MAX - 1; }
bool isEmpty(struct Stack* s) { return s->top == -1; }

void push(struct Stack* s, int x) {
    if (isFull(s)) return;
    s->arr[++(s->top)] = x;
}

int pop(struct Stack* s) {
    if (isEmpty(s)) return -1;
    return s->arr[(s->top)--];
}

int main() {
    struct Stack s;
    initStack(&s);
    push(&s, 5);
    push(&s, 10);
    printf("Popped: %d\n", pop(&s));
    printf("Popped: %d\n", pop(&s));
    return 0;
}