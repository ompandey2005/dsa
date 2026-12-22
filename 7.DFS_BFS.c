#include <stdio.h>

char *area[5] = {"CBS", "Dwarka", "CIDCO", "Panchavati", "Nashik Road"};
int road[5][5] = {
    {0,1,1,0,0},
    {1,0,0,1,1},
    {1,0,0,1,0},
    {0,1,1,0,0},
    {0,1,0,0,0}
};
int seen[5];

void dfs(int u) {
    seen[u] = 1;
    printf(" %s", area[u]);
    for (int v = 0; v < 5; v++)
        if (road[u][v] && !seen[v])
            dfs(v);
}

void bfs(int start) {
    int queue[5], front = 0, rear = 0;

    queue[rear++] = start;
    seen[start] = 1;
    while (front < rear) {
        int u = queue[front++];
        printf(" %s", area[u]);
        for (int v = 0; v < 5; v++)
            if (road[u][v] && !seen[v]) {
                queue[rear++] = v;
                seen[v] = 1;
            }
    }
}

int main() {
    int start;
    for (int i = 0; i < 5; i++)
        printf("%d %s\n", i, area[i]);

    printf("Start: ");
    if (scanf("%d", &start) != 1 || start < 0 || start >= 5)
        return 1;

    printf("DFS:");
    dfs(start);

    for (int i = 0; i < 5; i++)   // clear before BFS
        seen[i] = 0;

    printf("\nBFS:");
    bfs(start);
    printf("\n");
    return 0;
}