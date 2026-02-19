/*Problem: Given an array of integers, find two elements whose sum is closest to zero.

Input:
- First line: integer n
- Second line: n space-separated integers

Output:
- Print the pair of elements whose sum is closest to zero

Example:
Input:
5
1 60 -10 70 -80

Output:
-10 1

Explanation: Among all possible pairs, the sum of -10 and 1 is -9, which is the closest to zero compared to other pairs.*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Comparison function for qsort
int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

int main() {
    int n;
    if (scanf("%d", &n) != 1 || n < 2) return 0;

    int arr[n];
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // 1. Sort the array
    qsort(arr, n, sizeof(int), compare);

    // 2. Initialize pointers and tracking variables
    int left = 0, right = n - 1;
    int min_sum = 2147483647; // Initialize with max int value
    int res_l = 0, res_r = n - 1;

    // 3. Two-pointer approach
    while (left < right) {
        int sum = arr[left] + arr[right];

        // Update if we find a sum closer to zero
        if (abs(sum) < abs(min_sum)) {
            min_sum = sum;
            res_l = left;
            res_r = right;
        }

        // If sum is 0, we found the closest possible pair
        if (sum == 0) break;

        // Move pointers based on the sum
        if (sum < 0) {
            left++;
        } else {
            right--;
        }
    }

    printf("%d %d\n", arr[res_l], arr[res_r]);

    return 0;
}
