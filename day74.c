/*Problem Statement
Given an array of candidate names where each name represents a vote cast for that candidate, determine the candidate who received the maximum number of votes. In case of a tie, return the lexicographically smallest candidate name.

Input Format
First line contains an integer n representing number of votes.
Second line contains n space-separated strings representing candidate names.

Output Format
Print the name of the winning candidate followed by the number of votes received.

Sample Input
13
john johnny jackie johnny john jackie jamie jamie john johnny jamie johnny john

Sample Output
john 4

Explanation
Both john and johnny receive 4 votes, but john is lexicographically smaller, so john is declared the winner.*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Comparison function for qsort to sort names lexicographically
int compare(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    char **votes = malloc(n * sizeof(char *));
    for (int i = 0; i < n; i++) {
        votes[i] = malloc(101 * sizeof(char)); // Assuming max name length of 100
        scanf("%s", votes[i]);
    }

    // 1. Sort the names lexicographically
    qsort(votes, n, sizeof(char *), compare);

    char *winner = votes[0];
    int max_votes = 0;
    
    int current_votes = 1;
    char *current_name = votes[0];

    // 2. Linear scan to count frequencies
    for (int i = 1; i <= n; i++) {
        // If the name is the same as the previous, increment count
        if (i < n && strcmp(votes[i], current_name) == 0) {
            current_votes++;
        } else {
            // Check if this candidate is the new winner
            if (current_votes > max_votes) {
                max_votes = current_votes;
                winner = current_name;
            }
            // Reset for the next candidate
            if (i < n) {
                current_name = votes[i];
                current_votes = 1;
            }
        }
    }

    printf("%s %d\n", winner, max_votes);

    // Cleanup
    for (int i = 0; i < n; i++) free(votes[i]);
    free(votes);

    return 0;
}
