//Problem: Find if there exists two elements in an array that sum up to a specific target value.
#include <stdio.h>
#include <stdbool.h>

bool hasTwoSum(int arr[], int n, int target) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i] + arr[j] == target) {
                printf("Pairs found: %d and %d\n", arr[i], arr[j]);
                return true;
            }
        }
    }
    return false;
}

int main() {
    int arr[] = {10, 20, 35, 50, 75};
    int target = 70;
    int n = sizeof(arr) / sizeof(arr[0]);
    if (!hasTwoSum(arr, n, target)) {
        printf("No valid pair exists.\n");
    }
    return 0;
}