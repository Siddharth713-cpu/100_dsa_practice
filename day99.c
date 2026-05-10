//Problem: Write a function to check if two strings are anagrams of each other (contain the exact same characters in any order).
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

bool isAnagram(char* s1, char* s2) {
    if (strlen(s1) != strlen(s2)) return false;
    int count[256] = {0};

    for (int i = 0; s1[i] != '\0'; i++) {
        count[(unsigned char)s1[i]]++;
        count[(unsigned char)s2[i]]--;
    }
    for (int i = 0; i < 256; i++) {
        if (count[i] != 0) return false;
    }
    return true;
}

int main() {
    char str1[] = "listen";
    char str2[] = "silent";
    if (isAnagram(str1, str2)) printf("Anagrams\n");
    else printf("Not Anagrams\n");
    return 0;
}