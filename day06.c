/*Problem: Given a sorted array of n integers, remove duplicates in-place. Print only unique elements in order.

Input:
- First line: integer n
- Second line: n space-separated integers (sorted array)

Output:
- Print unique elements only, space-separated

Example:
Input:
6
1 1 2 2 3 3

Output:
1 2 3

Explanation: Keep first occurrence of each element: 1, 2, 3 
*/
#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;
    
    // Read the size of the array
    if (scanf("%d", &n) != 1 || n <= 0) {
        return 0;
    }

    // Allocate memory for the array
    int *arr = (int *)malloc(n * sizeof(int));
    if (arr == NULL) {
        return 1;
    }

    // Read the array elements
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &arr[i]) != 1) {
            free(arr);
            return 1;
        }
    }

    // Track the index of the last unique element
    int unique_idx = 0;

    // Modify the array in-place
    for (int i = 1; i < n; i++) {
        if (arr[i] != arr[unique_idx]) {
            unique_idx++;
            arr[unique_idx] = arr[i];
        }
    }

    // Print the unique elements space-separated
    for (int i = 0; i <= unique_idx; i++) {
        printf("%d", arr[i]);
        if (i < unique_idx) {
            printf(" ");
        }
    }
    printf("\n");

    // Free allocated memory
    free(arr);
    return 0;
}
