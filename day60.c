/*Problem Statement:
Check whether a given binary tree satisfies the Min-Heap property.

Input Format:
- First line contains integer N
- Second line contains level-order traversal

Output Format:
- Print YES if valid Min-Heap, otherwise NO

Example:
Input:
7
1 3 5 7 9 8 10

Output:
YES

Explanation:
Each parent node must be smaller than its children.*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

bool isMinHeap(int arr[], int n) {
    // A Min-Heap property check for an array-represented complete tree
    // Parent at index i has children at 2*i + 1 and 2*i + 2
    for (int i = 0; i <= (n - 2) / 2; i++) {
        // Check left child
        if (arr[2 * i + 1] != -1 && arr[i] > arr[2 * i + 1])
            return false;
        
        // Check right child (if it exists)
        if (2 * i + 2 < n && arr[2 * i + 2] != -1 && arr[i] > arr[2 * i + 2])
            return false;
    }
    
    // Check for completeness: No -1 should appear before the last element
    bool nullFound = false;
    for (int i = 0; i < n; i++) {
        if (arr[i] == -1) nullFound = true;
        else if (nullFound) return false; // Found a node after a NULL
    }

    return true;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int* arr = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    if (isMinHeap(arr, n)) printf("YES\n");
    else printf("NO\n");

    free(arr);
    return 0;
}
