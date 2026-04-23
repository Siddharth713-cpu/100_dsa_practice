/*Problem: Given a sorted array of integers and a target value x, implement the Lower Bound and Upper Bound operations using Binary Search.

Lower Bound: The index of the first element in the array that is greater than or equal to x.
Upper Bound: The index of the first element in the array that is strictly greater than x.

Input:
- First line: integer n representing the size of the array
- Second line: n space-separated sorted integers
- Third line: integer x (the target value)

Output:
- Print two integers:
  1) Index of the lower bound of x
  2) Index of the upper bound of x

Example:
Input:
7
1 2 4 4 4 5 7
4

Output:
2 5

Explanation:
For the given array [1, 2, 4, 4, 4, 5, 7] and x = 4:
- The lower bound is at index 2, which is the first occurrence of 4.
- The upper bound is at index 5, which is the first element greater than 4 (i.e., 5).
Binary Search is used to find both bounds efficiently in O(log n) time.*/
#include <stdio.h>
#include <stdlib.h>

// Function to find the Lower Bound of x
// Smallest index idx such that arr[idx] >= x
int findLowerBound(int arr[], int n, int x) {
    int low = 0;
    int high = n - 1;
    int ans = n; // Default answer if all elements are smaller than x

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] >= x) {
            ans = mid;       // Potential answer found
            high = mid - 1;  // Look for a smaller index on the left
        } else {
            low = mid + 1;   // Look on the right
        }
    }
    return ans;
}

// Function to find the Upper Bound of x
// Smallest index idx such that arr[idx] > x
int findUpperBound(int arr[], int n, int x) {
    int low = 0;
    int high = n - 1;
    int ans = n; // Default answer if no element is strictly greater than x

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] > x) {
            ans = mid;       // Potential answer found
            high = mid - 1;  // Look for a smaller index on the left
        } else {
            low = mid + 1;   // Look on the right
        }
    }
    return ans;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    // Allocate memory for the sorted array
    int* arr = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    int x;
    scanf("%d", &x);

    // Compute bounds
    int lowerBoundIndex = findLowerBound(arr, n, x);
    int upperBoundIndex = findUpperBound(arr, n, x);

    // Print the results separated by a space
    printf("%d %d\n", lowerBoundIndex, upperBoundIndex);

    // Free memory
    free(arr);

    return 0;
}
