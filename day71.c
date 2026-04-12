/*Problem Statement
Implement a hash table using quadratic probing with formula:

h(k, i) = (h(k) + i*i) % m

Input Format
Same as previous.

Output Format
Result of SEARCH operations.

Sample Input
7
4
INSERT 49
INSERT 56
SEARCH 49
SEARCH 15

Sample Output
FOUND
NOT FOUND

Explanation
Collisions resolved using i² jumps.*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EMPTY -1

typedef struct {
    int *table;
    int size;
} HashTable;

// Initialize table with EMPTY values
HashTable* createTable(int m) {
    HashTable *ht = malloc(sizeof(HashTable));
    ht->size = m;
    ht->table = malloc(sizeof(int) * m);
    for (int i = 0; i < m; i++) ht->table[i] = EMPTY;
    return ht;
}

// Quadratic Probing: (h(k) + i*i) % m
void insert(HashTable *ht, int key) {
    int h_k = key % ht->size;
    for (int i = 0; i < ht->size; i++) {
        int index = (h_k + i * i) % ht->size;
        if (ht->table[index] == EMPTY) {
            ht->table[index] = key;
            return;
        }
    }
}

// Search using the same quadratic sequence
void search(HashTable *ht, int key) {
    int h_k = key % ht->size;
    for (int i = 0; i < ht->size; i++) {
        int index = (h_k + i * i) % ht->size;
        if (ht->table[index] == EMPTY) break; // Optimization: stop if we hit an empty slot
        if (ht->table[index] == key) {
            printf("FOUND\n");
            return;
        }
    }
    printf("NOT FOUND\n");
}

int main() {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 0;
    
    HashTable *ht = createTable(m);
    char cmd[10];
    int key;

    for (int i = 0; i < n; i++) {
        scanf("%s %d", cmd, &key);
        if (strcmp(cmd, "INSERT") == 0) {
            insert(ht, key);
        } else if (strcmp(cmd, "SEARCH") == 0) {
            search(ht, key);
        }
    }

    free(ht->table);
    free(ht);
    return 0;
}
