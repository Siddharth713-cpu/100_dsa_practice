//Problem: Given an array containing n distinct numbers taken from 0, 1, 2, ..., n, find the one that is missing.
#include <stdio.h>

int findMissing(int arr[], int n) {
    int xor_sum = 0;
    // XOR all expected numbers from 0 to n
    for (int i = 0; i <= n; i++) {
        xor_sum ^= i;
    }
    // XOR all elements present in the array
    for (int i = 0; i < n; i++) {
        xor_sum ^= arr[i];
    }
    return xor_sum;
}

int main() {
    int arr[] = {3, 0, 1, 4}; // Size is 4, elements are up to 4, missing is 2
    int n = sizeof(arr) / sizeof(arr[0]);
    printf("Missing number: %d\n", findMissing(arr, n));
    return 0;
}