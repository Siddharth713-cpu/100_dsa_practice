/*Problem: Implement push and pop operations on a stack and verify stack operations.

Input:
- First line: integer n
- Second line: n integers to push
- Third line: integer m (number of pops)

Output:
- Print remaining stack elements from top to bottom

Example:
Input:
5
10 20 30 40 50
2

Output:
30 20 10*/
#include <stdio.h>

#define MAX 1000

int stack[MAX];
int top = -1;

// Function to push elements onto the stack
void push(int value) {
    if (top < MAX - 1) {
        stack[++top] = value;
    }
}

// Function to pop elements from the stack
void pop() {
    if (top >= 0) {
        top--;
    }
}

int main() {
    int n, m, value;

    // Input: number of elements to push
    if (scanf("%d", &n) != 1) return 0;

    // Input: n elements to push
    for (int i = 0; i < n; i++) {
        scanf("%d", &value);
        push(value);
    }

    // Input: number of pops
    if (scanf("%d", &m) != 1) return 0;

    // Perform m pops
    for (int i = 0; i < m; i++) {
        pop();
    }

    // Output: Print remaining stack from top to bottom
    for (int i = top; i >= 0; i--) {
        printf("%d%s", stack[i], (i == 0 ? "" : " "));
    }
    printf("\n");

    return 0;
}
