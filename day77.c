/*Problem Statement
Using BFS or DFS, check if the entire graph is connected.

Input Format
n m
edges

Output Format
CONNECTED
NOT CONNECTED

Sample Input
4 2
1 2
3 4

Sample Output
NOT CONNECTED*/

#include <stdio.h>
#include <stdbool.h>

#define MAX 1001

int adj[MAX][MAX];
int degree[MAX];
bool visited[MAX];
int n, m;

void dfs(int u) {
    visited[u] = true;
    for (int i = 0; i < degree[u]; i++) {
        int v = adj[u][i];
        if (!visited[v]) {
            dfs(v);
        }
    }
}

int main() {
    // Read n (nodes) and m (edges)
    if (scanf("%d %d", &n, &m) != 2) return 0;

    // Read m edges and build adjacency list
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u][degree[u]++] = v;
        adj[v][degree[v]++] = u;
    }

    // Start DFS from the first node (assuming nodes 1 to n)
    if (n > 0) dfs(1);

    // Check if any node from 1 to n remains unvisited
    bool connected = true;
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            connected = false;
            break;
        }
    }

    if (connected) {
        printf("CONNECTED\n");
    } else {
        printf("NOT CONNECTED\n");
    }

    return 0;
}
