/*Problem Statement
Given a string s consisting of lowercase English letters, find and return the first character that does not repeat in the string. If all characters repeat, return '$'.

Input Format
A single string s.

Output Format
Print the first non-repeating character or '$' if none exists.

Sample Input
geeksforgeeks

Sample Output
f

Explanation
The character 'f' occurs only once in the string and appears before any other non-repeating character.*/
#include <stdio.h>
#include <string.h>

void solve() {
    char s[100001];
    if (scanf("%s", s) != 1) return;

    int count[26] = {0};
    int n = strlen(s);

    // Step 1: Count frequency of each character
    for (int i = 0; i < n; i++) {
        count[s[i] - 'a']++;
    }

    // Step 2: Find the first character with a frequency of 1
    for (int i = 0; i < n; i++) {
        if (count[s[i] - 'a'] == 1) {
            printf("%c\n", s[i]);
            return;
        }
    }

    // Step 3: If no unique character exists
    printf("$\n");
}

int main() {
    solve();
    return 0;
}
