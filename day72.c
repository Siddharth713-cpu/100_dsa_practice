/*Problem Statement
Given a string s consisting of lowercase letters, find the first repeated character in the string. A character is considered repeated if it appears more than once, and among all such characters, the one whose second occurrence has the smallest index should be returned.

Input Format
A single string s.

Output Format
Print the first repeated character. If no character is repeated, print -1.

Sample Input
geeksforgeeks

Sample Output
e*/
#include <stdio.h>
#include <string.h>

void findFirstRepeated(char *s) {
    // Array to track if a character has appeared (26 lowercase letters)
    int seen[26] = {0}; 

    for (int i = 0; s[i] != '\0'; i++) {
        int index = s[i] - 'a';

        // If we've seen this character before, this is the first "second occurrence"
        if (seen[index] == 1) {
            printf("%c\n", s[i]);
            return;
        }
        
        // Mark character as seen
        seen[index] = 1;
    }

    // If no character was repeated
    printf("-1\n");
}

int main() {
    char s[100001]; // Assuming a maximum string length
    if (scanf("%s", s) == 1) {
        findFirstRepeated(s);
    }
    return 0;
}
