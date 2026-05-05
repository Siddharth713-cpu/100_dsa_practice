//Problem: Check if an expression containing braces (), {}, [] is balanced.
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

bool isBalanced(char exp[]) {
    char stack[100];
    int top = -1;
    for (int i = 0; exp[i] != '\0'; i++) {
        char ch = exp[i];
        if (ch == '(' || ch == '{' || ch == '[') {
            stack[++top] = ch;
        } else if (ch == ')' || ch == '}' || ch == ']') {
            if (top == -1) return false;
            char opening = stack[top--];
            if ((ch == ')' && opening != '(') ||
                (ch == '}' && opening != '{') ||
                (ch == ']' && opening != '['))
                return false;
        }
    }
    return top == -1;
}

int main() {
    char exp[] = "{()}[]";
    if (isBalanced(exp)) printf("Balanced\n");
    else printf("Not Balanced\n");
    return 0;
}